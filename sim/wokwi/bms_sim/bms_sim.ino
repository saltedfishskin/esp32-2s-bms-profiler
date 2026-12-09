// IoT-Enabled 2S BMS Profiler, Rev 1.1
// Wokwi simulation sketch
// Web dashboard hosted at http://localhost:8180

#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Fonts/TomThumb.h>   // tiny 3x5 font for the OLED
#include <esp_task_wdt.h>     // watchdog
#include <driver/gpio.h>
#include <math.h>

#include "config.h"
#include "dashboard.h"
#include "fonts.h"


// Switches
// Each switch has a number (CHG = 0, DIS = 1, ...), used as its place in the arrays.
enum { CHG, DIS, TEST, BAL1, BAL2, SWITCH_COUNT };
const int SWITCH_PIN[SWITCH_COUNT] = { PIN_CHG, PIN_DIS, PIN_TEST, PIN_BAL1, PIN_BAL2 };


// Faults
enum {
  OVP_C1, OVP_C2,           // cell over-voltage
  UVP_C1, UVP_C2,           // cell under-voltage
  OCP_CHG, OCP_DIS,         // too much charge or discharge current
  OTP_C1, OTP_C2,           // cell too hot
  NTC1_FAULT, NTC2_FAULT,   // thermistor broken or shorted
  SENSOR_FAULT,             // readings that make no sense
  CHG_LEAK,                 // charge current flowing while CHG is off
  TEST_TIMEOUT,             // test load left on too long
  FAULT_COUNT
};

// What each fault does
struct FaultInfo {
  const char* name;
  bool stopsCharge;
  bool stopsDischarge;
  bool stopsBalance;
};

const FaultInfo FAULTS[FAULT_COUNT] = {
  { "OVP_C1",       true,   false,     false },
  { "OVP_C2",       true,   false,     false },
  { "UVP_C1",       false,  true,      true  },
  { "UVP_C2",       false,  true,      true  },
  { "OCP_CHG",      true,   false,     true  },
  { "OCP_DIS",      false,  true,      true  },
  { "OTP_C1",       true,   true,      true  },
  { "OTP_C2",       true,   true,      true  },
  { "NTC1_FAULT",   true,   true,      true  },
  { "NTC2_FAULT",   true,   true,      true  },
  { "SENSOR",       true,   true,      true  },
  { "CHG_LEAK",     false,  false,     false },
  { "TEST_TIMEOUT", false,  false,     true  },
};


// One set of sensor readings
struct Reading {
  float pack;             // Vpack
  float mid;              // Vmid
  float cell1, cell2;     // cell voltages (V)
  float current;          // (A) positive = charging
  float temp1, temp2;     // (deg C)
  float ntc1mV, ntc2mV;   // thermistor pin voltages (mV)
};


// Pulse test steps
enum { PULSE_IDLE, PULSE_REST, PULSE_LOAD };
const char* PULSE_NAME[3] = { "idle", "rest", "load" };

// Results of the previous pulse test (mOhm)
struct PulseResult {
  bool valid;                                   // false until the first test finishes
  float cell1_100ms, cell2_100ms, pack_100ms;   // 100 ms after the load went on
  float cell1_1s, cell2_1s, pack_1s;            // 1 s after the load went on
  float loadCurrent;                            // A
};

// One point on the dashboard's pulse test chart
struct TracePoint {
  unsigned long time;
  int cell1mV;
  int cell2mV;
};


// Global variables
WebServer server(80);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

// Readings
Reading latest;               // newest reading for protection (fault trigger)
Reading smooth;               // smoothed reading for the OLED, dashboard and serial monitor
bool smoothStarted = false;

// Switches
bool switchOn[SWITCH_COUNT];
unsigned long switchChangedAt[SWITCH_COUNT];

// default dashboard charging and discharging buttons
bool chargeButton = true;
bool dischargeButton = true;

// Faults
bool faultOn[FAULT_COUNT];
int faultCount[FAULT_COUNT];   // readings in a row towards tripping or clearing

// Charging
bool chargeFull = false;
unsigned long fullSince = 0;   // when the "full" condition started (0 = not yet)

// Balancing
int balanceCell = 0;           // 0 = none, 1 or 2
bool bleeding = false;         // true while bleeding, false while pausing to check
unsigned long balanceStepStart = 0;

// Pulse test
int pulseStep = PULSE_IDLE;
unsigned long pulseStepStart = 0;
unsigned long pulseEndTime = 0;    // 0 = never run
bool took100ms = false;
Reading beforeLoad, at100ms, at1s;
PulseResult pulseResult;
String pulseMessage = "never run";
int pulseCount = 0;                // tests finished since start-up
unsigned long resultTime = 0;      // when the last test finished

// Chart of the cell voltages around the pulse test
const int TRACE_SIZE = 40;
TracePoint trace[TRACE_SIZE];
int traceCount = 0;
unsigned long loadOnTime = 0;      // time 0 on the chart
unsigned long loadOffTime = 0;     // 0 = load not off yet
bool loadWentOn = false;           // false if the test stopped before the load went on

// Start-up, screen and timing
bool startupDone = false;
bool oledFound = false;
bool serverStarted = false;
bool wifiWasConnected = false;
unsigned long startTime = 0;
unsigned long beepUntil = 0;
unsigned long lastReadTime = 0;
unsigned long lastScreenTime = 0;
unsigned long pageChangeTime = 0;
int screenPage = 0;
String lastSummary;


// Small helpers
const char* onOff(bool on) {
  if (on) return "ON";
  return "OFF";
}

// Serial monitor lines are never longer than this, so they fit most terminals
const unsigned int SERIAL_WIDTH = 48;

String wrapText(String label, String text) {
  String indent = "";
  while (indent.length() < label.length()) indent += " ";

  String result = "";
  String line = label;
  bool lineHasWords = false;
  unsigned int start = 0;
  while (start < text.length()) {
    int end = text.indexOf(' ', start);   // a word ends at the next space
    if (end < 0) end = text.length();     // or at the end of the text
    String word = text.substring(start, end);
    start = end + 1;
    if (word.length() == 0) continue;     // two spaces in a row

    if (lineHasWords && line.length() + 1 + word.length() > SERIAL_WIDTH) {
      result += line + "\r\n";            // line is full, start the next one
      line = indent;
      lineHasWords = false;
    }
    if (lineHasWords) line += " ";
    line += word;
    lineHasWords = true;
  }
  result += line + "\r\n";
  return result;
}

// Reads a pin several times and returns the average in mV.
// In Wokwi, 0 to 4095 maps straight onto 0 to 3.3 V.
float readMillivolts(int pin, int samples) {
  long total = 0;
  for (int i = 0; i < samples; i++) total += analogRead(pin);
  return (float)total / samples * 3300.0f / 4095.0f;
}

// Thermistor pin voltage to deg C (Beta equation)
float thermistorToCelsius(float mV) {
  if (mV <= 1.0f || mV >= NTC_VCC_MV - 1.0f) return NAN;
  float resistance = NTC_R_FIXED * (NTC_VCC_MV / mV - 1.0f);
  float invT = 1.0f / 298.15f + logf(resistance / NTC_R25) / NTC_BETA;
  return 1.0f / invT - 273.15f;
}

String ipText() {
  if (WiFi.status() == WL_CONNECTED) return WiFi.localIP().toString();
  return "no WiFi";
}


// Reading the sensors
Reading takeReading(int samples) {
  Reading r;
  float packMV = readMillivolts(PIN_VPACK, samples);
  float midMV = readMillivolts(PIN_VMID, samples);
  float currentMV = readMillivolts(PIN_ISENSE, samples);
  r.ntc1mV = readMillivolts(PIN_NTC1, samples);
  r.ntc2mV = readMillivolts(PIN_NTC2, samples);

  // Undo the voltage dividers
  r.pack = packMV / 1000.0f / VPACK_DIV_GAIN;
  r.mid = midMV / 1000.0f / VMID_DIV_GAIN;

  // Current sensor: 2.5 V at 0 A, then 185 mV per amp
  float sensorV = currentMV / 1000.0f / ISENSE_DIV_GAIN;
  r.current = (sensorV - ACS_ZERO_V) / ACS_SENS_V_PER_A;
  if (ACS_INVERT) r.current = -r.current;

  // The pots can't show the test load's current, so add it here: pack voltage / 5 ohm
  if (switchOn[TEST]) r.current -= r.pack / R_TEST_LOAD_OHM;

  r.temp1 = thermistorToCelsius(r.ntc1mV);
  r.temp2 = thermistorToCelsius(r.ntc2mV);

  r.cell2 = r.mid;            // bottom cell
  r.cell1 = r.pack - r.mid;    // top cell
  return r;
}

// Smooths one temperature. faulty thermistor returns NaN
float smoothTemp(float newT, float oldT) {
  if (isnan(newT)) return NAN;
  if (isnan(oldT)) return newT;
  return EMA_ALPHA * newT + (1 - EMA_ALPHA) * oldT;
}

// Smooths the readings for display. Protection uses the raw readings, so it isn't slowed down.
void updateSmooth(Reading r) {
  if (!smoothStarted) {
    smooth = r;
    smoothStarted = true;
    return;
  }
  float a = EMA_ALPHA;   // how much of the new reading to mix in
  smooth.pack = a * r.pack + (1 - a) * smooth.pack;
  smooth.mid = a * r.mid + (1 - a) * smooth.mid;
  smooth.current = a * r.current + (1 - a) * smooth.current;
  smooth.temp1 = smoothTemp(r.temp1, smooth.temp1);
  smooth.temp2 = smoothTemp(r.temp2, smooth.temp2);
  smooth.ntc1mV = r.ntc1mV;
  smooth.ntc2mV = r.ntc2mV;
  smooth.cell2 = smooth.mid;
  smooth.cell1 = smooth.pack - smooth.mid;
}


// Faults
void tripFault(int f) {
  if (faultOn[f]) return;
  faultOn[f] = true;
  faultCount[f] = 0;
  Serial.printf("[FAULT] %s tripped\r\n", FAULTS[f].name);
}

void clearFault(int f) {
  faultOn[f] = false;
  faultCount[f] = 0;
  Serial.printf("[FAULT] %s cleared\r\n", FAULTS[f].name);
}

bool anyFault() {
  for (int f = 0; f < FAULT_COUNT; f++) {
    if (faultOn[f]) return true;
  }
  return false;
}

bool faultStopsCharge() {
  for (int f = 0; f < FAULT_COUNT; f++) {
    if (faultOn[f] && FAULTS[f].stopsCharge) return true;
  }
  return false;
}

bool faultStopsDischarge() {
  for (int f = 0; f < FAULT_COUNT; f++) {
    if (faultOn[f] && FAULTS[f].stopsDischarge) return true;
  }
  return false;
}

bool faultStopsBalance() {
  for (int f = 0; f < FAULT_COUNT; f++) {
    if (faultOn[f] && FAULTS[f].stopsBalance) return true;
  }
  return false;
}

// Checks every fault against the newest reading.
// A fault trips after FAULT_PERSIST problem readings in a row,
// and clears after FAULT_CLEAR_PERSIST safe readings in a row.
void checkFaults(Reading r) {
  bool problem[FAULT_COUNT] = { false };   // the fault condition is true right now
  bool safe[FAULT_COUNT] = { false };      // the reading is back in the safe range

  problem[OVP_C1] = r.cell1 > OVP_V;
  safe[OVP_C1] = r.cell1 < OVP_RELEASE_V;
  problem[OVP_C2] = r.cell2 > OVP_V;
  safe[OVP_C2] = r.cell2 < OVP_RELEASE_V;

  problem[UVP_C1] = r.cell1 < UVP_V;
  safe[UVP_C1] = r.cell1 > UVP_RELEASE_V;
  problem[UVP_C2] = r.cell2 < UVP_V;
  safe[UVP_C2] = r.cell2 > UVP_RELEASE_V;

  problem[OCP_CHG] = r.current > OCP_CHG_A;
  safe[OCP_CHG] = r.current < 0.8f * OCP_CHG_A;
  problem[OCP_DIS] = r.current < OCP_DIS_A;
  safe[OCP_DIS] = r.current > 0.8f * OCP_DIS_A;

  problem[OTP_C1] = !isnan(r.temp1) && r.temp1 > OTP_C;
  safe[OTP_C1] = !isnan(r.temp1) && r.temp1 < OTP_RELEASE_C;
  problem[OTP_C2] = !isnan(r.temp2) && r.temp2 > OTP_C;
  safe[OTP_C2] = !isnan(r.temp2) && r.temp2 < OTP_RELEASE_C;

  // Thermistor broken (too low) or shorted (too high)
  problem[NTC1_FAULT] = r.ntc1mV < NTC_OPEN_MV || r.ntc1mV > NTC_SHORT_MV;
  safe[NTC1_FAULT] = !problem[NTC1_FAULT];
  problem[NTC2_FAULT] = r.ntc2mV < NTC_OPEN_MV || r.ntc2mV > NTC_SHORT_MV;
  safe[NTC2_FAULT] = !problem[NTC2_FAULT];

  // Mid-point above the pack, or a cell outside 1 to 5 V, means a wiring or sensor problem
  problem[SENSOR_FAULT] = r.mid > r.pack + 0.2f ||
                          r.cell1 < SENSOR_MIN_CELL_V || r.cell2 < SENSOR_MIN_CELL_V ||
                          r.cell1 > SENSOR_MAX_CELL_V || r.cell2 > SENSOR_MAX_CELL_V;
  safe[SENSOR_FAULT] = !problem[SENSOR_FAULT];

  // Charge current still flowing 1 s after CHG turned off: the MOSFET isn't blocking
  bool chargeOffForASecond = !switchOn[CHG] && millis() - switchChangedAt[CHG] > 1000;
  problem[CHG_LEAK] = startupDone && chargeOffForASecond && r.current > CHG_LEAK_A;
  safe[CHG_LEAK] = r.current < 0.5f * CHG_LEAK_A;

  // TEST_TIMEOUT is tripped in updateSwitches(). It clears once the load is off.
  safe[TEST_TIMEOUT] = !switchOn[TEST];

  for (int f = 0; f < FAULT_COUNT; f++) {
    if (!faultOn[f]) {
      if (f == TEST_TIMEOUT) continue;
      int needed = FAULT_PERSIST;
      if (f == CHG_LEAK) needed = CHG_LEAK_PERSIST;

      if (problem[f]) faultCount[f]++;
      else faultCount[f] = 0;
      if (faultCount[f] >= needed) tripFault(f);
    } else {
      if (safe[f]) faultCount[f]++;
      else faultCount[f] = 0;
      if (faultCount[f] >= FAULT_CLEAR_PERSIST) clearFault(f);
    }
  }
}


// Switches and buzzer
// setSwitch() and updateSwitches() are the only places that change the switch pins.

void setSwitch(int sw, bool on) {
  if (switchOn[sw] == on) return;
  if (on) digitalWrite(SWITCH_PIN[sw], SW_ON_LEVEL);
  else digitalWrite(SWITCH_PIN[sw], SW_OFF_LEVEL);
  switchOn[sw] = on;
  switchChangedAt[sw] = millis();
}

// Decides which switches should be on, then sets them
void updateSwitches() {
  bool want[SWITCH_COUNT] = { false };

  if (startupDone) {   // everything stays off until the readings settle
    want[CHG] = chargeButton && !chargeFull && !faultStopsCharge() && pulseStep == PULSE_IDLE;
    want[DIS] = dischargeButton && !faultStopsDischarge();
    want[TEST] = pulseStep == PULSE_LOAD && !anyFault();

    bool canBleed = bleeding && !faultStopsBalance() && pulseStep == PULSE_IDLE;
    want[BAL1] = canBleed && balanceCell == 1;
    want[BAL2] = canBleed && balanceCell == 2;

    // The test load must never stay on too long
    if (want[TEST] && switchOn[TEST] && millis() - switchChangedAt[TEST] > TEST_MAX_ON_MS) {
      tripFault(TEST_TIMEOUT);
      want[TEST] = false;
    }
  }

  // Switch off first, then on, so two paths are never on together
  for (int sw = 0; sw < SWITCH_COUNT; sw++) {
    if (!want[sw]) setSwitch(sw, false);
  }
  for (int sw = 0; sw < SWITCH_COUNT; sw++) {
    if (want[sw]) setSwitch(sw, true);
  }
}

// Short beep at start-up. During a fault, beeps for 0.2 s every second.
void updateBuzzer() {
  unsigned long now = millis();
  bool on = now < beepUntil || (anyFault() && now % 1000 < 200);
  if (on) digitalWrite(PIN_BUZZER, BUZZER_ON_LEVEL);
  else digitalWrite(PIN_BUZZER, BUZZER_OFF_LEVEL);
}


// End of charge
// Stops charging when a cell reaches 4.20 V and the charge current stays
// below C/20 for 30 s. Charging starts again once both cells drop below 4.10 V.
void checkChargeFull(Reading r) {
  float highest = fmaxf(r.cell1, r.cell2);

  if (switchOn[CHG] && highest >= CHG_TERM_V && r.current < CHG_TERM_I_A) {
    if (fullSince == 0) fullSince = millis();
    if (millis() - fullSince >= CHG_TERM_HOLD_MS) {
      chargeFull = true;
      Serial.println("[CHG] charge complete");
      Serial.printf("      max cell %.3f V, current %.3f A\r\n", highest, r.current);
    }
  } else {
    fullSince = 0;
  }

  if (chargeFull && highest < RECHARGE_V) {
    chargeFull = false;
    Serial.print(wrapText("[CHG] ", "cells dropped below the recharge level, charging again"));
  }
}


// Balancing
// Bleeds the higher cell for BAL_ON_MS, pauses for BAL_REST_MS, then checks the gap again.
void stopBalancing() {
  balanceCell = 0;
  bleeding = false;
}

void updateBalancing(Reading r) {
  unsigned long now = millis();
  if (faultStopsBalance() || pulseStep != PULSE_IDLE) {
    stopBalancing();
    return;
  }
  float gap = r.cell1 - r.cell2;   // positive = cell 1 is higher

  if (balanceCell == 0) {
    // Not balancing: start if the gap is too big
    if (fmaxf(r.cell1, r.cell2) >= BAL_MIN_V && fabsf(gap) > BAL_START_V) {
      if (gap > 0) balanceCell = 1;
      else balanceCell = 2;
      bleeding = true;
      balanceStepStart = now;
      Serial.printf("[BAL] start bleeding cell %d (dV = %+.3f V)\r\n", balanceCell, gap);
    }
  } else if (bleeding) {
    // Bleeding: pause when the time is up
    if (now - balanceStepStart >= BAL_ON_MS) {
      bleeding = false;
      balanceStepStart = now;
    }
  } else if (now - balanceStepStart >= BAL_REST_MS) {
    // Pause over: bleed again, or stop if balanced
    float highBy = gap;   // how much higher the bled cell still is
    if (balanceCell == 2) highBy = -gap;
    if (highBy > BAL_STOP_V) {
      bleeding = true;
      balanceStepStart = now;
    } else {
      Serial.printf("[BAL] balanced (dV = %+.3f V)\r\n", gap);
      stopBalancing();
    }
  }
}


// Pulse test (internal resistance)
// Rests, takes a reading, turns on the 5 ohm load, reads again at 100 ms and 1 s,
// then turns the load off. Resistance = voltage drop / current drawn.

// Reason the test can't start, or "" if it can
String pulseBlockedReason() {
  unsigned long now = millis();
  if (pulseStep != PULSE_IDLE) return "a test is already running";
  if (!startupDone) return "still booting";
  if (anyFault()) return "a fault is active";
  if (fminf(latest.cell1, latest.cell2) < UVP_V + PULSE_MIN_MARGIN_V) return "a cell is too low";
  if (fabsf(latest.current) > PULSE_IDLE_I_A) return "current is flowing (unplug charger/load)";
  if (pulseEndTime != 0 && now - pulseEndTime < PULSE_COOLDOWN_MS) {
    unsigned long secondsLeft = (PULSE_COOLDOWN_MS - (now - pulseEndTime)) / 1000 + 1;
    return "wait " + String(secondsLeft) + " s";
  }
  return "";
}

// Called by the dashboard button. If the test can't start, pulseMessage says why.
void startPulseTest() {
  if (pulseStep != PULSE_IDLE) return;
  String reason = pulseBlockedReason();
  if (reason != "") {
    pulseMessage = "not started: " + reason;
  } else {
    unsigned long now = millis();
    pulseStep = PULSE_REST;
    pulseStepStart = now;
    pulseMessage = "resting (CHG and BAL off)";
    traceCount = 0;
    loadOffTime = 0;
    loadWentOn = false;
    loadOnTime = now + PULSE_REST_MS;   // when the load should go on
    updateSwitches();
  }
  Serial.print(wrapText("[PULSE] ", pulseMessage));
}

void stopPulseTest(String why) {
  if (pulseStep == PULSE_LOAD) loadOffTime = millis();
  pulseStep = PULSE_IDLE;
  pulseEndTime = millis();
  updateSwitches();
  pulseMessage = "stopped: " + why;
  Serial.print(wrapText("[PULSE] ", pulseMessage));
}

// Saves the cell voltages for the chart, from 0.5 s before the load goes on
// until 1.5 s after it goes off
void recordTrace(Reading r) {
  unsigned long now = millis();
  bool record = false;
  if (pulseStep == PULSE_REST) record = now + 500 >= loadOnTime;
  if (pulseStep == PULSE_LOAD) record = true;
  if (pulseStep == PULSE_IDLE) record = loadOffTime != 0 && now - loadOffTime <= 1500;
  if (!record || traceCount >= TRACE_SIZE) return;

  trace[traceCount].time = now;
  trace[traceCount].cell1mV = (int)constrain(r.cell1 * 1000.0f, 0.0f, 9999.0f);
  trace[traceCount].cell2mV = (int)constrain(r.cell2 * 1000.0f, 0.0f, 9999.0f);
  traceCount++;
}

// Works out the resistances in mOhm: voltage drop / current drawn x 1000
void saveResult() {
  float drawn100ms = beforeLoad.current - at100ms.current;   // current the load drew (A)
  float drawn1s = beforeLoad.current - at1s.current;

  pulseResult.valid = true;
  pulseResult.cell1_100ms = (beforeLoad.cell1 - at100ms.cell1) / drawn100ms * 1000.0f;
  pulseResult.cell2_100ms = (beforeLoad.cell2 - at100ms.cell2) / drawn100ms * 1000.0f;
  pulseResult.pack_100ms = (beforeLoad.pack - at100ms.pack) / drawn100ms * 1000.0f;
  pulseResult.cell1_1s = (beforeLoad.cell1 - at1s.cell1) / drawn1s * 1000.0f;
  pulseResult.cell2_1s = (beforeLoad.cell2 - at1s.cell2) / drawn1s * 1000.0f;
  pulseResult.pack_1s = (beforeLoad.pack - at1s.pack) / drawn1s * 1000.0f;
  pulseResult.loadCurrent = drawn1s;

  pulseMessage = "done";
  pulseCount++;
  resultTime = pulseEndTime;
  Serial.printf("[PULSE] done, load current %.3f A\r\n", pulseResult.loadCurrent);
  Serial.printf("        Cell 1: 100 ms %.1f, 1 s %.1f mOhm\r\n", pulseResult.cell1_100ms, pulseResult.cell1_1s);
  Serial.printf("        Cell 2: 100 ms %.1f, 1 s %.1f mOhm\r\n", pulseResult.cell2_100ms, pulseResult.cell2_1s);
  Serial.printf("        Pack:   100 ms %.1f, 1 s %.1f mOhm\r\n", pulseResult.pack_100ms, pulseResult.pack_1s);
}

// Moves the test through its steps. Runs on every loop().
void updatePulseTest() {
  if (pulseStep == PULSE_IDLE) return;
  if (anyFault()) {
    stopPulseTest("a fault tripped");
    return;
  }
  unsigned long now = millis();

  if (pulseStep == PULSE_REST) {
    if (now - pulseStepStart < PULSE_REST_MS) return;   // still resting
    beforeLoad = takeReading(PULSE_SAMPLES);
    if (fabsf(beforeLoad.current) > PULSE_IDLE_I_A) {
      stopPulseTest("current appeared during rest");
      return;
    }
    pulseStep = PULSE_LOAD;
    took100ms = false;
    pulseMessage = "load on";
    updateSwitches();                          // turns the load on
    pulseStepStart = switchChangedAt[TEST];    // time everything from the moment the load went on
    loadOnTime = pulseStepStart;
    loadWentOn = true;
    return;
  }

  // The load is on
  unsigned long loadTime = now - pulseStepStart;
  if (!took100ms && loadTime >= PULSE_T1_MS) {
    at100ms = takeReading(PULSE_SAMPLES);
    took100ms = true;
    if (beforeLoad.current - at100ms.current < PULSE_MIN_DI_A) {
      stopPulseTest("no load current (check R10 / TEST_EN)");
      return;
    }
  }
  if (took100ms && loadTime >= PULSE_T2_MS) {
    at1s = takeReading(PULSE_SAMPLES);
    pulseStep = PULSE_IDLE;
    pulseEndTime = millis();
    updateSwitches();                          // turns the load off
    loadOffTime = pulseEndTime;
    saveResult();
  }
}


// Serial monitor summary
// Built every 0.5 s, but only printed when something in it has changed.

// Writes the value with the given format, or "--" if there is no value
void formatOrDash(char* text, int size, const char* format, float value) {
  if (isnan(value)) snprintf(text, size, "--");
  else snprintf(text, size, format, value);
}

String statusText() {
  if (!startupDone) return "STARTING";
  if (anyFault()) return "FAULT";
  if (pulseStep == PULSE_REST) return "PULSE TEST (resting)";
  if (pulseStep == PULSE_LOAD) return "PULSE TEST (load on)";
  if (chargeFull) return "CHARGE COMPLETE";
  if (balanceCell != 0) return "BALANCING CELL " + String(balanceCell);
  return "NORMAL";
}

String cellLine(int cell, float volts, float temp, float rint) {
  char tempText[12];
  char rintText[16];
  char label[16];
  char values[64];
  formatOrDash(tempText, sizeof(tempText), "%.1f C", temp);
  formatOrDash(rintText, sizeof(rintText), "%.0f mOhm", rint);
  snprintf(label, sizeof(label), "Cell %d:    ", cell);
  snprintf(values, sizeof(values), "%.3f V | %s | Ri %s", volts, tempText, rintText);
  return wrapText(label, values);
}

// Labels are padded to the same width so the values line up
void printSummary() {
  Reading r = smooth;
  char values[64];
  String out;

  out += wrapText("Status:    ", statusText());
  out += wrapText("Wi-Fi:     ", ipText());

  snprintf(values, sizeof(values), "%.2f V, current %+.2f A", r.pack, r.current);
  out += wrapText("Pack:      ", values);

  float rint1 = NAN;
  float rint2 = NAN;
  if (pulseResult.valid) {
    rint1 = pulseResult.cell1_1s;
    rint2 = pulseResult.cell2_1s;
  }
  out += cellLine(1, r.cell1, r.temp1, rint1);
  out += cellLine(2, r.cell2, r.temp2, rint2);

  snprintf(values, sizeof(values), "%+.0f mV", (r.cell1 - r.cell2) * 1000);
  out += wrapText("C1-C2:     ", values);

  // Two lines, so an ON/OFF never gets split from its switch name
  snprintf(values, sizeof(values), "CHG %s | DIS %s | TEST %s",
           onOff(switchOn[CHG]), onOff(switchOn[DIS]), onOff(switchOn[TEST]));
  out += wrapText("Switches:  ", values);
  snprintf(values, sizeof(values), "BAL1 %s | BAL2 %s", onOff(switchOn[BAL1]), onOff(switchOn[BAL2]));
  out += wrapText("           ", values);

  String faultList = "";
  for (int f = 0; f < FAULT_COUNT; f++) {
    if (faultOn[f]) faultList += String(FAULTS[f].name) + " ";
  }
  if (faultList == "") faultList = "none";
  out += wrapText("Faults:    ", faultList);

  out += wrapText("Pulse:     ", String(PULSE_NAME[pulseStep]) + " (" + pulseMessage + ")");

  if (!chargeButton && !dischargeButton) out += wrapText("Dashboard: ", "charging and discharging switched off");
  else if (!chargeButton) out += wrapText("Dashboard: ", "charging switched off");
  else if (!dischargeButton) out += wrapText("Dashboard: ", "discharging switched off");

  if (out == lastSummary) return;   // nothing changed
  lastSummary = out;
  Serial.println("------------------------------------------------");
  Serial.print(out);
}


// Web dashboard
// The page is in dashboard.h. It asks /api/status for new readings every second
// (every 0.5 s during a pulse test). Its buttons call the other addresses.

String json;   // the reply being built

// Adds "key":value, to the reply. NAN becomes null.
void addNumber(const char* key, float value, int decimals) {
  json += "\"";
  json += key;
  json += "\":";
  if (isnan(value) || isinf(value)) json += "null";
  else json += String(value, decimals);
  json += ",";
}

// Adds "key":true, or "key":false,
void addBool(const char* key, bool value) {
  json += "\"";
  json += key;
  json += "\":";
  if (value) json += "true";
  else json += "false";
  json += ",";
}

// Removes the comma after the last item, before a } or ]
void dropComma() {
  json.remove(json.length() - 1);
}

// A pulse test result, or NAN (sent as null) before the first test
float resultValue(float value) {
  if (pulseResult.valid) return value;
  return NAN;
}

// Sends a long text in 4 KB parts and resets the watchdog after each part,
// so a slow connection can't make the ESP32 restart
void sendBig(const char* text, int length) {
  for (int start = 0; start < length; start += 4096) {
    int size = length - start;
    if (size > 4096) size = 4096;
    server.sendContent(text + start, size);
    esp_task_wdt_reset();
  }
}

// Sends the dashboard page. The limits from config.h go between the page and
// its script, so the dashboard always uses the same numbers as this sketch.
void handleRoot() {
  json = "var CFG={";
  addNumber("ovpTrip", OVP_V, 2);
  addNumber("ovpClear", OVP_RELEASE_V, 2);
  addNumber("uvpTrip", UVP_V, 2);
  addNumber("uvpClear", UVP_RELEASE_V, 2);
  addNumber("otpTrip", OTP_C, 0);
  addNumber("otpClear", OTP_RELEASE_C, 0);
  addNumber("ocpChgTrip", OCP_CHG_A, 2);
  addNumber("ocpChgClear", 0.8f * OCP_CHG_A, 2);
  addNumber("ocpDisTrip", OCP_DIS_A, 2);
  addNumber("ocpDisClear", 0.8f * OCP_DIS_A, 2);
  addNumber("chgLeakA", CHG_LEAK_A, 2);
  addNumber("rechargeV", RECHARGE_V, 2);
  addNumber("ntcOpenMv", NTC_OPEN_MV, 0);
  addNumber("ntcShortMv", NTC_SHORT_MV, 0);
  addNumber("sensorMinV", SENSOR_MIN_CELL_V, 0);
  addNumber("sensorMaxV", SENSOR_MAX_CELL_V, 0);
  addNumber("balStart", BAL_START_V * 1000, 0);   // mV
  addNumber("balStop", BAL_STOP_V * 1000, 0);     // mV
  addNumber("balMinV", BAL_MIN_V, 2);
  addNumber("balOnMs", BAL_ON_MS, 0);
  addNumber("balRestMs", BAL_REST_MS, 0);
  addNumber("idleA", PULSE_IDLE_I_A, 2);
  addNumber("pulseMinV", UVP_V + PULSE_MIN_MARGIN_V, 2);
  addNumber("testOhm", R_TEST_LOAD_OHM, 0);
  addNumber("restMs", PULSE_REST_MS, 0);
  addNumber("t1Ms", PULSE_T1_MS, 0);
  addNumber("t2Ms", PULSE_T2_MS, 0);
  addNumber("cooldownMs", PULSE_COOLDOWN_MS, 0);
  addNumber("testMaxMs", TEST_MAX_ON_MS, 0);
  dropComma();
  json += "};\n";

  int topLength = strlen(PAGE_TOP);
  int scriptLength = strlen(PAGE_SCRIPT);
  server.setContentLength(topLength + json.length() + scriptLength);
  server.send(200, "text/html", "");
  sendBig(PAGE_TOP, topLength);
  server.sendContent(json);
  sendBig(PAGE_SCRIPT, scriptLength);
}

// Sends a font file from fonts.h. The browser keeps it for a week.
void sendFont(const uint8_t* data, int length) {
  server.sendHeader("Cache-Control", "max-age=604800");
  server.setContentLength(length);
  server.send(200, "font/woff2", "");
  sendBig((const char*)data, length);
}

void handleFontLatin() {
  sendFont(INTER_LATIN, sizeof(INTER_LATIN));
}

void handleFontGreek() {
  sendFont(INTER_GREEK, sizeof(INTER_GREEK));
}

// Sends the latest readings as JSON
void handleStatus() {
  Reading r = smooth;
  unsigned long now = millis();

  json = "{";
  json += "\"fw\":\"";
  json += FW_VERSION;
  json += "\",\"rev\":\"1.1\",\"up\":";
  json += now / 1000;
  json += ",";
  addNumber("packV", r.pack, 3);
  addNumber("current", r.current, 3);

  // Cells
  json += "\"cells\":[{";
  addNumber("v", r.cell1, 4);
  addNumber("t", r.temp1, 1);
  dropComma();
  json += "},{";
  addNumber("v", r.cell2, 4);
  addNumber("t", r.temp2, 1);
  dropComma();
  json += "}],";

  // Switches, and the dashboard's buttons
  json += "\"fets\":{";
  addBool("CHG_EN", switchOn[CHG]);
  addBool("DIS_EN", switchOn[DIS]);
  addBool("TEST_EN", switchOn[TEST]);
  addBool("BAL1_EN", switchOn[BAL1]);
  addBool("BAL2_EN", switchOn[BAL2]);
  dropComma();
  json += "},\"manual\":{";
  addBool("CHG", chargeButton);
  addBool("DIS", dischargeButton);
  dropComma();
  json += "},";
  addBool("chgDone", chargeFull);
  json += "\"balCell\":";
  json += balanceCell;
  json += ",";

  // Active faults
  json += "\"faults\":[";
  bool first = true;
  for (int f = 0; f < FAULT_COUNT; f++) {
    if (faultOn[f]) {
      if (!first) json += ",";
      json += "\"";
      json += FAULTS[f].name;
      json += "\"";
      first = false;
    }
  }
  json += "],";

  // Last pulse test results (mOhm)
  json += "\"rint\":[{";
  addNumber("r100", resultValue(pulseResult.cell1_100ms), 1);
  addNumber("r1s", resultValue(pulseResult.cell1_1s), 1);
  dropComma();
  json += "},{";
  addNumber("r100", resultValue(pulseResult.cell2_100ms), 1);
  addNumber("r1s", resultValue(pulseResult.cell2_1s), 1);
  dropComma();
  json += "}],";

  // Pulse test
  unsigned long stepTime = 0;
  if (pulseStep != PULSE_IDLE) stepTime = now - pulseStepStart;
  float secondsAgo = NAN;
  if (pulseResult.valid) secondsAgo = (now - resultTime) / 1000.0f;

  json += "\"pulse\":{\"state\":\"";
  json += PULSE_NAME[pulseStep];
  json += "\",\"msg\":\"";
  json += pulseMessage;
  json += "\",\"block\":\"";
  json += pulseBlockedReason();
  json += "\",\"phaseMs\":";
  json += stepTime;
  json += ",\"runs\":";
  json += pulseCount;
  json += ",";
  addNumber("ago", secondsAgo, 0);
  addNumber("iLoad", resultValue(pulseResult.loadCurrent), 3);

  // Chart. Times are ms from when the load went on (negative = before).
  json += "\"trace\":{";
  addBool("load", loadWentOn);
  json += "\"off\":";
  if (loadOffTime != 0) json += (long)loadOffTime - (long)loadOnTime;
  else json += "null";
  json += ",\"t\":[";
  for (int i = 0; i < traceCount; i++) {
    if (i > 0) json += ",";
    json += (long)trace[i].time - (long)loadOnTime;
  }
  json += "],\"v1\":[";
  for (int i = 0; i < traceCount; i++) {
    if (i > 0) json += ",";
    json += trace[i].cell1mV;
  }
  json += "],\"v2\":[";
  for (int i = 0; i < traceCount; i++) {
    if (i > 0) json += ",";
    json += trace[i].cell2mV;
  }
  json += "]}}}";

  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);
}

// "Run pulse test" button
void handlePulse() {
  startPulseTest();
  server.send(200, "text/plain", pulseMessage);
}

// "Stop test" button
void handlePulseStop() {
  if (pulseStep != PULSE_IDLE) stopPulseTest("by you");
  server.send(200, "text/plain", pulseMessage);
}

// Charging and Discharging buttons, for example /api/path?path=CHG&on=0
void handlePath() {
  String path = server.arg("path");
  bool on = server.arg("on") == "1";

  if (path == "CHG") chargeButton = on;
  else if (path == "DIS") dischargeButton = on;
  else {
    server.send(400, "text/plain", "path must be CHG or DIS");
    return;
  }
  updateSwitches();

  const char* onText = "off";
  if (on) onText = "on";
  if (path == "CHG") Serial.printf("[PATH] dashboard switched charging %s\r\n", onText);
  else Serial.printf("[PATH] dashboard switched discharging %s\r\n", onText);
  server.send(200, "text/plain", "ok");
}

// Starts the web server once Wi-Fi connects, and reports when Wi-Fi drops or comes back
void checkWifi() {
  bool connected = WiFi.status() == WL_CONNECTED;
  if (connected && !serverStarted) {
    // Which function answers each web address
    server.on("/", handleRoot);
    server.on("/api/status", HTTP_GET, handleStatus);
    server.on("/api/pulse", HTTP_POST, handlePulse);
    server.on("/api/pulse/stop", HTTP_POST, handlePulseStop);
    server.on("/api/path", HTTP_POST, handlePath);
    server.on("/f/inter-latin.woff2", HTTP_GET, handleFontLatin);
    server.on("/f/inter-greek.woff2", HTTP_GET, handleFontGreek);
    server.begin();
    serverStarted = true;
  }
  if (connected && !wifiWasConnected) {
    Serial.printf("[WIFI] connected, IP %s\r\n", WiFi.localIP().toString().c_str());
    Serial.println("       open http://localhost:8180 on your PC");
  }
  if (!connected && wifiWasConnected) {
    Serial.println("[WIFI] disconnected (protection keeps running)");
  }
  wifiWasConnected = connected;
}


// OLED screen (128 x 64)
void drawDottedLine(int y) {
  for (int x = 0; x < 128; x += 2) display.drawPixel(x, y, SSD1306_WHITE);
}

// Normal 6x8 text
void drawText(int x, int y, const char* text) {
  display.setFont(NULL);
  display.setCursor(x, y);
  display.print(text);
}

// Width of a small (TomThumb) text in pixels
int smallTextWidth(const char* text) {
  int16_t boxX, boxY;
  uint16_t width, height;
  display.setFont(&TomThumb);
  display.getTextBounds(text, 0, 10, &boxX, &boxY, &width, &height);
  return width;
}

// Small TomThumb text. If inverted, draws black text on a white box.
// Returns the x just after the text.
int drawSmallText(int x, int baseline, const char* text, bool inverted = false) {
  int width = smallTextWidth(text);
  if (inverted) {
    display.fillRect(x - 1, baseline - 6, width + 2, 7, SSD1306_WHITE);
    display.setTextColor(SSD1306_BLACK);
  }
  display.setCursor(x, baseline);
  display.print(text);
  display.setTextColor(SSD1306_WHITE);
  return x + width;
}

// Writes "T1:25.0°C", or "T1: --" if the thermistor is broken
void formatTemp(char* text, int size, const char* label, float temp) {
  if (isnan(temp)) snprintf(text, size, "%s: --", label);
  else snprintf(text, size, "%s:%.1f\xF8" "C", label, temp);   // \xF8 is the degree sign
}

void drawScreen() {
  if (!oledFound) return;
  unsigned long now = millis();
  if (now - pageChangeTime >= OLED_PAGE_MS) {
    screenPage = (screenPage + 1) % 2;
    pageChangeTime = now;
  }
  Reading r = smooth;
  char text[32];

  display.clearDisplay();
  display.setTextSize(1);
  display.cp437(true);   // character set with the degree and ohm signs
  display.setTextWrap(false);
  display.setTextColor(SSD1306_WHITE);

  // Top left: mode, status and the first fault
  const int ROW1 = 6;
  const int ROW2 = 13;
  const int ROW3 = 20;
  drawSmallText(2, ROW1, "MODE: 2S Mode");

  const char* status;
  if (anyFault()) status = "FAULT";
  else if (pulseStep != PULSE_IDLE) status = "PULSE";
  else if (chargeFull) status = "FULL";
  else status = "NORMAL";
  int x = drawSmallText(2, ROW2, "STATUS: ");
  bool blink = anyFault() && (now / 500) % 2 == 1;   // FAULT flashes
  drawSmallText(x + 2, ROW2, status, blink);

  if (anyFault()) {
    int first = -1;
    int count = 0;
    for (int f = 0; f < FAULT_COUNT; f++) {
      if (faultOn[f]) {
        if (first < 0) first = f;
        count++;
      }
    }
    // The first fault, and how many more, for example "OVP_C1 +2"
    if (count > 1) snprintf(text, sizeof(text), "%s +%d", FAULTS[first].name, count - 1);
    else snprintf(text, sizeof(text), "%s", FAULTS[first].name);
    if (smallTextWidth(text) > 56) snprintf(text, sizeof(text), "%s", FAULTS[first].name);   // too wide
    drawSmallText(2, ROW3, text);
  }
  display.drawFastVLine(60, 0, 22, SSD1306_WHITE);

  // Top right: switches
  const char* testText = onOff(switchOn[TEST]);
  if (pulseStep == PULSE_REST) testText = "REST";
  snprintf(text, sizeof(text), "BAL1:%s", onOff(switchOn[BAL1]));
  drawSmallText(64, ROW1, text);
  snprintf(text, sizeof(text), "BAL2:%s", onOff(switchOn[BAL2]));
  drawSmallText(64, ROW2, text);
  snprintf(text, sizeof(text), "TEST:%s", testText);
  drawSmallText(64, ROW3, text);
  snprintf(text, sizeof(text), "CHG:%s", onOff(switchOn[CHG]));
  drawSmallText(98, ROW1, text);
  snprintf(text, sizeof(text), "DIS:%s", onOff(switchOn[DIS]));
  drawSmallText(98, ROW2, text);
  display.drawFastHLine(0, 22, 128, SSD1306_WHITE);

  // Middle: readings
  const int LINE1 = 25;
  const int LINE2 = 34;
  const int LINE3 = 43;
  if (screenPage == 0) {
    // Page 1: voltages, current and temperatures
    snprintf(text, sizeof(text), "Vpack:%.2fV", r.pack);
    drawText(0, LINE1, text);
    snprintf(text, sizeof(text), "I:%+.2fA", r.current);
    drawText(72, LINE1, text);
    snprintf(text, sizeof(text), "C1:%.3fV", r.cell1);
    drawText(0, LINE2, text);
    formatTemp(text, sizeof(text), "T1", r.temp1);
    drawText(72, LINE2, text);
    snprintf(text, sizeof(text), "C2:%.3fV", r.cell2);
    drawText(0, LINE3, text);
    formatTemp(text, sizeof(text), "T2", r.temp2);
    drawText(72, LINE3, text);
  } else {
    // Page 2: SoC, SoH and internal resistance. SoC and SoH aren't simulated, so they show "--".
    for (int cell = 1; cell <= 2; cell++) {
      int column = 0;
      float rint = pulseResult.cell1_1s;
      if (cell == 2) {
        column = 66;
        rint = pulseResult.cell2_1s;
      }
      snprintf(text, sizeof(text), "SoC C%d:--", cell);
      drawText(column, LINE1, text);
      snprintf(text, sizeof(text), "SoH C%d:--", cell);
      drawText(column, LINE2, text);
      if (pulseResult.valid) snprintf(text, sizeof(text), "Ri C%d:%.0fm\xEA", cell, rint);   // \xEA is the ohm sign
      else snprintf(text, sizeof(text), "Ri C%d:--", cell);
      drawText(column, LINE3, text);
    }
  }

  // Bottom: IP address, uptime and page number
  drawDottedLine(53);
  const int BOTTOM = 61;
  drawSmallText(2, BOTTOM, ipText().c_str());

  unsigned long up = now / 1000;   // seconds since start-up
  if (up < 100) snprintf(text, sizeof(text), "Uptime: %lus", up);
  else if (up < 6000) snprintf(text, sizeof(text), "Uptime: %lum", up / 60);
  else snprintf(text, sizeof(text), "Uptime: %luh", up / 3600);
  drawSmallText(66, BOTTOM, text);

  snprintf(text, sizeof(text), "%d/2", screenPage + 1);
  drawSmallText(127 - smallTextWidth(text), BOTTOM, text);   // right-aligned

  display.setFont(NULL);
  display.display();
}


// Setup & main loop

void setup() {
  // Turn every switch off first. Setting the level before making the pin an output
  // stops it blipping LOW (on) for a moment.
  for (int sw = 0; sw < SWITCH_COUNT; sw++) {
    gpio_set_level((gpio_num_t)SWITCH_PIN[sw], 1);
    pinMode(SWITCH_PIN[sw], OUTPUT);
    digitalWrite(SWITCH_PIN[sw], SW_OFF_LEVEL);
    switchOn[sw] = false;
  }
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, BUZZER_OFF_LEVEL);

  Serial.begin(115200);
  delay(50);
  Serial.print("\r\n=== 2S BMS Profiler, Wokwi simulation ===\r\n");
  Serial.printf("Firmware %s\r\n", FW_VERSION);

  analogReadResolution(12);   // readings from 0 to 4095

  // OLED. If it's missing, carry on without it so protection keeps running.
  Wire.begin(PIN_SDA, PIN_SCL);
  oledFound = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  if (oledFound) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 16);
    display.println("BMS Profiler Rev 1.1");
    display.setCursor(0, 32);
    display.println("Booting...");
    display.display();
  } else {
    Serial.println("OLED not found, carrying on without it");
  }

  // Join Wokwi's Wi-Fi (open, channel 6)
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin("Wokwi-GUEST", "", 6);

  // Watchdog: restarts the ESP32 if loop() gets stuck for more than 5 s
  esp_task_wdt_config_t watchdog;
  watchdog.timeout_ms = WDT_TIMEOUT_MS;
  watchdog.idle_core_mask = 0;
  watchdog.trigger_panic = true;
  if (esp_task_wdt_init(&watchdog) == ESP_ERR_INVALID_STATE) {
    esp_task_wdt_reconfigure(&watchdog);   // already running, so just update it
  }
  esp_task_wdt_add(NULL);

  startTime = millis();
  beepUntil = startTime + 150;   // short beep at start-up
}

void loop() {
  esp_task_wdt_reset();   // tell the watchdog we're still running
  checkWifi();
  if (serverStarted) server.handleClient();
  updatePulseTest();

  unsigned long now = millis();

  // Every 100 ms: read the sensors, check faults and set the switches
  if (now - lastReadTime >= FAST_PERIOD_MS) {
    lastReadTime = now;
    latest = takeReading(FAST_SAMPLES);
    updateSmooth(latest);
    recordTrace(latest);

    if (!startupDone && now - startTime >= BOOT_SETTLE_MS) {
      startupDone = true;
      Serial.println("[BOOT] readings settled, switches enabled");
    }

    checkFaults(latest);
    if (startupDone) {
      checkChargeFull(latest);
      updateBalancing(latest);
    }
    updateSwitches();
    updateBuzzer();
  }

  // Every 0.5 s: redraw the OLED, and print the summary if anything changed
  if (now - lastScreenTime >= OLED_PERIOD_MS) {
    lastScreenTime = now;
    drawScreen();
    printSummary();
  }
}
