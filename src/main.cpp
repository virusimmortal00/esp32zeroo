#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "board_pinout_esp32_s3_zero.h"

// Basic "is the board alive?" test:
// - Blinks the on-board WS2812 RGB LED (NeoPixel) on ESP32-S3-Zero: GPIO21.
// - Prints a heartbeat over Serial (USB CDC on ESP32-S3).

static constexpr uint32_t BAUD = 115200;
static constexpr uint32_t BLINK_MS = 500;

static constexpr uint16_t NEOPIXEL_COUNT = 1;

// Most WS2812 use GRB ordering at 800KHz.
static Adafruit_NeoPixel pixels(NEOPIXEL_COUNT, PIN_NEOPIXEL_DIN, NEO_GRB + NEO_KHZ800);

static void setPixel(uint8_t r, uint8_t g, uint8_t b) {
  pixels.setPixelColor(0, pixels.Color(r, g, b));
  pixels.show();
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
  setPixel(0, 0, 0);

  Serial.println();
  Serial.println("ESP32-S3-Zero NeoPixel test starting...");
  Serial.print("NEOPIXEL_PIN = ");
  Serial.println(PIN_NEOPIXEL_DIN);
}

void loop() {
  static uint8_t state = 0;
  state = (state + 1) % 4;

  switch (state) {
    case 0: setPixel(0, 0, 0); break;       // off
    case 1: setPixel(255, 0, 0); break;     // red
    case 2: setPixel(0, 255, 0); break;     // green
    case 3: setPixel(0, 0, 255); break;     // blue
  }

  Serial.print("Heartbeat. NeoPixel state = ");
  Serial.println(state);

  delay(BLINK_MS);
}