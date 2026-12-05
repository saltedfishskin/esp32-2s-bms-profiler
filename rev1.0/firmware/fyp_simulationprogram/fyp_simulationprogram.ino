#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// wifi and web server config 
const char* ssid = "Wokwi-GUEST";
const char* password = "";
WebServer server(80);


// pin definitions (All Analog Inputs on ADC1)
#define PIN_I_SENSE   35  // Voltage Divider of VIOUT ACS712 (ADC1)
#define PIN_V_PACK    32  // Midpoint of R3 and R4 - Pack Voltage (ADC1)
#define PIN_V_MID     36  // Midpoint of R7 and R8 - Cell 1 Voltage (VP / ADC1)
#define PIN_TEMP1     39  // NTC BAT1 (VN / ADC1)
#define PIN_TEMP2     34  // NTC BAT2 (ADC1)

// Digital Outputs (Actuators)
#define PIN_CHG_EN    27  // Gate of CHG_EN
#define PIN_DIS_EN    33  // Gate of DIS_EN
#define PIN_BAL_EN    25  // Gate of BAL_EN
#define PIN_BUZZER    19  // Buzzer

// oled config (hardware default: D21 SDA, D22 SCL) (size: 128 x 64)
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);


// constants for voltage and current calculations
const float V_REF = 3.3;
const float ADC_MAX = 4095.0;
const float V_DIV_RATIO = 3.127;     // (100k + 47k) / 47k
const float I_ZERO_V = 1.25;         // ACS712 2.5V zero-point scaled by 10k/10k
const float I_SENSITIVITY = 0.050;   // 100mV/A scaled by 10k/10k

const float MAX_CELL_V = 4.25;
const float MIN_CELL_V = 3.00;
const float MAX_TEMP_C = 45.0;
const float BALANCE_DIFF = 0.05;

// Live state variables shared between BMS loop and Web Server
float real_pack_v = 0.0, cell1_v = 0.0, cell2_v = 0.0;
float current_A = 0.0, temp1_C = 0.0, temp2_C = 0.0;
bool chg_state = false, dis_state = false, bal_state = false, fault_detected = false;

unsigned long lastUpdate = 0;
const unsigned long UPDATE_INTERVAL = 250; // 250ms refresh rate


// web dashboard HTML
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>2S Li-Ion BMS Profiler</title>
  <style>
    body { font-family: Arial, sans-serif; background: #121212; color: #f0f0f0; margin: 0; padding: 20px; }
    h2 { text-align: center; color: #4fc3f7; margin-bottom: 5px; }
    .status { text-align: center; font-size: 1.2em; font-weight: bold; padding: 10px; border-radius: 8px; margin: 15px auto; max-width: 500px; }
    .ok { background: #1b5e20; color: #a5d6a7; }
    .fault { background: #b71c1c; color: #ffcdd2; }
    .grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(150px, 1fr)); gap: 15px; max-width: 600px; margin: 0 auto; }
    .card { background: #1e1e1e; padding: 15px; border-radius: 10px; text-align: center; box-shadow: 0 4px 6px rgba(0,0,0,0.3); }
    .label { font-size: 0.85em; color: #aaa; margin-bottom: 6px; }
    .val { font-size: 1.6em; font-weight: bold; color: #fff; }
    .badge-on { color: #66bb6a; }
    .badge-off { color: #ef5350; }
  </style>
</head>
<body>
  <h2>2S Li-Ion BMS Profiler</h2>
  <div id="statusBox" class="status ok">STATUS: INITIALIZING...</div>
  <div class="grid">
    <div class="card"><div class="label">Pack Voltage</div><div class="val" id="pack">-- V</div></div>
    <div class="card"><div class="label">Cell 1 Voltage</div><div class="val" id="c1">-- V</div></div>
    <div class="card"><div class="label">Cell 2 Voltage</div><div class="val" id="c2">-- V</div></div>
    <div class="card"><div class="label">Pack Current</div><div class="val" id="curr">-- A</div></div>
    <div class="card"><div class="label">Temp 1 (BAT1)</div><div class="val" id="t1">-- &deg;C</div></div>
    <div class="card"><div class="label">Temp 2 (BAT2)</div><div class="val" id="t2">-- &deg;C</div></div>
    <div class="card"><div class="label">Charge MOSFET</div><div class="val" id="chg">--</div></div>
    <div class="card"><div class="label">Discharge MOSFET</div><div class="val" id="dis">--</div></div>
    <div class="card"><div class="label">Passive Balance</div><div class="val" id="bal">--</div></div>
  </div>
  <script>
    function updateData() {
      fetch('/data').then(r => r.json()).then(d => {
        document.getElementById('pack').innerText = d.pack.toFixed(2) + ' V';
        document.getElementById('c1').innerText = d.c1.toFixed(2) + ' V';
        document.getElementById('c2').innerText = d.c2.toFixed(2) + ' V';
        document.getElementById('curr').innerText = d.current.toFixed(2) + ' A';
        document.getElementById('t1').innerText = d.t1.toFixed(1) + ' \u00B0C';
        document.getElementById('t2').innerText = d.t2.toFixed(1) + ' \u00B0C';
        
        const sb = document.getElementById('statusBox');
        sb.innerText = d.fault ? 'STATUS: FAULT DETECTED!' : 'STATUS: NORMAL (OK)';
        sb.className = d.fault ? 'status fault' : 'status ok';

        setBadge('chg', d.chg);
        setBadge('dis', d.dis);
        setBadge('bal', d.bal);
      }).catch(e => console.log(e));
    }
    function setBadge(id, state) {
      const el = document.getElementById(id);
      el.innerText = state ? 'ON' : 'OFF';
      el.className = 'val ' + (state ? 'badge-on' : 'badge-off');
    }
    setInterval(updateData, 1000);
    updateData();
  </script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", INDEX_HTML);
}

void handleData() {
  String json = "{";
  json += "\"pack\":" + String(real_pack_v, 2) + ",";
  json += "\"c1\":" + String(cell1_v, 2) + ",";
  json += "\"c2\":" + String(cell2_v, 2) + ",";
  json += "\"current\":" + String(current_A, 2) + ",";
  json += "\"t1\":" + String(temp1_C, 1) + ",";
  json += "\"t2\":" + String(temp2_C, 1) + ",";
  json += "\"chg\":" + String(chg_state ? "true" : "false") + ",";
  json += "\"dis\":" + String(dis_state ? "true" : "false") + ",";
  json += "\"bal\":" + String(bal_state ? "true" : "false") + ",";
  json += "\"fault\":" + String(fault_detected ? "true" : "false");
  json += "}";
  server.send(200, "application/json", json);
}


// setup
void setup() {
  Serial.begin(115200);

  pinMode(PIN_CHG_EN, OUTPUT);
  pinMode(PIN_DIS_EN, OUTPUT);
  pinMode(PIN_BAL_EN, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  digitalWrite(PIN_CHG_EN, LOW);
  digitalWrite(PIN_DIS_EN, LOW);
  digitalWrite(PIN_BAL_EN, LOW);
  digitalWrite(PIN_BUZZER, LOW);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 15);
  display.println("BMS Profiler Booting");
  display.setCursor(0, 35);
  display.println("Connecting WiFi...");
  display.display();

  WiFi.begin(ssid, password, 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
  Serial.println("HTTP Web Server started on port 80");
}


// main loop
void loop() {
  server.handleClient();

  if (millis() - lastUpdate >= UPDATE_INTERVAL) {
    lastUpdate = millis();

    // Read ADC Inputs
    float adc_pack = analogRead(PIN_V_PACK);
    float adc_mid  = analogRead(PIN_V_MID);
    float adc_amp  = analogRead(PIN_I_SENSE);
    float adc_t1   = analogRead(PIN_TEMP1);
    float adc_t2   = analogRead(PIN_TEMP2);

    // Voltage Math
    real_pack_v = ((adc_pack / ADC_MAX) * V_REF) * V_DIV_RATIO;
    cell1_v     = ((adc_mid / ADC_MAX) * V_REF) * V_DIV_RATIO;
    cell2_v     = real_pack_v - cell1_v;

    // Current Math
    float v_amp_pin = (adc_amp / ADC_MAX) * V_REF;
    current_A = (v_amp_pin - I_ZERO_V) / I_SENSITIVITY;

    // Temperature Math
    temp1_C = (adc_t1 / ADC_MAX) * 100.0;
    temp2_C = (adc_t2 / ADC_MAX) * 100.0;

    // fault evaluation
    fault_detected = (temp1_C > MAX_TEMP_C || temp2_C > MAX_TEMP_C ||
                      cell1_v > MAX_CELL_V || cell2_v > MAX_CELL_V ||
                      cell1_v < MIN_CELL_V || cell2_v < MIN_CELL_V);

    if (fault_detected) {
      chg_state = false;
      dis_state = false;
      digitalWrite(PIN_BUZZER, HIGH);
    } else {
      chg_state = true;
      dis_state = true;
      digitalWrite(PIN_BUZZER, LOW);
    }

    bal_state = (cell1_v > (cell2_v + BALANCE_DIFF) && !fault_detected);

    digitalWrite(PIN_CHG_EN, chg_state ? HIGH : LOW);
    digitalWrite(PIN_DIS_EN, dis_state ? HIGH : LOW);
    digitalWrite(PIN_BAL_EN, bal_state ? HIGH : LOW);

    // update OLED
    display.clearDisplay();
    display.setCursor(0, 0);
    display.print("Pack: "); display.print(real_pack_v, 2); display.print("V");

    display.setCursor(0, 10);
    display.print("C1:"); display.print(cell1_v, 2); display.print("V ");
    display.print("C2:"); display.print(cell2_v, 2); display.print("V");

    display.setCursor(0, 22);
    display.print("Curr: "); display.print(current_A, 2); display.print("A");

    display.setCursor(0, 34);
    display.print("T1:"); display.print(temp1_C, 0); display.print("C ");
    display.print("T2:"); display.print(temp2_C, 0); display.print("C");

    display.setCursor(0, 46);
    display.print("IP: "); display.print(WiFi.localIP());

    display.setCursor(0, 56);
    display.print(fault_detected ? "STATUS: FAULT!" : "STATUS: OK");
    display.display();
  }
}