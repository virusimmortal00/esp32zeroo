#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "board_pinout_esp32_s3_zero.h"

// ESP32-S3-Zero hardware test + DRV8833 single-motor demo:
// - Uses the on-board WS2812 (NeoPixel) for status (GPIO21).
// - Drives one DC motor through a DRV8833 breakout using two GPIOs (IN1/IN2).
// - Prints state over Serial (USB CDC).

static constexpr uint32_t BAUD = 115200;
static constexpr uint32_t STEP_MS = 30;

static constexpr uint16_t NEOPIXEL_COUNT = 1;

// Most WS2812 use GRB ordering at 800KHz.
static Adafruit_NeoPixel pixels(NEOPIXEL_COUNT, PIN_NEOPIXEL_DIN, NEO_GRB + NEO_KHZ800);

static void setPixel(uint8_t r, uint8_t g, uint8_t b) {
  pixels.setPixelColor(0, pixels.Color(r, g, b));
  pixels.show();
}

// --- DRV8833 motor control ---
// Typical wiring for Motor A:
// - DRV8833 OUT1/OUT2 -> motor terminals
// - DRV8833 IN1 -> ESP32 GPIO (PIN_DRV8833_AIN1)
// - DRV8833 IN2 -> ESP32 GPIO (PIN_DRV8833_AIN2)
// - DRV8833 GND -> ESP32 GND (common ground)
//
// Control scheme used:
// - Forward:  IN1 = PWM, IN2 = 0
// - Reverse:  IN1 = 0,   IN2 = PWM
// - Stop:     IN1 = 0,   IN2 = 0
//
// If your motor spins "backwards", swap the motor wires on OUT1/OUT2.

static constexpr uint32_t PWM_FREQ_HZ = 20000; // above audible range
static constexpr uint8_t PWM_RES_BITS = 10;   // 0..1023 duty
static constexpr uint8_t CH_IN1 = 0;
static constexpr uint8_t CH_IN2 = 1;

static constexpr uint32_t PWM_MAX = (1u << PWM_RES_BITS) - 1u;

static void motorInit() {
  pinMode(PIN_DRV8833_AIN1, OUTPUT);
  pinMode(PIN_DRV8833_AIN2, OUTPUT);

  ledcSetup(CH_IN1, PWM_FREQ_HZ, PWM_RES_BITS);
  ledcSetup(CH_IN2, PWM_FREQ_HZ, PWM_RES_BITS);
  ledcAttachPin(PIN_DRV8833_AIN1, CH_IN1);
  ledcAttachPin(PIN_DRV8833_AIN2, CH_IN2);

  ledcWrite(CH_IN1, 0);
  ledcWrite(CH_IN2, 0);
}

// speed: -255..255
static void motorSet(int speed) {
  speed = constrain(speed, -255, 255);
  uint32_t duty = (uint32_t)((abs(speed) * (int)PWM_MAX) / 255);

  if (speed > 0) {
    ledcWrite(CH_IN1, duty);
    ledcWrite(CH_IN2, 0);
    setPixel(255, 0, 0); // forward = red
  } else if (speed < 0) {
    ledcWrite(CH_IN1, 0);
    ledcWrite(CH_IN2, duty);
    setPixel(0, 255, 0); // reverse = green
  } else {
    ledcWrite(CH_IN1, 0);
    ledcWrite(CH_IN2, 0);
    setPixel(0, 0, 32); // stop = dim blue
  }
}

void setup() {
  Serial.begin(BAUD);

  // Helps with USB CDC boards (ESP32-S3) so you can see early logs.
  // If you don't care about early logs, you can remove this.
  uint32_t start = millis();
  while (!Serial && (millis() - start) < 2000) {
    delay(10);
  }

  pixels.begin();
  pixels.setBrightness(32); // keep it visible but not blinding
  setPixel(0, 0, 32);

  motorInit();
  motorSet(0);

  Serial.println();
  Serial.println("ESP32-S3-Zero DRV8833 motor demo starting...");
  Serial.print("NEOPIXEL_PIN = ");
  Serial.println(PIN_NEOPIXEL_DIN);

  Serial.print("DRV8833 IN1 = ");
  Serial.println(PIN_DRV8833_AIN1);
  Serial.print("DRV8833 IN2 = ");
  Serial.println(PIN_DRV8833_AIN2);
}

void loop() {
  // Cycle:
  // - ramp forward 0 -> 255
  // - ramp forward 255 -> 0
  // - stop briefly
  // - ramp reverse 0 -> 255
  // - ramp reverse 255 -> 0
  // - stop briefly

  static int phase = 0;
  static int speed = 0;

  switch (phase) {
    case 0: // forward ramp up
      speed += 5;
      if (speed >= 255) { speed = 255; phase = 1; }
      break;
    case 1: // forward ramp down
      speed -= 5;
      if (speed <= 0) { speed = 0; phase = 2; }
      break;
    case 2: // stop
      speed = 0;
      phase = 3;
      break;
    case 3: // reverse ramp up
      speed -= 5;
      if (speed <= -255) { speed = -255; phase = 4; }
      break;
    case 4: // reverse ramp down
      speed += 5;
      if (speed >= 0) { speed = 0; phase = 5; }
      break;
    case 5: // stop
      speed = 0;
      phase = 0;
      break;
  }

  motorSet(speed);

  Serial.print("phase=");
  Serial.print(phase);
  Serial.print(" speed=");
  Serial.println(speed);

  // Longer pauses at the stop phases for clarity
  if (phase == 2 || phase == 5) delay(800);
  delay(STEP_MS);
}