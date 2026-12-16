// TechsPassion Arm MG996R - firmware for the ESP32-S3-CAM riding on the gripper
// https://github.com/TechsPassion/TechsPassion_Arm_MG996R   (MIT license)
//
// Web page at http://techspassion-arm.local (or the address printed on the serial port):
// live camera, a slider per joint with smooth motion, a rest position and limits you can
// set and keep, built-in moves, saved poses you can play back, colour tracking with
// follow and catch, the board's RGB light, and new code over Wi-Fi.
//
// The five MG996R servos run from a PCA9685 on the deck (I2C: SDA GPIO 2, SCL GPIO 1),
// channels 0 base, 1 shoulder, 2 elbow, 3 wrist, 4 gripper.
//
// Board: ESP32S3 Dev Module, PSRAM "OPI PSRAM". Fill in secrets.h first. See README.md.

#include <Wire.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <Update.h>
#include "esp_camera.h"
#include "esp_http_server.h"
#include "secrets.h"  // WIFI_SSID / WIFI_PASSWORD / AP_SSID / AP_PASSWORD / OTA_PASSWORD

#define FW_VERSION "1.3.1"
#define HOSTNAME   "techspassion-arm"

// ---------------------------------------------------------------- pins
#define I2C_SDA 2
#define I2C_SCL 1
#define LED_PIN 48     // the RGB LED on the board (WS2812)
// camera: ESP32-S3-WROOM CAM board (same pinout as the TechsPassion Lite Robot)
#define PWDN_GPIO_NUM  -1
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM  15
#define SIOD_GPIO_NUM  4
#define SIOC_GPIO_NUM  5
#define Y9_GPIO_NUM    16
#define Y8_GPIO_NUM    17
#define Y7_GPIO_NUM    18
#define Y6_GPIO_NUM    12
#define Y5_GPIO_NUM    10
#define Y4_GPIO_NUM    8
#define Y3_GPIO_NUM    9
#define Y2_GPIO_NUM    11
#define VSYNC_GPIO_NUM 6
#define HREF_GPIO_NUM  7
#define PCLK_GPIO_NUM  13

// ---------------------------------------------------------------- servos
#define NJ 5
const char *JOINT_NAMES[NJ] = {"Base", "Shoulder", "Elbow", "Wrist", "Gripper"};
#define GRIPPER 4
#define PULSE_MIN_US 500.0f    // 0 degrees
#define PULSE_MAX_US 2500.0f   // 180 degrees
#define START_GAP_MS 450       // servos wake one after another, so they never all pull at once
#define MAX_POSES 30

// PCA9685
#define PCA_ADDR 0x40
#define PCA_PRESCALE 121       // 25 MHz / (4096 * 122) = 50 Hz
const float TICK_US = 1e6f / (25e6f / (4096.0f * (PCA_PRESCALE + 1)) * 4096.0f);   // about 4.88 us

struct Joint {
  float pos, target, vel, vlim;  // degrees, degrees/s
  float home, minA, maxA;        // saved settings
  bool on;                       // getting pulses (off = limp)
  int lastTicks;
};
Joint J[NJ];

struct Pose { float a[NJ]; uint16_t pauseMs; };
// lights: the board's RGB LED
bool lightOn = false;
uint8_t lightR = 255, lightG = 255, lightB = 255, lightLevel = 80;   // level 0..255

Pose poses[MAX_POSES];
int nPoses = 0;

float speedDps = 90;     // top speed, degrees per second
float accelDps2 = 300;   // how fast it gets up to speed and slows down (lower = softer)
bool gripOpenIsMax = true;
bool testMode = false;    // finding limits: the saved limits are ignored and every move is slow
#define TEST_SPEED 15.0f  // degrees per second while testing
#define SAFE_MIN 45.0f    // limits until you set your own: a small range that cannot hit anything
#define SAFE_MAX 135.0f
// Rest position until you save your own on the page (find it with the arm lying safely on the desk)
const float DEFAULT_HOME[NJ] = {90.0f, 90.0f, 90.0f, 90.0f, 45.0f};

// playback
bool playing = false, playLoop = false;
int playStep = -1;
// what is playing: the saved poses, or one of the built-in moves
Pose *prog = poses;
int progN = 0;
uint8_t progPct[24];      // speed of each step, % of the top speed (built-in moves only)
bool progBuiltin = false;
const char *progName = "";

// Built-in moves. Every move lifts from Rest (the saved position, resting on the desk) to Ready (all at 90),
// moves around Ready, comes back to Ready and settles to Rest. Steps are changes from Ready: base, shoulder,
// elbow, wrist (degrees), gripper (1 = open, 0 = closed), the pause after the step (ms), its speed (% of the top
// speed). Every joint stays inside its limits.
struct Act { const char *name, *label; int n; const int16_t (*s)[7]; };
#define READY_ANGLE 90.0f
const int16_t A_WAVE[][7]  = {{0,-25,-30,0,0,150,70},{0,-25,-30,25,0,0,110},{0,-25,-30,-25,0,0,110},{0,-25,-30,25,0,0,110},
                              {0,-25,-30,-25,0,0,110},{0,-25,-30,25,0,0,110},{0,0,0,0,0,0,70}};
const int16_t A_YES[][7]   = {{0,0,0,-25,0,0,100},{0,0,0,20,0,0,100},{0,0,0,-25,0,0,100},{0,0,0,20,0,0,100},{0,0,0,0,0,0,80}};
const int16_t A_NO[][7]    = {{-25,0,0,0,0,0,100},{25,0,0,0,0,0,100},{-25,0,0,0,0,0,100},{25,0,0,0,0,0,100},{0,0,0,0,0,0,80}};
const int16_t A_BOW[][7]   = {{0,-35,-20,-30,0,700,45},{0,0,0,0,0,0,45}};
const int16_t A_LOOK[][7]  = {{-40,-10,0,0,0,500,60},{-40,-10,0,-25,0,400,60},{40,-10,0,-25,0,500,45},{40,-10,0,0,0,300,60},{0,0,0,0,0,0,60}};
const int16_t A_DANCE[][7] = {{-30,-20,-20,20,1,0,130},{30,-35,-10,-25,0,0,130},{-30,-15,-30,20,1,0,130},{30,-30,-20,-20,0,0,130},
                              {-15,-25,-25,0,1,0,130},{-40,-10,-35,20,0,0,130},{40,-20,-15,-20,1,0,130},{0,0,0,0,0,0,100}};
const int16_t A_SNAP[][7]  = {{0,0,0,0,1,120,160},{0,0,0,0,0,120,160},{0,0,0,0,1,120,160},{0,0,0,0,0,0,160}};
const int16_t A_PICK[][7]  = {{0,0,0,0,1,200,70},{0,-35,-35,-10,1,500,45},{0,-35,-35,-10,0,600,60},{0,0,0,0,0,300,45},
                              {-40,0,0,0,0,300,50},{-40,-35,-35,-10,0,500,45},{-40,-35,-35,-10,1,600,60},{-40,0,0,0,1,300,50},
                              {0,0,0,0,0,0,60}};
const int16_t A_STRETCH[][7] = {{0,-40,-40,-40,1,900,40},{0,40,40,40,0,900,40},{0,0,0,0,0,0,45}};
const int16_t A_READY[][7] = {{0,0,0,0,0,0,50}};
#define ACT(n, l, a) {n, l, (int)(sizeof(a) / sizeof(a[0])), a}
const Act ACTS[] = {ACT("wave", "Wave", A_WAVE), ACT("yes", "Nod yes", A_YES), ACT("no", "Shake no", A_NO),
                    ACT("bow", "Bow", A_BOW), ACT("look", "Look around", A_LOOK), ACT("dance", "Dance", A_DANCE),
                    ACT("snap", "Gripper snap", A_SNAP), ACT("pick", "Pick and place", A_PICK), ACT("stretch", "Stretch", A_STRETCH), ACT("ready", "Ready (lift up)", A_READY)};
Pose actBuf[24];
uint32_t arrivedAt = 0;

// start-up
bool wakeReq[NJ] = {false};   // joints waiting to be powered, one after another (less current at once)
uint32_t wakeAt = 0;
bool calibrated = false;      // a Rest position and limits are saved on the arm

bool pcaOk = false, camOk = false, apMode = false;
volatile bool otaBusy = false;
volatile int otaPct = 0;
volatile uint32_t restartAtMs = 0;
int i2cErrors = 0;            // writes to the PCA9685 that failed in a row

Preferences prefs;
SemaphoreHandle_t lock;
struct CamCfg { int fs, vf, hm, q; } cam = {FRAMESIZE_VGA, 0, 0, 12};
const struct { const char *name; framesize_t fs; } CAM_SIZES[] = {
  {"qvga", FRAMESIZE_QVGA}, {"vga", FRAMESIZE_VGA}, {"svga", FRAMESIZE_SVGA}, {"xga", FRAMESIZE_XGA}};
const char *camSizeName() { for (auto &c : CAM_SIZES) if (c.fs == cam.fs) return c.name; return "vga"; }
char i2cFound[64] = "";   // what answered on the I2C bus, for the page

// ---------------------------------------------------------------- PCA9685
bool pcaW(uint8_t reg, uint8_t v) {
  Wire.beginTransmission(PCA_ADDR); Wire.write(reg); Wire.write(v); return Wire.endTransmission() == 0;
}
int pcaR(uint8_t reg, uint8_t *buf, int n) {
  Wire.beginTransmission(PCA_ADDR); Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return 0;
  int got = Wire.requestFrom((int)PCA_ADDR, n);
  for (int i = 0; i < got; i++) buf[i] = Wire.read();
  return got;
}
bool pcaChannel(int ch, uint16_t on, uint16_t off) {
  Wire.beginTransmission(PCA_ADDR);
  Wire.write(0x06 + 4 * ch);
  Wire.write(on & 0xFF); Wire.write(on >> 8); Wire.write(off & 0xFF); Wire.write(off >> 8);
  return Wire.endTransmission() == 0;
}
uint16_t phase(int ch) { return ch * 700; }   // each servo's pulse starts at a different time: smaller current peaks
bool pcaPulse(int ch, int ticks) { return pcaChannel(ch, phase(ch), (phase(ch) + ticks) & 0x0FFF); }
bool pcaOff(int ch) { return pcaChannel(ch, 0, 0x1000); }

float ticksToAngle(int t) { return (t * TICK_US - PULSE_MIN_US) * 180.0f / (PULSE_MAX_US - PULSE_MIN_US); }
int angleToTicks(float a) { a = constrain(a, 0.0f, 180.0f); return (int)lroundf((PULSE_MIN_US + a * (PULSE_MAX_US - PULSE_MIN_US) / 180.0f) / TICK_US); }

// Returns true when the PCA9685 was already running from before a restart (new code, reset button):
// then the servos are still holding and we pick up where they are instead of jumping.
bool pcaBegin(bool &warm) {
  warm = false;
  Wire.beginTransmission(PCA_ADDR);
  if (Wire.endTransmission() != 0) return false;
  uint8_t mode1 = 0, pre = 0;
  bool readOk = pcaR(0x00, &mode1, 1) == 1 && pcaR(0xFE, &pre, 1) == 1;
  if (!readOk) return false;
  if (pre == PCA_PRESCALE && !(mode1 & 0x10) && (mode1 & 0x20)) { warm = true; return true; }
  bool ok = pcaW(0x00, 0x30);       // sleep (and auto-increment), so the prescaler can be set
  ok = ok && pcaW(0xFE, PCA_PRESCALE);
  ok = ok && pcaW(0x01, 0x04);      // totem-pole outputs
  ok = ok && pcaW(0xFA, 0) && pcaW(0xFB, 0) && pcaW(0xFC, 0) && pcaW(0xFD, 0x10);   // every output off before waking: no stray pulse
  ok = ok && pcaW(0x00, 0x20);      // wake, register auto-increment
  if (!ok) return false;
  delay(1);
  for (int ch = 0; ch < 16; ch++) pcaOff(ch);
  return true;
}

// ---------------------------------------------------------------- settings
void saveJoints() {
  float h[NJ], mn[NJ], mx[NJ];
  for (int i = 0; i < NJ; i++) { h[i] = J[i].home; mn[i] = J[i].minA; mx[i] = J[i].maxA; }
  prefs.putBytes("home", h, sizeof h); prefs.putBytes("min", mn, sizeof mn); prefs.putBytes("max", mx, sizeof mx);
  calibrated = true;
}
void saveMotion() { prefs.putFloat("speed", speedDps); prefs.putFloat("accel", accelDps2); prefs.putBool("gmax", gripOpenIsMax); }
void savePoses() { prefs.putInt("np", nPoses); prefs.putBytes("poses", poses, sizeof(Pose) * nPoses); }
void saveCam() { prefs.putBytes("cam", &cam, sizeof cam); }
void saveLight() { uint8_t b[5] = {lightOn, lightR, lightG, lightB, lightLevel}; prefs.putBytes("light", b, 5); }

void applyLight() {
  if (!lightOn) { rgbLedWrite(LED_PIN, 0, 0, 0); return; }
  rgbLedWrite(LED_PIN, lightR * lightLevel / 255, lightG * lightLevel / 255, lightB * lightLevel / 255);
}

void loadSettings() {
  prefs.begin("arm", false);
  float h[NJ], mn[NJ], mx[NJ];
  bool have = prefs.getBytes("home", h, sizeof h) == sizeof h && prefs.getBytes("min", mn, sizeof mn) == sizeof mn &&
              prefs.getBytes("max", mx, sizeof mx) == sizeof mx;
  for (int i = 0; i < NJ; i++) {
    J[i].home = have ? h[i] : DEFAULT_HOME[i]; J[i].minA = have ? mn[i] : SAFE_MIN; J[i].maxA = have ? mx[i] : SAFE_MAX;
    J[i].pos = J[i].target = J[i].home; J[i].vel = 0; J[i].vlim = speedDps; J[i].on = false; J[i].lastTicks = -1;
  }
  calibrated = have;
  speedDps = prefs.getFloat("speed", 90); accelDps2 = prefs.getFloat("accel", 300); gripOpenIsMax = prefs.getBool("gmax", true);
  nPoses = constrain(prefs.getInt("np", 0), 0, MAX_POSES);
  if (nPoses && prefs.getBytes("poses", poses, sizeof(Pose) * nPoses) != sizeof(Pose) * nPoses) nPoses = 0;
  prefs.getBytes("cam", &cam, sizeof cam);
  bool fsOk = false; for (auto &c : CAM_SIZES) if (c.fs == cam.fs) fsOk = true;
  if (!fsOk) cam.fs = FRAMESIZE_VGA;
  cam.q = constrain(cam.q, 10, 40); cam.vf = cam.vf ? 1 : 0; cam.hm = cam.hm ? 1 : 0;
  uint8_t lb[5];
  if (prefs.getBytes("light", lb, 5) == 5) { lightOn = lb[0]; lightR = lb[1]; lightG = lb[2]; lightB = lb[3]; lightLevel = lb[4]; }
}

// ---------------------------------------------------------------- motion
float clampJ(int i, float a) { return testMode ? constrain(a, 0.0f, 180.0f) : constrain(a, J[i].minA, J[i].maxA); }
float topSpeed() { return testMode ? min(speedDps, TEST_SPEED) : speedDps; }

void moveOne(int i, float a) {        // one joint, at the set speed
  J[i].target = clampJ(i, a); J[i].vlim = topSpeed();
  if (!J[i].on) { J[i].pos = J[i].target; J[i].vel = 0; J[i].on = true; }
}

void moveAll(const float *a, float pct = 100) {        // all joints together: each one's speed is scaled so they all arrive at once
  float far = 0, d[NJ];
  for (int i = 0; i < NJ; i++) { d[i] = fabsf(clampJ(i, a[i]) - J[i].pos); far = max(far, d[i]); }
  for (int i = 0; i < NJ; i++) {
    J[i].target = clampJ(i, a[i]);
    float top = min(360.0f, topSpeed() * pct / 100.0f);
    J[i].vlim = far > 0.5f ? max(2.0f, top * d[i] / far) : top;
    if (!J[i].on) wakeReq[i] = true;      // powered by the wake queue in loop(), one after another
  }
}

void holdAll() { for (int i = 0; i < NJ; i++) { J[i].target = J[i].pos; J[i].vel = 0; wakeReq[i] = false; } playing = false; }
void relaxAll() { playing = false; for (int i = 0; i < NJ; i++) { J[i].on = false; J[i].vel = 0; J[i].target = J[i].pos; wakeReq[i] = false; } }
void stopWhereItIs() { for (int i = 0; i < NJ; i++) { if (J[i].on) J[i].target = J[i].pos; wakeReq[i] = false; } }   // a new program starts from here
void wakeTick() {               // power the next waiting joint (called from loop under the lock)
  if ((int32_t)(millis() - wakeAt) < 0) return;
  for (int i = 0; i < NJ; i++) if (wakeReq[i] && !J[i].on) {
    J[i].pos = J[i].target; J[i].vel = 0; J[i].on = true; wakeReq[i] = false; wakeAt = millis() + START_GAP_MS; return;
  } else wakeReq[i] = false;
}

bool allArrived() {
  for (int i = 0; i < NJ; i++) if (wakeReq[i]) return false;
  if ((int32_t)(millis() - wakeAt) < 0) return false;
  for (int i = 0; i < NJ; i++) if (J[i].on && (fabsf(J[i].target - J[i].pos) > 0.05f || fabsf(J[i].vel) > 0.5f)) return false;
  return true;
}

// Each joint speeds up and slows down gently (trapezoid profile), so the arm never jerks,
// and a slider that jumps is followed smoothly.
void i2cLost() {           // 25 failed writes in a row: the servo board is gone, stop and look for it again
  if (++i2cErrors < 25) return;
  pcaOk = false; playing = false; playStep = -1;
  Serial.println("PCA9685 stopped answering: looking for it again");
}

void motionStep(float dt) {
  for (int i = 0; i < NJ; i++) {
    Joint &j = J[i];
    if (!j.on) { if (j.lastTicks != 0 && pcaOk) { if (pcaOff(i)) { j.lastTicks = 0; i2cErrors = 0; } else i2cLost(); } continue; }
    float d = j.target - j.pos;
    float vcap = min(j.vlim, sqrtf(2.0f * accelDps2 * fabsf(d)));
    float want = d >= 0 ? vcap : -vcap;
    float dv = constrain(want - j.vel, -accelDps2 * dt, accelDps2 * dt);
    j.vel += dv;
    float step = j.vel * dt;
    if ((d >= 0 && step >= d) || (d <= 0 && step <= d) || (fabsf(d) < 0.05f && fabsf(j.vel) < 2)) { j.pos = j.target; j.vel = 0; }
    else {
      // a joint that overshoots (a slider pulled back while it was moving fast) stops at its limit, never past it
      float lo = testMode ? 0.0f : j.minA, hi = testMode ? 180.0f : j.maxA, np = j.pos + step;
      if (np > hi && np > j.pos) { np = max(j.pos, hi); j.vel = 0; }
      else if (np < lo && np < j.pos) { np = min(j.pos, lo); j.vel = 0; }
      j.pos = np;
    }
    int t = angleToTicks(j.pos);
    if (t != j.lastTicks && pcaOk) {
      if (pcaPulse(i, t)) { j.lastTicks = t; i2cErrors = 0; }
      else i2cLost();
    }
  }
}

void playTick() {
  if (!playing || !allArrived()) { arrivedAt = 0; return; }
  if (!arrivedAt) arrivedAt = millis();
  uint16_t pause = playStep >= 0 && playStep < progN ? prog[playStep].pauseMs : 0;
  if (millis() - arrivedAt < pause) return;
  arrivedAt = 0;
  playStep++;
  if (playStep >= progN) {
    if (playLoop && progN) playStep = 0;
    else { playing = false; playStep = -1; return; }
  }
  moveAll(prog[playStep].a, progBuiltin ? progPct[playStep] : 100);
}

// ---------------------------------------------------------------- web helpers
bool qp(httpd_req_t *req, const char *key, char *out, size_t n) {
  char q[160];
  if (httpd_req_get_url_query_str(req, q, sizeof q) != ESP_OK) return false;
  return httpd_query_key_value(q, key, out, n) == ESP_OK;
}
bool qf(httpd_req_t *req, const char *key, float &v) {
  char b[24], *end; if (!qp(req, key, b, sizeof b)) return false;
  float x = strtof(b, &end); if (end == b || !isfinite(x)) return false;   // "nan", "inf" or text: ignored
  v = x; return true;
}
bool qi(httpd_req_t *req, const char *key, int &v) {
  char b[24], *end; if (!qp(req, key, b, sizeof b)) return false;
  long x = strtol(b, &end, 10); if (end == b) return false;   // blank or text: ignored
  v = (int)x; return true;
}

esp_err_t sendJson(httpd_req_t *req, const char *s) {
  httpd_resp_set_type(req, "application/json");
  httpd_resp_set_hdr(req, "Cache-Control", "no-store");
  return httpd_resp_sendstr(req, s);
}
esp_err_t sendErr(httpd_req_t *req, const char *why) {
  char b[96]; snprintf(b, sizeof b, "{\"ok\":0,\"err\":\"%s\"}", why); return sendJson(req, b);
}
esp_err_t sendOk(httpd_req_t *req) { return sendJson(req, "{\"ok\":1}"); }

#define LOCKED(code) do { xSemaphoreTake(lock, portMAX_DELAY); code; xSemaphoreGive(lock); } while (0)

// ---------------------------------------------------------------- the page
#include "page.h"

// ---------------------------------------------------------------- handlers
esp_err_t page_handler(httpd_req_t *req) {
  httpd_resp_set_type(req, "text/html");
  return httpd_resp_send(req, PAGE, strlen(PAGE));
}

static char stateBuf[4096];
esp_err_t state_handler(httpd_req_t *req) {
  xSemaphoreTake(lock, portMAX_DELAY);
  int n = snprintf(stateBuf, sizeof stateBuf,
    "{\"fw\":\"%s\",\"ip\":\"%s\",\"rssi\":%d,\"ap\":%d,\"pca\":%d,\"cam\":%d,\"speed\":%.0f,\"accel\":%.0f,\"gmax\":%d,\"test\":%d,"
    "\"play\":%d,\"act\":\"%s\",\"loop\":%d,\"step\":%d,\"ota\":%d,\"light\":{\"on\":%d,\"c\":\"#%02x%02x%02x\",\"lv\":%d},\"i2c\":\"%s\",\"camcfg\":{\"fs\":\"%s\",\"vf\":%d,\"hm\":%d,\"q\":%d},\"j\":[",
    FW_VERSION, apMode ? WiFi.softAPIP().toString().c_str() : WiFi.localIP().toString().c_str(), WiFi.RSSI(), apMode, pcaOk, camOk,
    speedDps, accelDps2, gripOpenIsMax, testMode, playing, playing ? progName : "", playLoop, playing ? playStep : -1, otaBusy ? otaPct : -1, lightOn, lightR, lightG, lightB, lightLevel, i2cFound, camSizeName(), cam.vf, cam.hm, cam.q);
  for (int i = 0; i < NJ; i++)
    n += snprintf(stateBuf + n, sizeof stateBuf - n, "%s{\"n\":\"%s\",\"p\":%.1f,\"t\":%.1f,\"h\":%.1f,\"mn\":%.1f,\"mx\":%.1f,\"on\":%d}",
                  i ? "," : "", JOINT_NAMES[i], J[i].pos, J[i].target, J[i].home, J[i].minA, J[i].maxA, J[i].on);
  n += snprintf(stateBuf + n, sizeof stateBuf - n, "],\"poses\":[");
  for (int k = 0; k < nPoses; k++) {
    const Pose &p = poses[k];
    n += snprintf(stateBuf + n, sizeof stateBuf - n, "%s[%.1f,%.1f,%.1f,%.1f,%.1f,%u]", k ? "," : "", p.a[0], p.a[1], p.a[2], p.a[3], p.a[4], p.pauseMs);
  }
  n += snprintf(stateBuf + n, sizeof stateBuf - n, "],\"acts\":[");
  for (size_t k = 0; k < sizeof ACTS / sizeof ACTS[0]; k++)
    n += snprintf(stateBuf + n, sizeof stateBuf - n, "%s[\"%s\",\"%s\"]", k ? "," : "", ACTS[k].name, ACTS[k].label);
  snprintf(stateBuf + n, sizeof stateBuf - n, "]}");
  xSemaphoreGive(lock);
  return sendJson(req, stateBuf);
}

esp_err_t status_handler(httpd_req_t *req) {   // for upload.ps1
  char b[64]; snprintf(b, sizeof b, "{\"fw\":\"%s\"}", FW_VERSION); return sendJson(req, b);
}

esp_err_t set_handler(httpd_req_t *req) {
  int j; float a;
  if (!qi(req, "j", j) || j < 0 || j >= NJ || !qf(req, "a", a)) return sendErr(req, "bad joint or angle");
  LOCKED(playing = false; moveOne(j, a));
  return sendOk(req);
}

esp_err_t home_handler(httpd_req_t *req) {
  float a[NJ]; for (int i = 0; i < NJ; i++) a[i] = J[i].home;
  LOCKED(playing = false; moveAll(a, 40));    // Rest: gently down onto the desk
  return sendOk(req);
}
esp_err_t center_handler(httpd_req_t *req) {    // for fitting the horns: every servo at 90
  float a[NJ]; for (int i = 0; i < NJ; i++) a[i] = 90;
  LOCKED(playing = false; moveAll(a));
  return sendOk(req);
}
esp_err_t hold_handler(httpd_req_t *req) { LOCKED(holdAll()); return sendOk(req); }
esp_err_t relax_handler(httpd_req_t *req) { LOCKED(relaxAll()); return sendOk(req); }

esp_err_t act_handler(httpd_req_t *req) {
  char name[16] = ""; int loopOn = 0;
  qp(req, "name", name, sizeof name); qi(req, "loop", loopOn);
  const Act *a = NULL;
  for (auto &x : ACTS) if (!strcmp(name, x.name)) a = &x;
  if (!a) return sendErr(req, "no such move");
  if (testMode) return sendErr(req, "Turn off Test limits first");
  bool toReady = !strcmp(a->name, "ready");     // "ready" lifts up and stays there
  xSemaphoreTake(lock, portMAX_DELAY);
  {
    int k = 0;
    auto step = [&](const float *ang, uint16_t pause, uint8_t pct) {
      if (k >= 24) return;
      for (int i = 0; i < NJ; i++) actBuf[k].a[i] = clampJ(i, ang[i]);
      actBuf[k].pauseMs = pause; progPct[k] = pct; k++;
    };
    float gOpen = gripOpenIsMax ? J[GRIPPER].maxA : J[GRIPPER].minA, gShut = gripOpenIsMax ? J[GRIPPER].minA : J[GRIPPER].maxA;
    float ready[NJ] = {READY_ANGLE, READY_ANGLE, READY_ANGLE, READY_ANGLE, gShut}, rest[NJ];
    for (int i = 0; i < NJ; i++) rest[i] = J[i].home;
    step(ready, 250, 50);                                   // lift off the desk
    if (!toReady) {
      for (int t = 0; t < a->n; t++) {
        float ang[NJ];
        for (int i = 0; i < GRIPPER; i++) ang[i] = READY_ANGLE + a->s[t][i];
        ang[GRIPPER] = a->s[t][GRIPPER] ? gOpen : gShut;
        step(ang, a->s[t][5], a->s[t][6]);
      }
      if (!loopOn) {                                        // back up, then down to rest (Repeat stays up)
        step(ready, 250, 50);
        step(rest, 0, 40);
      }
    }
    prog = actBuf; progN = k; progBuiltin = true; progName = a->name;
    stopWhereItIs(); playing = true; playLoop = loopOn && !toReady; playStep = -1; arrivedAt = 0;
  }
  xSemaphoreGive(lock);
  return sendOk(req);
}

// Small moves from where each joint is now (camera tracking uses this): b, s, e, w, g in degrees.
esp_err_t jog_handler(httpd_req_t *req) {
  const char *keys[NJ] = {"b", "s", "e", "w", "g"};
  float d[NJ] = {0}; bool any = false;
  for (int i = 0; i < NJ; i++) if (qf(req, keys[i], d[i])) any = true;
  if (!any) return sendErr(req, "nothing to move");
  if (testMode) return sendErr(req, "Turn off Test limits first");
  // from where the joint IS (not where it is heading), so quick repeated jogs never pile up
  LOCKED(playing = false; for (int i = 0; i < NJ; i++) if (d[i] != 0 && J[i].on) moveOne(i, J[i].pos + constrain(d[i], -10.0f, 10.0f)));
  return sendOk(req);
}

// Test mode: to find a joint's real limits, move it slowly past the saved ones, then "Min here" / "Max here".
// Turning it off brings every joint back inside its limits.
esp_err_t test_handler(httpd_req_t *req) {
  int on = 0; qi(req, "on", on);
  LOCKED(
    playing = false; testMode = on;
    for (int i = 0; i < NJ; i++) {
      bool outside = J[i].pos < J[i].minA || J[i].pos > J[i].maxA;
      J[i].target = clampJ(i, J[i].target);
      J[i].vlim = (!on && outside) ? min(speedDps, TEST_SPEED) : topSpeed();   // back inside the limits slowly
    });
  return sendOk(req);
}

esp_err_t grip_handler(httpd_req_t *req) {
  int open = 1; qi(req, "open", open);
  bool toMax = open ? gripOpenIsMax : !gripOpenIsMax;
  LOCKED(playing = false; moveOne(GRIPPER, toMax ? J[GRIPPER].maxA : J[GRIPPER].minA));
  return sendOk(req);
}

esp_err_t motion_handler(httpd_req_t *req) {
  float v; int g;
  LOCKED(
    if (qf(req, "speed", v)) speedDps = constrain(v, 5, 360);
    if (qf(req, "accel", v)) accelDps2 = constrain(v, 30, 3000);
    if (qi(req, "gmax", g)) gripOpenIsMax = g;
    saveMotion());
  return sendOk(req);
}

esp_err_t cfg_handler(httpd_req_t *req) {
  int j, here = 0, minHere = 0, maxHere = 0;
  if (!qi(req, "j", j) || j < 0 || j >= NJ) return sendErr(req, "bad joint");
  float h = J[j].home, mn = J[j].minA, mx = J[j].maxA;
  bool homeGiven = qf(req, "home", h); qf(req, "min", mn); qf(req, "max", mx); qi(req, "here", here);
  qi(req, "minhere", minHere); qi(req, "maxhere", maxHere);
  if (here || minHere || maxHere) {          // where the joint really is now, and stop it there
    float p;
    LOCKED(p = J[j].pos; if (J[j].on) { J[j].target = p; J[j].vel = 0; });
    if (here) h = p;
    if (minHere) mn = p;
    if (maxHere) mx = p;
  }
  mn = constrain(mn, 0, 180); mx = constrain(mx, 0, 180);
  if (mn > mx - 2) return sendErr(req, "Min must be below Max");
  if ((here || homeGiven) && (h < mn || h > mx)) return sendErr(req, "Rest must be between Min and Max");
  h = constrain(h, mn, mx);       // Min here / Max here: Rest moves inside the new range if it has to
  LOCKED(J[j].home = h; J[j].minA = mn; J[j].maxA = mx; J[j].target = clampJ(j, J[j].target); J[j].vlim = topSpeed(); saveJoints());
  return sendOk(req);
}

esp_err_t seq_handler(httpd_req_t *req) {
  char op[12] = ""; int i = -1, loopOn = 0, pause = 500;
  qp(req, "op", op, sizeof op); qi(req, "i", i); qi(req, "loop", loopOn); qi(req, "pause", pause);
  const char *err = NULL;
  xSemaphoreTake(lock, portMAX_DELAY);
  if (!strcmp(op, "add")) {
    if (nPoses >= MAX_POSES) err = "Pose list is full (30)";
    else { for (int k = 0; k < NJ; k++) poses[nPoses].a[k] = J[k].target; poses[nPoses].pauseMs = constrain(pause, 0, 60000); nPoses++; savePoses(); }
  } else if (!strcmp(op, "del")) {
    if (i < 0 || i >= nPoses) err = "no such pose";
    else { playing = false; for (int k = i; k < nPoses - 1; k++) poses[k] = poses[k + 1]; nPoses--; savePoses(); }
  } else if (!strcmp(op, "go")) {
    if (i < 0 || i >= nPoses) err = "no such pose"; else { playing = false; moveAll(poses[i].a); }
  } else if (!strcmp(op, "play")) {
    if (testMode) err = "Turn off Test limits first";
    else if (!nPoses) err = "Add some poses first"; else { stopWhereItIs(); prog = poses; progN = nPoses; progBuiltin = false; progName = "poses"; playing = true; playLoop = loopOn; playStep = -1; arrivedAt = 0; }
  } else if (!strcmp(op, "stop")) { holdAll(); }
  else if (!strcmp(op, "clear")) { playing = false; nPoses = 0; savePoses(); }
  else err = "unknown";
  xSemaphoreGive(lock);
  return err ? sendErr(req, err) : sendOk(req);
}

esp_err_t light_handler(httpd_req_t *req) {
  int on = -1, lv = -1; char c[12] = "";
  qi(req, "on", on); qi(req, "lv", lv); qp(req, "c", c, sizeof c);
  xSemaphoreTake(lock, portMAX_DELAY);
  if (on >= 0) lightOn = on;
  if (lv >= 0) lightLevel = constrain(lv, 1, 255);
  if (c[0]) {                                // colour as rrggbb
    long x = strtol(c[0] == '#' ? c + 1 : c, NULL, 16);
    lightR = (x >> 16) & 0xFF; lightG = (x >> 8) & 0xFF; lightB = x & 0xFF;
  }
  applyLight();
  xSemaphoreGive(lock);
  saveLight();
  return sendOk(req);
}

volatile int streamers = 0;        // browsers watching the video right now
volatile bool camDirty = false;    // new camera settings wait for the stream to apply them between frames
int camFsNow = -1;
void applyCam() {
  sensor_t *s = esp_camera_sensor_get();
  if (!s) return;
  if (!psramFound() && cam.fs != FRAMESIZE_QVGA) cam.fs = FRAMESIZE_QVGA;   // without PSRAM only the small picture fits
  if (cam.fs != camFsNow) { s->set_framesize(s, (framesize_t)cam.fs); camFsNow = cam.fs; }
  s->set_vflip(s, cam.vf);
  s->set_hmirror(s, cam.hm);
  s->set_quality(s, cam.q);
}
esp_err_t cam_handler(httpd_req_t *req) {
  int v;
  char fs[8];
  if (qp(req, "fs", fs, sizeof fs)) for (auto &c : CAM_SIZES) if (!strcmp(fs, c.name)) cam.fs = c.fs;
  if (!psramFound()) cam.fs = FRAMESIZE_QVGA;
  if (qi(req, "vf", v)) cam.vf = v ? 1 : 0;
  if (qi(req, "hm", v)) cam.hm = v ? 1 : 0;
  if (qi(req, "q", v)) cam.q = constrain(v, 10, 40);
  if (camOk) { if (streamers > 0) camDirty = true; else applyCam(); }
  saveCam();
  return sendOk(req);
}

// New code over Wi-Fi: POST the .bin to /update with the header X-OTA-Password (upload.ps1 does it).
// The PCA9685 keeps sending the last pulses while the ESP32 restarts, so the arm holds still.
esp_err_t update_handler(httpd_req_t *req) {
  if (!strcmp(OTA_PASSWORD, "") || !strcmp(OTA_PASSWORD, "CHANGE_ME")) {
    httpd_resp_set_status(req, "403 Forbidden"); httpd_resp_sendstr(req, "set OTA_PASSWORD in secrets.h first"); return ESP_FAIL;
  }
  char pass[72] = "";
  bool hdrOk = httpd_req_get_hdr_value_str(req, "X-OTA-Password", pass, sizeof pass) == ESP_OK;
  if (!hdrOk || strcmp(pass, OTA_PASSWORD) != 0) {
    delay(1500);                      // slows down anyone guessing
    httpd_resp_set_status(req, "401 Unauthorized"); httpd_resp_sendstr(req, "wrong password"); return ESP_FAIL;
  }
  size_t total = req->content_len;
  if (total == 0 || otaBusy) { httpd_resp_set_status(req, "400 Bad Request"); httpd_resp_sendstr(req, otaBusy ? "an update is already running" : "empty upload"); return ESP_FAIL; }
  LOCKED(holdAll());
  otaPct = 0; otaBusy = true;
  const char *why = NULL;
  char *buf = (char *)malloc(4096);
  if (!buf) why = "out of memory";
  else if (!Update.begin(total)) why = Update.errorString();
  size_t got = 0; int timeouts = 0;
  while (!why && got < total) {
    int n = httpd_req_recv(req, buf, min((size_t)4096, total - got));
    if (n == HTTPD_SOCK_ERR_TIMEOUT && ++timeouts <= 5) continue;
    if (n <= 0) { why = "connection lost"; break; }
    timeouts = 0;
    if (Update.write((uint8_t *)buf, n) != (size_t)n) { why = Update.errorString(); break; }
    got += n; otaPct = (int)(got * 100 / total);
  }
  free(buf);
  if (!why && !Update.end(true)) why = Update.errorString();
  if (why) {
    Update.abort(); otaBusy = false;
    httpd_resp_set_status(req, "500 Internal Server Error"); httpd_resp_sendstr(req, why); return ESP_FAIL;
  }
  httpd_resp_set_type(req, "text/plain");
  httpd_resp_sendstr(req, "OK, restarting");
  restartAtMs = millis() + 800;
  return ESP_OK;
}

// camera stream and photo, on port 81 so the controls never wait behind the video
#define PART_BOUNDARY "123456789000000000000987654321"
static const char *STREAM_TYPE = "multipart/x-mixed-replace;boundary=" PART_BOUNDARY;
static const char *STREAM_BOUNDARY = "\r\n--" PART_BOUNDARY "\r\n";
static const char *STREAM_PART = "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n";

// The page (port 80) reads the stream (port 81) for colour tracking: allow only a page from this same address.
static char allowOrigin[80];
void allowOwnPage(httpd_req_t *req) {
  char host[64] = "", origin[80] = "";
  if (httpd_req_get_hdr_value_str(req, "Host", host, sizeof host) != ESP_OK) return;
  if (httpd_req_get_hdr_value_str(req, "Origin", origin, sizeof origin) != ESP_OK) return;
  char *colon = strchr(host, ':'); if (colon) *colon = 0;
  char want[80]; snprintf(want, sizeof want, "http://%s", host);
  if (!strcmp(origin, want)) { strcpy(allowOrigin, origin); httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", allowOrigin); }
}

esp_err_t stream_handler(httpd_req_t *req) {
  if (!camOk || otaBusy) { httpd_resp_send_404(req); return ESP_FAIL; }
  esp_err_t res = httpd_resp_set_type(req, STREAM_TYPE);
  httpd_resp_set_hdr(req, "Cache-Control", "no-store");
  allowOwnPage(req);
  streamers++;
  char part[64];
  while (res == ESP_OK && !otaBusy) {
    if (camDirty) { camDirty = false; applyCam(); }
    camera_fb_t *fb = esp_camera_fb_get();
    if (!fb) { delay(10); continue; }
    size_t hlen = snprintf(part, sizeof part, STREAM_PART, (unsigned)fb->len);
    res = httpd_resp_send_chunk(req, STREAM_BOUNDARY, strlen(STREAM_BOUNDARY));
    if (res == ESP_OK) res = httpd_resp_send_chunk(req, part, hlen);
    if (res == ESP_OK) res = httpd_resp_send_chunk(req, (const char *)fb->buf, fb->len);
    esp_camera_fb_return(fb);
  }
  streamers--;
  return res;
}

esp_err_t capture_handler(httpd_req_t *req) {
  if (!camOk) { httpd_resp_send_404(req); return ESP_FAIL; }
  if (!psramFound() && streamers > 0) { httpd_resp_set_status(req, "503 Service Unavailable"); httpd_resp_sendstr(req, "the video is using the only picture buffer"); return ESP_FAIL; }
  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb) { httpd_resp_send_500(req); return ESP_FAIL; }
  httpd_resp_set_type(req, "image/jpeg");
  httpd_resp_set_hdr(req, "Content-Disposition", "inline; filename=arm.jpg");
  httpd_resp_set_hdr(req, "Cache-Control", "no-store");
  esp_err_t r = httpd_resp_send(req, (const char *)fb->buf, fb->len);
  esp_camera_fb_return(fb);
  return r;
}

// Commands only count when they carry the header "X-Arm: 1". The page sends it; another web site open in the
// same browser cannot (a plain link or picture has no custom headers), so it cannot move the arm.
typedef esp_err_t (*Handler)(httpd_req_t *);
esp_err_t guarded(httpd_req_t *req) {
  char v[4] = "";
  if (httpd_req_get_hdr_value_str(req, "X-Arm", v, sizeof v) != ESP_OK || strcmp(v, "1")) {
    httpd_resp_set_status(req, "403 Forbidden"); return sendErr(req, "add the header X-Arm: 1");
  }
  return ((Handler)req->user_ctx)(req);
}

void startServers() {
  httpd_config_t c = HTTPD_DEFAULT_CONFIG();
  c.max_uri_handlers = 24;
  c.stack_size = 8192;
  c.lru_purge_enable = true;   // a browser that went away never blocks the next one
  httpd_handle_t web = NULL;
  struct { const char *uri; httpd_method_t m; Handler h; bool cmd; } routes[] = {
    {"/", HTTP_GET, page_handler, false}, {"/state", HTTP_GET, state_handler, false}, {"/status", HTTP_GET, status_handler, false},
    {"/capture", HTTP_GET, capture_handler, false}, {"/update", HTTP_POST, update_handler, false},
    {"/set", HTTP_GET, set_handler, true}, {"/home", HTTP_GET, home_handler, true}, {"/center", HTTP_GET, center_handler, true},
    {"/hold", HTTP_GET, hold_handler, true}, {"/relax", HTTP_GET, relax_handler, true}, {"/grip", HTTP_GET, grip_handler, true},
    {"/motion", HTTP_GET, motion_handler, true}, {"/cfg", HTTP_GET, cfg_handler, true}, {"/seq", HTTP_GET, seq_handler, true},
    {"/cam", HTTP_GET, cam_handler, true}, {"/light", HTTP_GET, light_handler, true}, {"/test", HTTP_GET, test_handler, true},
    {"/act", HTTP_GET, act_handler, true}, {"/jog", HTTP_GET, jog_handler, true}};
  if (httpd_start(&web, &c) == ESP_OK)
    for (auto &r : routes) {
      httpd_uri_t u = {}; u.uri = r.uri; u.method = r.m;
      u.handler = r.cmd ? guarded : r.h; u.user_ctx = (void *)r.h;
      httpd_register_uri_handler(web, &u);
    }

  httpd_config_t s = HTTPD_DEFAULT_CONFIG();
  s.server_port = 81; s.ctrl_port = 32769; s.max_open_sockets = 3; s.lru_purge_enable = true;
  s.send_wait_timeout = 3;     // a phone that walked away is dropped quickly, so the next viewer gets the video
  httpd_handle_t streamer = NULL;
  if (httpd_start(&streamer, &s) == ESP_OK) {
    httpd_uri_t a = {}; a.uri = "/stream"; a.method = HTTP_GET; a.handler = stream_handler; httpd_register_uri_handler(streamer, &a);
  }
}

// ---------------------------------------------------------------- setup
void startCamera() {
  camera_config_t config = {};
  config.ledc_channel = LEDC_CHANNEL_0; config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM; config.pin_d1 = Y3_GPIO_NUM; config.pin_d2 = Y4_GPIO_NUM; config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM; config.pin_d5 = Y7_GPIO_NUM; config.pin_d6 = Y8_GPIO_NUM; config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM; config.pin_pclk = PCLK_GPIO_NUM; config.pin_vsync = VSYNC_GPIO_NUM; config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM; config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM; config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_XGA;    // largest size offered, so the page can switch to any of them
  config.jpeg_quality = cam.q;
  if (psramFound()) { config.fb_location = CAMERA_FB_IN_PSRAM; config.fb_count = 2; config.grab_mode = CAMERA_GRAB_LATEST; }
  else { config.fb_location = CAMERA_FB_IN_DRAM; config.fb_count = 1; config.frame_size = FRAMESIZE_QVGA; config.grab_mode = CAMERA_GRAB_WHEN_EMPTY; cam.fs = FRAMESIZE_QVGA; }
  esp_err_t e = esp_camera_init(&config);
  camOk = e == ESP_OK;
  if (camOk) applyCam(); else Serial.printf("Camera failed to start: 0x%x\n", e);
}

void startWifi() {
  WiFi.setHostname(HOSTNAME);
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);   // steadier video and quicker answers
  if (strlen(WIFI_SSID)) {
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    Serial.printf("Joining Wi-Fi %s", WIFI_SSID);
    for (int i = 0; i < 40 && WiFi.status() != WL_CONNECTED; i++) { delay(500); Serial.print('.'); }
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("\nOpen http://%s  or  http://%s.local\n", WiFi.localIP().toString().c_str(), HOSTNAME);
  } else {
    apMode = true;
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASSWORD);
    Serial.printf("\nNo Wi-Fi. Hotspot %s started, open http://%s\n", AP_SSID, WiFi.softAPIP().toString().c_str());
  }
  MDNS.begin(HOSTNAME);
  MDNS.addService("http", "tcp", 80);
}

void scanI2c() {
  char found[sizeof i2cFound] = ""; int n = 0;
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0 && n < (int)sizeof found - 6) n += snprintf(found + n, sizeof found - n, "%s0x%02X", n ? " " : "", a);
  }
  xSemaphoreTake(lock, portMAX_DELAY); strcpy(i2cFound, found); xSemaphoreGive(lock);
}

// After a restart with the servo board still powered (new code, reset button, loose wire): carry on from
// where each servo is. A joint that was relaxed stays relaxed.
void readWarm() {
  for (int i = 0; i < NJ; i++) {
    J[i].on = false; J[i].lastTicks = 0; J[i].vel = 0; wakeReq[i] = false;
    uint8_t b[4];
    if (pcaR(0x06 + 4 * i, b, 4) != 4) continue;
    uint16_t on = b[0] | (b[1] << 8), off = b[2] | (b[3] << 8);
    if (off & 0x1000) continue;
    float a = ticksToAngle((off - on) & 0x0FFF);
    if (a < -5 || a > 185) continue;
    J[i].pos = J[i].target = constrain(a, 0, 180); J[i].on = true; J[i].lastTicks = angleToTicks(J[i].pos);
  }
}

// Fresh start: the joints wake one after another at Rest. A new arm with nothing saved yet stays relaxed
// until you press Rest, Ready or All to 90 on the page (nobody knows yet where it can safely go).
void queueWake(bool warm) {
  for (int i = 0; i < NJ; i++) if (!J[i].on) { J[i].pos = J[i].target = J[i].home; wakeReq[i] = !warm && calibrated; }
  wakeAt = millis() + 300;
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.printf("\nTechsPassion Arm %s\n", FW_VERSION);
  lock = xSemaphoreCreateMutex();
  loadSettings();
  applyLight();

  Wire.begin(I2C_SDA, I2C_SCL, 400000);
  Wire.setTimeOut(20);
  bool warm = false;
  pcaOk = pcaBegin(warm);
  scanI2c();
  Serial.printf("I2C: %s\n", i2cFound[0] ? i2cFound : "nothing answered");
  if (!pcaOk) Serial.println("PCA9685 not found: check SDA GPIO 2, SCL GPIO 1, VCC 3V3 and GND");
  else if (warm) { readWarm(); Serial.println("Servo board was already running: holding the arm where it is"); }

  if (pcaOk) queueWake(warm);

  startCamera();
  startWifi();
  startServers();
}

void loop() {
  static uint32_t last = micros();
  uint32_t now = micros();
  float dt = (now - last) / 1e6f;
  if (dt >= 0.01f) {                     // 100 updates a second
    last = now;
    xSemaphoreTake(lock, portMAX_DELAY);
    if (pcaOk) wakeTick();
    if (!otaBusy && pcaOk) playTick();
    motionStep(min(dt, 0.05f));
    xSemaphoreGive(lock);
  }
  static uint32_t nextLook = 0;
  if (!pcaOk && (int32_t)(millis() - nextLook) >= 0) {    // not found yet: keep looking, so a loose wire can be fixed without a restart
    nextLook = millis() + 2000;
    bool warm;
    // only the PCA9685's own address, outside the lock: with the board unpowered the bus has no pull-ups
    // and every try waits for the I2C timeout, which must never hold up the web page
    if (pcaBegin(warm)) {
      scanI2c();
      xSemaphoreTake(lock, portMAX_DELAY);
      pcaOk = true; i2cErrors = 0; playing = false; playStep = -1;
      if (warm) readWarm();             // it kept its pulses: hold where it is, no drop
      else for (int i = 0; i < NJ; i++) { J[i].on = false; J[i].lastTicks = -1; }
      queueWake(warm);
      Serial.println(warm ? "PCA9685 back: holding the arm" : "PCA9685 found: waking the servos");
      xSemaphoreGive(lock);
    }
  }
  if (restartAtMs && (int32_t)(millis() - restartAtMs) >= 0) ESP.restart();
  delay(1);
}
