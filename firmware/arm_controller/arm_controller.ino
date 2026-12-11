/*
  8-ARM CONTROLLER  (ESP32 + PCA9685 + 16x MG996R 360)
  Connect from the website by BLUETOOTH, USB CABLE or WI-FI.
  ----------------------------------------------------------
  Website: https://sarthak150.github.io/robotic-arm-controller/
    Bluetooth : Chrome on Android or a computer  (iPhone: the "Bluefy" app), name "ESP32_Antenna"
    USB cable : Chrome / Edge on a computer, ESP32 plugged in by USB.
                Close the Arduino Serial Monitor first (only one program can use the port).
    Wi-Fi     : the ESP32 serves the same page itself. Open http://robotarm.local
                or the IP printed in the Serial Monitor, from any browser on the same Wi-Fi.
                No router? Join Wi-Fi "ESP32_Control" (password Antenna123) and open http://192.168.4.1

  Board  : ESP32 Dev Module, board package "esp32" version 3.3.4 (not 4.x).
           Tools > Partition Scheme > "Huge APP (3MB No OTA)"  <-- required
  Driver : PCA9685 16-channel board  (SDA = GPIO21, SCL = GPIO22)
  Library: "Adafruit PWM Servo Driver Library" (Library Manager).
           BLE, WiFi, WebServer, ESPmDNS and Preferences come with the ESP32 board package.
  Files  : keep page.h in the same folder as this sketch (it is the website, for Wi-Fi).

  Wiring (pairs): Arm 1 = CH0 base + CH1 top, Arm 2 = CH2 + CH3 ... Arm 8 = CH14 + CH15

  360 SERVOS: a 360 servo has no angle sensor. It only spins or stops, so this sketch
  spins each motor for (degrees / measured speed) and keeps an ESTIMATE of the angle.
  Calibrate each motor once from the website, then use "Set zero" when arms drift.

  Power: 16 MG996R can draw over 10 A. Feed the PCA9685 V+ from a separate 5-6 V
  supply rated for that, and join its GND to the ESP32 GND.

  ---- Protocol (same text lines on Bluetooth, USB and Wi-Fi) ----
  Website -> ESP32                       ESP32 -> website
    S a b t   move (a = -1 all, 0..7)      E m l b0 t0 ... b7 t7   estimated angles
    X         stop all                     G b0 t0 ... b7 t7       target angles
    Z a       set zero                     P b t b t b t b t       saved positions
    P i b t   save position i (0..3)       C m stop off fwd back   motor calibration
    L on a    loop on/off                  I text                  info message
    Q         send everything              # text                  debug (ignored by website)
    E         send live angles
    C m       read calibration of motor m
    CS m v / CO m v / CF m v / CB m v      set stop pulse / spin power / fwd / back
    CA m      copy spin power + speeds of m to all motors
    T m d     test spin 1 s (d = 1 or -1)
    N m d     nudge (drift fix)
    TA        test every motor one by one   TW   quick wiggle of all motors
    MT 180 / MT 360   set motor type          M 180 | M 360           motor type
    WS ssid<TAB>pass   save home Wi-Fi     W apIP homeIP ssid      Wi-Fi addresses
    WI        send Wi-Fi addresses
  Wi-Fi: GET /cmd?c=<line> returns the reply lines.
*/

#include <Arduino.h>
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 4
#error "Use ESP32 board package 3.3.4: Tools > Board > Boards Manager > esp32 > pick version 3.3.4 > Install. (Version 4 changed the Bluetooth library.)"
#endif
#include <Wire.h>
#include <Preferences.h>
#include <Adafruit_PWMServoDriver.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include "page.h"

// ======================= MY SETTINGS =======================
#define BLE_NAME   "ESP32_Antenna"   // Bluetooth name shown on the phone
const char* HOME_SSID = "YOUR_WIFI_NAME";      // your 2.4 GHz Wi-Fi (or set it from the website)
const char* HOME_PASS = "YOUR_WIFI_PASSWORD";
const char* AP_SSID   = "ESP32_Control";       // ESP32's own hotspot (always on) -> http://192.168.4.1
const char* AP_PASS   = "Antenna123";          // 8+ characters
const char* HOSTNAME  = "robotarm";            // -> http://robotarm.local
#define NUM_ARMS   8
#define MIN_ANGLE -90
#define MAX_ANGLE  90
#define HOLD_MS  1500           // loop: time at each saved position
#define NUDGE_MS  80
#define BOOT_TEST     true      // power-on: each motor moves a little, one after another
#define CONNECT_WIGGLE true     // website connects: all motors wiggle once
#define TEST_MS      250        // how long each test move spins
#define TEST_DEG      15        // 180-degree motors: how far each test move turns

// Motor type (can also be changed on the website, and is then remembered):
//   180 = normal MG996R: goes to an exact angle and holds it
//   360 = MG996R 360 continuous: angle is estimated from spin time (needs calibration)
#define DEFAULT_MOTOR_TYPE 180
#define POS_MIN_US  500         // 180 motors: pulse at -90 deg (your old code used 1000)
#define POS_MAX_US 2500         // 180 motors: pulse at +90 deg (your old code used 2000)
#define POS_SPEED   120         // 180 motors: degrees per second when moving

const int BASE_CH[NUM_ARMS] = {0, 2, 4, 6, 8, 10, 12, 14};
const int TOP_CH [NUM_ARMS] = {1, 3, 5, 7, 9, 11, 13, 15};
bool INVERT_BASE[NUM_ARMS] = {false, false, false, false, false, false, false, false};
bool INVERT_TOP [NUM_ARMS] = {false, false, false, false, false, false, false, false};
// ===========================================================

#define SERVICE_UUID "6e400001-b5a3-f393-e0a9-e50e24dcca9e"
#define RX_UUID      "6e400002-b5a3-f393-e0a9-e50e24dcca9e"   // website writes here
#define TX_UUID      "6e400003-b5a3-f393-e0a9-e50e24dcca9e"   // ESP32 notifies here

#define SERVO_FREQ 50
Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver(0x40);
Preferences prefs;

struct Cal { int16_t stopUs; int16_t offUs; float fwd; float back; };
Cal cal[16];
bool inv[16];
float est[16], startEst[16], target[16];
int   dirv[16];
unsigned long t0[16], endMs[16];
bool  active[16], track[16];

int16_t presets[4][2] = {{0, 0}, {-45, 60}, {45, -60}, {-90, 90}};
bool loopOn = false; int loopIdx = 0, loopArm = -1; unsigned long holdUntil = 0;

BLEServer* bleServer = nullptr;
BLECharacteristic* txChar = nullptr;
volatile bool bleConnected = false;
QueueHandle_t cmdQueue;
unsigned long lastStateMs = 0;

WebServer server(80);
bool serialActive = false;      // becomes true when the website talks over USB
bool capturing = false;         // true while answering a Wi-Fi request
String httpBuf, serialBuf;
bool staReported = false;
bool pcaFound = false;          // servo board answered on I2C at boot

// motor test: 1 = one motor after another, 2 = all motors together
int testMode = 0, testStep = 0;
unsigned long testNext = 0, lastWiggle = 0;
String wifiSsid, wifiPass;      // home Wi-Fi (from the website, or MY SETTINGS)
int motorType = DEFAULT_MOTOR_TYPE;   // 180 or 360

// ---------------- storage ----------------
void loadSettings() {
  for (int m = 0; m < 16; m++) cal[m] = {1500, 100, 120.0f, 120.0f};
  if (prefs.getBytesLength("cal") == sizeof(cal)) prefs.getBytes("cal", cal, sizeof(cal));
  if (prefs.getBytesLength("pre") == sizeof(presets)) prefs.getBytes("pre", presets, sizeof(presets));
  motorType = prefs.getInt("mt", DEFAULT_MOTOR_TYPE) == 360 ? 360 : 180;
}
void saveCal()     { prefs.putBytes("cal", cal, sizeof(cal)); }
void savePresets() { prefs.putBytes("pre", presets, sizeof(presets)); }

// ---------------- motors ----------------
void writePulse(int ch, int us) { pca.setPWM(ch, 0, (int)(us * 4096.0 * SERVO_FREQ / 1000000.0)); }
// 180 motors: pulse for an angle
int anglePulse(int m, float a) {
  a = constrain(a, MIN_ANGLE, MAX_ANGLE);
  if (inv[m]) a = -a;
  return POS_MIN_US + (int)((a - MIN_ANGLE) * (POS_MAX_US - POS_MIN_US) / (float)(MAX_ANGLE - MIN_ANGLE));
}
// "stop": 360 = stop pulse; 180 = hold the current angle
void writeStop(int m) {
  if (motorType == 360) writePulse(m, cal[m].stopUs);
  else writePulse(m, anglePulse(m, est[m]));
}
// "spin": 360 = turn one way; 180 = step TEST_DEG away from the current angle (tests / nudge)
void writeSpin(int m, int d) {
  if (motorType == 360) writePulse(m, cal[m].stopUs + (inv[m] ? -d : d) * cal[m].offUs);
  else writePulse(m, anglePulse(m, est[m] + d * TEST_DEG));
}
float speedOf(int m, int dir) {
  if (motorType == 180) return POS_SPEED;
  return dir > 0 ? cal[m].fwd : cal[m].back;
}

float liveEst(int m) {
  if (!(active[m] && track[m])) return est[m];
  float sp = speedOf(m, dirv[m]);
  float e = startEst[m] + dirv[m] * sp * (millis() - t0[m]) / 1000.0f;
  return dirv[m] > 0 ? min(e, target[m]) : max(e, target[m]);
}

void moveMotor(int m, float tgt) {
  tgt = constrain(tgt, MIN_ANGLE, MAX_ANGLE);
  float cur = liveEst(m);
  est[m] = cur; active[m] = false; target[m] = tgt;
  float diff = tgt - cur;
  if (fabs(diff) < 0.5f) { est[m] = tgt; writeStop(m); return; }
  dirv[m] = diff > 0 ? 1 : -1;
  float sp = max(1.0f, speedOf(m, dirv[m]));
  startEst[m] = cur; t0[m] = millis();
  endMs[m] = t0[m] + (unsigned long)(fabs(diff) / sp * 1000.0f);
  active[m] = true; track[m] = true;
  if (motorType == 360) writeSpin(m, dirv[m]);   // 180 motors are stepped in service()
}

void rawRun(int m, int d, unsigned long ms) {
  est[m] = liveEst(m); target[m] = est[m];
  dirv[m] = d; t0[m] = millis(); endMs[m] = t0[m] + ms;
  active[m] = true; track[m] = false;
  writeSpin(m, d);
}

void haltMotor(int m) { est[m] = liveEst(m); target[m] = est[m]; active[m] = false; writeStop(m); }
void stopAll()        { loopOn = false; testMode = 0; for (int m = 0; m < 16; m++) haltMotor(m); }
bool anyMoving()      { for (int m = 0; m < 16; m++) if (active[m] && track[m]) return true; return false; }

void moveArms(int arm, float b, float t) {
  for (int a = 0; a < NUM_ARMS; a++) {
    if (arm >= 0 && a != arm) continue;
    moveMotor(BASE_CH[a], b);
    moveMotor(TOP_CH[a],  t);
  }
}

void sendTargets();
void sendLine(String s);

void startTest(int mode) {
  if (testMode) return;
  loopOn = false;
  testMode = mode; testStep = 0; testNext = millis();
}

// Each test move spins forward then back by the same time, so the arm
// ends where it started and the angle reading is not changed.
void runTestStep();
void runTest() {                     // guard: sendLine() can call service() again
  static bool busy = false;
  if (busy || !testMode || (long)(millis() - testNext) < 0) return;
  busy = true;
  runTestStep();
  busy = false;
}
void runTestStep() {
  if (testMode == 1) {                         // one motor after another
    int m = testStep / 2;
    if (m >= 16) { testMode = 0; sendLine("I Motor test finished"); return; }
    int a = m / 2;
    if (testStep % 2 == 0) {
      sendLine("I Testing Arm " + String(a + 1) + (m % 2 ? " - Motor 2 top" : " - Motor 1 base") + " (CH" + String(m) + ")");
      rawRun(m, 1, TEST_MS);
      testNext = millis() + TEST_MS + 80;
    } else {
      rawRun(m, -1, TEST_MS);
      testNext = millis() + TEST_MS + 250;
    }
  } else {                                     // all motors together, twice
    if (testStep >= 4) { testMode = 0; return; }
    for (int m = 0; m < 16; m++) rawRun(m, testStep % 2 ? -1 : 1, TEST_MS);
    testNext = millis() + TEST_MS + 80;
  }
  testStep++;
}

void service() {
  unsigned long now = millis();
  for (int m = 0; m < 16; m++) {
    if (active[m] && (long)(now - endMs[m]) >= 0) {
      if (track[m]) est[m] = target[m];
      active[m] = false;
      writeStop(m);
    }
  }
  static unsigned long lastPos = 0;            // 180 motors: glide toward the target
  if (motorType == 180 && now - lastPos >= 20) {
    lastPos = now;
    for (int m = 0; m < 16; m++)
      if (active[m] && track[m]) writePulse(m, anglePulse(m, liveEst(m)));
  }
  runTest();
  if (loopOn && !anyMoving()) {
    if (holdUntil == 0) holdUntil = now + HOLD_MS;
    else if ((long)(now - holdUntil) >= 0) {
      loopIdx = (loopIdx + 1) % 4;
      moveArms(loopArm, presets[loopIdx][0], presets[loopIdx][1]);
      holdUntil = 0;
      sendTargets();
    }
  }
}

// ---------------- Bluetooth out ----------------
void sendLine(String s) {
  if (capturing) httpBuf += s + "\n";            // Wi-Fi reply
  if (serialActive) Serial.println(s);           // USB cable
  if (!bleConnected || txChar == nullptr) return; // Bluetooth
  s += "\n";
  int mtu = bleServer->getPeerMTU(bleServer->getConnId());
  int chunk = (mtu > 23) ? mtu - 3 : 20;
  for (int i = 0; i < (int)s.length(); i += chunk) {
    int n = min(chunk, (int)s.length() - i);
    txChar->setValue((uint8_t*)s.c_str() + i, n);
    txChar->notify();
    service();                       // keep motor timing accurate while sending
  }
}

String num(float v) { return String((int)lroundf(v)); }

void sendState() {
  String s = String("E ") + (anyMoving() ? "1" : "0") + " " + (loopOn ? "1" : "0");
  for (int a = 0; a < NUM_ARMS; a++) s += " " + num(liveEst(BASE_CH[a])) + " " + num(liveEst(TOP_CH[a]));
  sendLine(s);
}
void sendTargets() {
  String s = "G";
  for (int a = 0; a < NUM_ARMS; a++) s += " " + num(target[BASE_CH[a]]) + " " + num(target[TOP_CH[a]]);
  sendLine(s);
}
void sendPresets() {
  String s = "P";
  for (int i = 0; i < 4; i++) s += " " + String(presets[i][0]) + " " + String(presets[i][1]);
  sendLine(s);
}
void sendCal(int m) {
  sendLine("C " + String(m) + " " + String(cal[m].stopUs) + " " + String(cal[m].offUs) + " " +
           num(cal[m].fwd) + " " + num(cal[m].back));
}

// ---------------- Bluetooth in ----------------
class ServerCB : public BLEServerCallbacks {
  void onConnect(BLEServer* s) override { bleConnected = true; }
  void onDisconnect(BLEServer* s) override { bleConnected = false; s->startAdvertising(); }
};

class RxCB : public BLECharacteristicCallbacks {
  String buf;
  void onWrite(BLECharacteristic* c) override {
    String v = c->getValue().c_str();      // works on ESP32 core 2.x and 3.x
    for (unsigned int i = 0; i < v.length(); i++) {
      char ch = v[i];
      if (ch == '\n' || ch == '\r') {
        if (buf.length()) {
          char line[128];
          buf.toCharArray(line, sizeof(line));
          xQueueSend(cmdQueue, line, 0);
          buf = "";
        }
      } else if (buf.length() < 120) buf += ch;
    }
  }
};

void startHomeWifi() {
  if (wifiSsid.length() == 0) return;
  WiFi.disconnect();
  WiFi.begin(wifiSsid.c_str(), wifiPass.c_str());
  staReported = false;
}
void sendWifi() {
  String home = WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : String("-");
  sendLine("W " + WiFi.softAPIP().toString() + " " + home + " " + (wifiSsid.length() ? wifiSsid : String("-")));
}

int clampArm(int a)   { return constrain(a, -1, NUM_ARMS - 1); }
int clampMotor(int m) { return constrain(m, 0, 15); }

void handleCommand(const char* line) {
  char c[4] = {0};
  int a = 0, b = 0, t = 0, v = 0;
  if (sscanf(line, "%3s", c) != 1) return;
  String cmd = c;

  if (cmd == "S" && sscanf(line, "S %d %d %d", &a, &b, &t) == 3) {
    loopOn = false; testMode = 0; moveArms(clampArm(a), b, t); sendTargets(); sendState();
  } else if (cmd == "X") {
    stopAll(); sendTargets(); sendState();
  } else if (cmd == "Z" && sscanf(line, "Z %d", &a) == 1) {
    a = clampArm(a);
    for (int k = 0; k < NUM_ARMS; k++) {
      if (a >= 0 && k != a) continue;
      int ms[2] = {BASE_CH[k], TOP_CH[k]};
      for (int m : ms) { haltMotor(m); est[m] = 0; target[m] = 0; }
    }
    sendTargets(); sendState();
  } else if (cmd == "P" && sscanf(line, "P %d %d %d", &a, &b, &t) == 3) {
    a = constrain(a, 0, 3);
    presets[a][0] = constrain(b, MIN_ANGLE, MAX_ANGLE);
    presets[a][1] = constrain(t, MIN_ANGLE, MAX_ANGLE);
    savePresets(); sendPresets();
  } else if (cmd == "L" && sscanf(line, "L %d %d", &v, &a) == 2) {
    if (v == 1) {
      loopArm = clampArm(a); loopIdx = 0; holdUntil = 0; loopOn = true;
      moveArms(loopArm, presets[0][0], presets[0][1]);
    } else loopOn = false;
    sendTargets(); sendState();
  } else if (cmd == "MT" && sscanf(line, "MT %d", &v) == 1) {
    stopAll();
    motorType = (v == 360) ? 360 : 180;
    prefs.putInt("mt", motorType);
    for (int m = 0; m < 16; m++) writeStop(m);
    sendLine("M " + String(motorType));
    sendLine(motorType == 180 ? "I Motor type: 180 degree (exact angles)" : "I Motor type: 360 continuous (calibrate first)");
  } else if (cmd == "TA") {
    startTest(1);
  } else if (cmd == "TW") {
    startTest(2);
  } else if (cmd == "Q") {
    sendState(); sendTargets(); sendPresets();
    sendLine("M " + String(motorType));
    if (CONNECT_WIGGLE && !testMode && millis() - lastWiggle > 5000) { lastWiggle = millis(); startTest(2); }
    if (!pcaFound) sendLine("I !Servo board (PCA9685) not found. Check: SDA to GPIO21, SCL to GPIO22, VCC to 3.3V, GND to GND. Then press the ESP32 EN/RST button.");
    else sendLine("I Servo board found. Motors need 5-6 V on the board's V+ screw terminal.");
  } else if (cmd == "E") {
    sendState();
  } else if (cmd == "WI") {
    sendWifi();
  } else if (cmd == "WS") {
    const char* p = line + 2;
    while (*p == ' ') p++;
    String rest = p;
    int tab = rest.indexOf('\t');
    wifiSsid = tab >= 0 ? rest.substring(0, tab) : rest;
    wifiPass = tab >= 0 ? rest.substring(tab + 1) : String("");
    prefs.putString("ssid", wifiSsid);
    prefs.putString("pass", wifiPass);
    startHomeWifi();
    sendLine("I Wi-Fi saved. Connecting to " + wifiSsid + " ...");
  } else if (cmd == "C" && sscanf(line, "C %d", &a) == 1) {
    sendCal(clampMotor(a));
  } else if ((cmd == "CS" || cmd == "CO" || cmd == "CF" || cmd == "CB") &&
             sscanf(line, "%*s %d %d", &a, &v) == 2) {
    int m = clampMotor(a);
    if (cmd == "CS") { cal[m].stopUs = constrain(v, 1000, 2000); if (!active[m]) writeStop(m); }
    if (cmd == "CO") cal[m].offUs = constrain(v, 20, 500);
    if (cmd == "CF") cal[m].fwd  = max(1, v);
    if (cmd == "CB") cal[m].back = max(1, v);
    saveCal(); sendCal(m);
  } else if (cmd == "CA" && sscanf(line, "CA %d", &a) == 1) {
    int m = clampMotor(a);
    for (int k = 0; k < 16; k++) { cal[k].offUs = cal[m].offUs; cal[k].fwd = cal[m].fwd; cal[k].back = cal[m].back; }
    saveCal(); sendCal(m); sendLine("I Speeds copied to all 16 motors");
  } else if (cmd == "T" && sscanf(line, "T %d %d", &a, &v) == 2) {
    loopOn = false; rawRun(clampMotor(a), v < 0 ? -1 : 1, 1000);
  } else if (cmd == "N" && sscanf(line, "N %d %d", &a, &v) == 2) {
    rawRun(clampMotor(a), v < 0 ? -1 : 1, NUDGE_MS);
  }
}

// ---------------- setup / loop ----------------
void setup() {
  Serial.begin(115200);
  prefs.begin("arm", false);
  loadSettings();
  for (int a = 0; a < NUM_ARMS; a++) { inv[BASE_CH[a]] = INVERT_BASE[a]; inv[TOP_CH[a]] = INVERT_TOP[a]; }

  Wire.begin(21, 22);
  Wire.beginTransmission(0x40);
  pcaFound = (Wire.endTransmission() == 0);
  Serial.println(pcaFound ? "# Servo board found" : "# Servo board NOT found - check SDA/SCL/VCC/GND");
  pca.begin();
  pca.setOscillatorFrequency(27000000);
  pca.setPWMFreq(SERVO_FREQ);
  delay(10);
  for (int m = 0; m < 16; m++) { est[m] = target[m] = 0; active[m] = false; writeStop(m); }

  cmdQueue = xQueueCreate(16, 128);

  BLEDevice::init(BLE_NAME);
  BLEDevice::setMTU(185);
  bleServer = BLEDevice::createServer();
  bleServer->setCallbacks(new ServerCB());
  BLEService* svc = bleServer->createService(SERVICE_UUID);
  txChar = svc->createCharacteristic(TX_UUID, BLECharacteristic::PROPERTY_NOTIFY);
  txChar->addDescriptor(new BLE2902());
  BLECharacteristic* rxChar = svc->createCharacteristic(
      RX_UUID, BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
  rxChar->setCallbacks(new RxCB());
  svc->start();
  // Advertising: service UUID in the packet, name in the scan response
  // (both in one packet is too long for BLE, and the ESP32 would not show up).
  BLEAdvertising* adv = BLEDevice::getAdvertising();
  BLEAdvertisementData advData;
  advData.setFlags(0x06);
  advData.setCompleteServices(BLEUUID(SERVICE_UUID));
  BLEAdvertisementData scanData;
  scanData.setName(BLE_NAME);
  adv->setAdvertisementData(advData);
  adv->setScanResponseData(scanData);
  BLEDevice::startAdvertising();
  Serial.println("# Bluetooth ready as " BLE_NAME);
  if (BOOT_TEST) { startTest(1); testNext = millis() + 1000; }   // give the power a moment

  // Wi-Fi: own hotspot always on, plus your home Wi-Fi if set
  WiFi.setHostname(HOSTNAME);
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(AP_SSID, AP_PASS);
  wifiSsid = prefs.getString("ssid", "");
  wifiPass = prefs.getString("pass", "");
  if (wifiSsid.length() == 0 && strcmp(HOME_SSID, "YOUR_WIFI_NAME") != 0) { wifiSsid = HOME_SSID; wifiPass = HOME_PASS; }
  startHomeWifi();
  MDNS.begin(HOSTNAME);
  MDNS.addService("http", "tcp", 80);
  server.on("/", []() { server.send_P(200, "text/html; charset=utf-8", PAGE_HTML); });
  server.on("/cmd", []() {
    httpBuf = "";
    capturing = true;
    handleCommand(server.arg("c").c_str());
    capturing = false;
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "text/plain", httpBuf);
  });
  server.begin();
  Serial.printf("# Wi-Fi hotspot \"%s\" (password %s): open http://%s\n",
                AP_SSID, AP_PASS, WiFi.softAPIP().toString().c_str());
}

void loop() {
  char line[128];
  while (xQueueReceive(cmdQueue, line, 0) == pdTRUE) handleCommand(line);   // Bluetooth

  while (Serial.available()) {                                             // USB cable
    char ch = Serial.read();
    if (ch == '\n' || ch == '\r') {
      if (serialBuf.length()) { serialActive = true; handleCommand(serialBuf.c_str()); serialBuf = ""; }
    } else if (serialBuf.length() < 120) serialBuf += ch;
  }

  server.handleClient();                                                   // Wi-Fi
  service();

  if (!staReported && WiFi.status() == WL_CONNECTED) {
    staReported = true;
    Serial.printf("# Home Wi-Fi connected: open http://%s  or  http://%s.local\n",
                  WiFi.localIP().toString().c_str(), HOSTNAME);
    sendWifi();
  }
  if ((bleConnected || serialActive) && millis() - lastStateMs > 400) {
    lastStateMs = millis();
    capturing = false;
    sendState();
  }
}
