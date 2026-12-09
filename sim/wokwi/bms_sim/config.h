// config for wokwi simulation sketch
#pragma once

#define FW_VERSION "1.1.0-sim"

// Analog inputs 
#define PIN_VPACK    36   // Vpack
#define PIN_VMID     39   // Vmid
#define PIN_ISENSE   34   // current sensor output (ACS712)
#define PIN_NTC1     35   // thermistor on cell 1
#define PIN_NTC2     32   // thermistor on cell 2

// Switch outputs 
#define PIN_CHG      25   // charge path
#define PIN_DIS      26   // discharge path
#define PIN_TEST     13   // 5 ohm test load for pulse test
#define PIN_BAL1     18   // bleed resistor (cell 1)
#define PIN_BAL2     27   // bleed resistor (cell 2)
#define PIN_BUZZER   14

#define PIN_SDA      21   // OLED
#define PIN_SCL      22
#define OLED_ADDR    0x3C

// mosfet switch polarity: LOW = on, HIGH = off
#define SW_ON_LEVEL       LOW
#define SW_OFF_LEVEL      HIGH
#define BUZZER_ON_LEVEL   LOW
#define BUZZER_OFF_LEVEL  HIGH

// converting ADC readings to real-world values using the gain values below
const float VPACK_DIV_GAIN   = 38.73f / 138.73f; // 100k on top, 47k parallel 220k (38.73k) at the bottom
const float VMID_DIV_GAIN    = 47.0f / 147.0f;   // 100k/47k voltage divider
const float ISENSE_DIV_GAIN  = 20.0f / 30.0f;   // 10k/20k divider
const float ACS_ZERO_V       = 2.500f;          // acs712 runs at 5v. when current is at 0A, it outputs 2.5V (from data sheet)
const float ACS_SENS_V_PER_A = 0.185f;          // increase by 185 mV per amp of current (from data sheet)
// flip current sensor reading so (-) represents discharge and (+) represents charge
const bool ACS_INVERT = true;

// NTC thermistor parameters
const float NTC_VCC_MV   = 3300.0f;
const float NTC_R_FIXED  = 10000.0f;
const float NTC_R25      = 10000.0f;   // NTC resistance at 25 C (from data sheet)
const float NTC_BETA     = 3980.0f;    // from data sheet
const float NTC_OPEN_MV  = 50.0f;      // OC NTC volt threshold
const float NTC_SHORT_MV = 3250.0f;    // SC NTC volt threshold


const float R_BAL_OHM        = 20.0f;    // bleed resistors (R18, R24) (not used in the sim)
const float R_TEST_LOAD_OHM  = 5.0f;     // test load (R10)
const float CELL_RATED_MAH   = 2500.0f;  // capacity of a new 18650 cell (from datasheet)
const float P_SELF_W         = 0.75f;    // power lost in the BMS itself when the battery is not charging or discharging (not used in the sim)

// protection limits (trips faults)
const float OVP_V           = 4.26f;   // overvolt (4.20 +- 0.05 V for fully charged Li-ion cell based on datasheet)
const float OVP_RELEASE_V   = 4.15f;
const float UVP_V           = 2.75f;   // undervolt (2.75 V for fully discharged Li-ion cell based on datasheet)
const float UVP_RELEASE_V   = 3.20f;
const float OCP_CHG_A       = 1.25f;   // highest charge current allowed (from datasheet)
const float OCP_DIS_A       = -2.50f;  // highest discharge current allowed (from datasheet)
const float OTP_C           = 45.0f;   // overtemp threshold (from datasheet)
const float OTP_RELEASE_C   = 43.0f;
const float CHG_LEAK_A      = 0.10f;   // charge current that still flows while CHG is off
const float SENSOR_MIN_CELL_V = 1.0f;  // lower threshold for cell voltage
const float SENSOR_MAX_CELL_V = 5.0f;  // upper threshold for cell voltage
const int   FAULT_PERSIST   = 3;       // 3 readings in a row before tripping fault
const int   CHG_LEAK_PERSIST = 10;     // 10 readings in a row before tripping charge leak fault
const int   FAULT_CLEAR_PERSIST = 20;  // 20 safe readings in a row before clearing fault

// end of charge conditions before turning CHG off
const float CHG_TERM_V      = 4.20f;
const float CHG_TERM_I_A    = 0.05f * CELL_RATED_MAH / 1000; // current drop below 0.05 * 2500 mAh
const float RECHARGE_V      = 4.10f;

// balancing
const float BAL_START_V     = 0.10f;   // start bleeding the higher cell when the gap is bigger than this
const float BAL_STOP_V      = 0.03f;   // stop when the gap is smaller than this
const float BAL_MIN_V       = 3.80f;   // only balance when a cell is above this (close to full)

// pulse test parameters
const float PULSE_IDLE_I_A     = 0.05f;  // the current must be below this before the test can start
const float PULSE_MIN_DI_A     = 0.50f;  // stop the test if the load draws less than this
const float PULSE_MIN_MARGIN_V = 0.20f;  // both cells must be at least 0.2 V above UVP
const uint32_t PULSE_T1_MS     = 100;    // first reading, 100 ms (0.1 s) after the load turns on
const uint32_t PULSE_T2_MS     = 1000;   // second reading, after 1000ms (1 s)
const uint32_t TEST_MAX_ON_MS  = 3000;   // the load is never left on longer than this
const int      PULSE_SAMPLES   = 64;     // average readings for each pulse test

// timings
const uint32_t FAST_PERIOD_MS   = 100;    // read the sensors and check faults every 100 ms
const int      FAST_SAMPLES     = 32;     // ADC readings averaged per pin
const float    EMA_ALPHA        = 0.20f;  // smoothing for the OLED and dashboard (smaller = smoother but slower)
const uint32_t BOOT_SETTLE_MS   = 1000;   // keep every switch off for the first second to settle battery cells and sensors
const uint32_t OLED_PERIOD_MS   = 500;    // refresh OLED and check the serial summary every 0.5 s
const uint32_t OLED_PAGE_MS     = 3000;   // change the OLED page every 3 s (from page 1 to page 2 vice versa)
const uint32_t WDT_TIMEOUT_MS   = 5000;   // restart the ESP32 if loop() freezes for more than 5 s
const uint32_t CHG_TERM_HOLD_MS = 30000;  // 30 s hold for the CHG_OFF conditions to be met before turning CHG off


// Wokwi specific timings (for simulation, not real hardware)
const uint32_t PULSE_REST_MS     = 5000;   // rest before the pulse test
const uint32_t PULSE_COOLDOWN_MS = 10000;  // wait between two pulse tests
const uint32_t BAL_ON_MS         = 10000;  // 10 s bleed
const uint32_t BAL_REST_MS       = 2000;   // 2 s then pause and check the cells again