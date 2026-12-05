// Nudge B1 firmware for the final B1 core board (ESP32-C3).
// Draws the animated face on the 2.0 inch ST7789V screen, drives the head LED,
// touch sensor and vibration motor, and takes commands over USB serial.
// Untested on a real B1 board: it compiles, but it has not been run on hardware.
// Board: ESP32C3 Dev Module, USB CDC On Boot must be Enabled (GPIO20 drives the motor).
// Libraries: Adafruit GFX, Adafruit ST7735/ST7789, Adafruit NeoPixel.
// MIT licence, see LICENSE.

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <Adafruit_NeoPixel.h>
#include <SPI.h>

#if !ARDUINO_USB_CDC_ON_BOOT
#error "Set Tools > USB CDC On Boot to Enabled. GPIO20 (UART0 RX) drives the motor on the B1 board, so Serial has to be the USB port."
#endif

const int PIN_SCK = 6, PIN_MOSI = 5, PIN_CS = 10, PIN_DC = 1, PIN_RST = 0;
const int PIN_TOUCH = 3;
const int PIN_LED = 7;
const int PIN_MOTOR = 20;

#define DISPLAY_SPI_MODE SPI_MODE0
const int SCREEN_ROTATION = 1;
const int SCREEN_W = 320, SCREEN_H = 240;

const float K = 1.875f;
const int W = 300, H = 240;
const int X0 = (SCREEN_W - W) / 2;

Adafruit_ST7789 tft(PIN_CS, PIN_DC, PIN_RST);
GFXcanvas16 frame(W, H);
Adafruit_NeoPixel led(1, PIN_LED, NEO_GRB + NEO_KHZ800);

enum Mood { HAPPY, CALM, WORRIED, GRUMPY, SLEEPY, LOVE, THINKING, SURPRISED, MOOD_COUNT };
const char *MOOD_NAMES[] = {"HAPPY", "CALM", "WORRIED", "GRUMPY", "SLEEPY", "LOVE", "THINKING", "SURPRISED"};

struct Look {
  float eyeH;
  float lidTilt;
  float smile;
  float lookX;
  float lookY;
  uint32_t glow;
};

const Look LOOKS[MOOD_COUNT] = {
  {1.00f, 0.0f, 1.0f, 0.0f, 0.0f, 0x30FF60},
  {0.85f, 0.0f, 0.4f, 0.0f, 0.0f, 0x30C0FF},
  {0.90f, 0.8f, -0.4f, 0.0f, 0.3f, 0xFFA000},
  {0.55f, -0.9f, -0.8f, 0.0f, 0.0f, 0xFF2000},
  {0.12f, 0.0f, 0.1f, 0.0f, 0.6f, 0x2020A0},
  {1.00f, 0.0f, 1.0f, 0.0f, 0.0f, 0xFF3090},
  {0.80f, 0.3f, 0.0f, 0.7f, -0.7f, 0x9060FF},
  {1.20f, 0.5f, -0.1f, 0.0f, 0.0f, 0xFFFFFF},
};

Mood mood = HAPPY;
Look cur = LOOKS[HAPPY];
bool ledAuto = true, demo = false;
uint32_t ledColour = LOOKS[HAPPY].glow;
uint8_t brightness = 80;
unsigned long nextBlink = 0, blinkStart = 0, lastDemo = 0, lastTouchAt = 0;

uint16_t rgb(uint32_t c) { return tft.color565(c >> 16, (c >> 8) & 0xFF, c & 0xFF); }
float ease(float a, float b, float k) { return a + (b - a) * k; }

const uint16_t BUZZ_TAP[] = {35, 0};
const uint16_t BUZZ_DOUBLE[] = {35, 60, 35, 0};
const uint16_t BUZZ_HOLD[] = {140, 0};

const uint16_t *buzzPattern = nullptr;
int buzzStep = 0;
unsigned long buzzUntil = 0;

void motorOff() { digitalWrite(PIN_MOTOR, LOW); }

void buzz(const uint16_t *pattern) {
  buzzPattern = pattern;
  buzzStep = 0;
  buzzUntil = millis() + pattern[0];
  digitalWrite(PIN_MOTOR, HIGH);
}

void updateBuzz(unsigned long now) {
  if (!buzzPattern || (long)(now - buzzUntil) < 0) return;
  buzzStep++;
  if (buzzPattern[buzzStep] == 0) {
    motorOff();
    buzzPattern = nullptr;
    return;
  }
  digitalWrite(PIN_MOTOR, buzzStep % 2 == 0 ? HIGH : LOW);
  buzzUntil = now + buzzPattern[buzzStep];
}

void setMood(Mood m) {
  mood = m;
  if (ledAuto) ledColour = LOOKS[m].glow;
  Serial.printf("MOOD %s\n", MOOD_NAMES[m]);
}

const uint16_t BG = 0x0841;

int S(float v) { return (int)lroundf(v * K); }

void circ(float x, float y, float r, uint16_t col) {
  frame.fillCircle(S(x), S(y), max(1, S(r)), col);
}
void tri(float x0, float y0, float x1, float y1, float x2, float y2, uint16_t col) {
  frame.fillTriangle(S(x0), S(y0), S(x1), S(y1), S(x2), S(y2), col);
}
void rrect(float x, float y, float w, float h, float r, uint16_t col) {
  frame.fillRoundRect(S(x), S(y), S(w), S(h), S(r), col);
}

void drawHeart(int cx, int cy, int s, uint16_t col) {
  circ(cx - s / 2, cy - s / 4, s / 2, col);
  circ(cx + s / 2, cy - s / 4, s / 2, col);
  tri(cx - s, cy - s / 8, cx + s, cy - s / 8, cx, cy + s, col);
}

void drawEye(int cx, int cy, float openness, float tilt, bool left, uint16_t col) {
  const int ew = 34, eh = 40;
  int h = max(3, (int)(eh * openness));
  rrect(cx - ew / 2, cy - h / 2, ew, h, min(12, h / 2), col);
  if (h > 14) {
    int px = cx + (int)(cur.lookX * 7) + 6, py = cy - h / 4 + (int)(cur.lookY * 6);
    circ(px, py, 5, ST77XX_WHITE);
  }
  int drop = (int)(tilt * 14);
  int inner = left ? cx + ew / 2 + 2 : cx - ew / 2 - 2, outer = left ? cx - ew / 2 - 2 : cx + ew / 2 + 2;
  int top = cy - h / 2 - 2;
  if (drop > 0) tri(outer, top - 1, outer, top + drop, inner, top - 1, BG);
  else if (drop < 0) tri(inner, top - 1, inner, top - drop, outer, top - 1, BG);
}

void drawMouth(int cx, int cy, float smile, uint16_t col) {
  for (int i = -18; i <= 18; i += 2) {
    float t = i / 18.0f;
    int y = cy + (int)(smile * 8 * (1 - t * t)) - (int)(smile * 4);
    circ(cx + i, y, 2, col);
  }
}

void render(unsigned long now) {
  if (!frame.getBuffer()) return;
  frame.fillScreen(BG);
  uint16_t col = rgb(0x40F0FF);

  float blink = 1.0f;
  if (now > nextBlink && mood != SLEEPY) { blinkStart = now; nextBlink = now + 2500 + random(3500); }
  if (now - blinkStart < 160) blink = fabsf((now - blinkStart) / 80.0f - 1.0f);

  float bob = sinf(now / 700.0f) * 2.0f;
  int ey = 52 + (int)bob, lx = 50, rx = 110;
  if (mood == LOVE) {
    float beat = 1.0f + 0.12f * sinf(now / 120.0f);
    drawHeart(lx, ey, (int)(16 * beat), rgb(0xFF3070));
    drawHeart(rx, ey, (int)(16 * beat), rgb(0xFF3070));
  } else {
    float open = cur.eyeH * blink;
    drawEye(lx, ey, open, cur.lidTilt, true, col);
    drawEye(rx, ey, open, cur.lidTilt, false, col);
  }

  if (mood == SURPRISED) circ(80, 98 + (int)bob, 7, col);
  else drawMouth(80, 98 + (int)bob, cur.smile, col);

  if (mood == SLEEPY) {
    int z = (now / 600) % 3;
    frame.setTextColor(rgb(0x8080FF));
    for (int i = 0; i <= z; i++) {
      frame.setCursor(S(128 + i * 8), S(26 - i * 9));
      frame.setTextSize(2 * (1 + i / 2));
      frame.print('z');
    }
  }
  if (mood == THINKING) {
    for (int i = 0; i < 3; i++) {
      bool on = (now / 300) % 3 == (unsigned)i;
      circ(122 + i * 10, 18, on ? 3 : 2, on ? col : rgb(0x205060));
    }
  }

  tft.drawRGBBitmap(X0, 0, frame.getBuffer(), W, H);
}

void updateLed(unsigned long now) {
  float breathe = 0.6f + 0.4f * sinf(now / (mood == SLEEPY ? 1400.0f : 900.0f));
  uint8_t r = (ledColour >> 16) * breathe, g = ((ledColour >> 8) & 0xFF) * breathe, b = (ledColour & 0xFF) * breathe;
  led.setBrightness(brightness);
  led.setPixelColor(0, led.Color(r, g, b));
  led.show();
}

void touchEvent(const char *kind) {
  Serial.printf("TOUCH %s\n", kind);
  lastTouchAt = millis();
  if (!strcmp(kind, "TAP")) { setMood(mood == SLEEPY ? HAPPY : (Mood)((mood + 1) % MOOD_COUNT)); buzz(BUZZ_TAP); }
  else if (!strcmp(kind, "DOUBLE")) { setMood(LOVE); buzz(BUZZ_DOUBLE); }
  else if (!strcmp(kind, "HOLD")) { setMood(SLEEPY); buzz(BUZZ_HOLD); }
}

void readTouch(unsigned long now) {
  static bool down = false, held = false, pendingTap = false;
  static unsigned long downAt = 0, upAt = 0, lastChange = 0;
  bool raw = digitalRead(PIN_TOUCH);
  if (raw != down && now - lastChange > 25) {
    lastChange = now;
    down = raw;
    if (down) { downAt = now; held = false; }
    else if (!held) {
      if (pendingTap && now - upAt < 350) { pendingTap = false; touchEvent("DOUBLE"); }
      else { pendingTap = true; upAt = now; }
    }
  }
  if (down && !held && now - downAt > 800) { held = true; pendingTap = false; touchEvent("HOLD"); }
  if (pendingTap && !down && now - upAt >= 350) { pendingTap = false; touchEvent("TAP"); }
}

void handle(String line) {
  line.trim();
  String cmd = line, arg = "";
  int sp = line.indexOf(' ');
  if (sp > 0) { cmd = line.substring(0, sp); arg = line.substring(sp + 1); arg.trim(); }
  cmd.toUpperCase();
  String argU = arg; argU.toUpperCase();

  if (cmd == "MOOD") {
    for (int i = 0; i < MOOD_COUNT; i++)
      if (argU == MOOD_NAMES[i]) { demo = false; setMood((Mood)i); return; }
    Serial.println("ERR unknown mood");
  } else if (cmd == "LED") {
    if (argU == "AUTO") { ledAuto = true; ledColour = LOOKS[mood].glow; }
    else { ledAuto = false; ledColour = strtoul(arg.c_str(), nullptr, 16) & 0xFFFFFF; }
    Serial.println("OK");
  } else if (cmd == "BRIGHT") {
    brightness = constrain(arg.toInt(), 0, 255);
    Serial.println("OK");
  } else if (cmd == "DEMO") {
    demo = argU != "OFF";
    Serial.println(demo ? "DEMO ON" : "DEMO OFF");
  } else if (cmd == "VIBE") {
    static uint16_t pulse[2] = {0, 0};
    int ms = constrain(arg.toInt(), 1, 500);
    pulse[0] = ms;
    buzz(pulse);
    Serial.println("OK");
  } else if (cmd == "PING") {
    Serial.println("PONG");
  } else if (cmd == "HELP" || cmd == "") {
    Serial.println("MOOD <HAPPY|CALM|WORRIED|GRUMPY|SLEEPY|LOVE|THINKING|SURPRISED>, LED <rrggbb|AUTO>, BRIGHT <0-255>, DEMO ON|OFF, VIBE <1-500>, PING, HELP");
  } else {
    Serial.println("ERR try HELP");
  }
}

void readSerial() {
  static String buf;
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') { if (buf.length()) handle(buf); buf = ""; }
    else if (buf.length() < 80) buf += c;
  }
}

void setup() {
  pinMode(PIN_MOTOR, OUTPUT);
  motorOff();

  Serial.begin(115200);
  pinMode(PIN_TOUCH, INPUT_PULLDOWN);

  SPI.begin(PIN_SCK, -1, PIN_MOSI, PIN_CS);
  tft.init(240, 320, DISPLAY_SPI_MODE);
  tft.setRotation(SCREEN_ROTATION);
  tft.fillScreen(BG);

  led.begin();
  randomSeed(esp_random());
  nextBlink = millis() + 1500;
  if (!frame.getBuffer()) Serial.println("ERR no memory for the frame buffer");
  Serial.println("HELLO nudge-b1");
}

void loop() {
  unsigned long now = millis();
  readSerial();
  readTouch(now);
  updateBuzz(now);

  if (demo && now - lastDemo > 3000 && now - lastTouchAt > 3000) {
    lastDemo = now;
    setMood((Mood)((mood + 1) % MOOD_COUNT));
  }

  const Look &t = LOOKS[mood];
  const float k = 0.25f;
  cur.eyeH = ease(cur.eyeH, t.eyeH, k);
  cur.lidTilt = ease(cur.lidTilt, t.lidTilt, k);
  cur.smile = ease(cur.smile, t.smile, k);
  cur.lookX = ease(cur.lookX, t.lookX + (mood == CALM ? sinf(now / 1500.0f) * 0.5f : 0), k);
  cur.lookY = ease(cur.lookY, t.lookY, k);

  static unsigned long lastFrame = 0;
  if (now - lastFrame >= 40) {
    lastFrame = now;
    render(now);
    updateLed(now);
  }
}
