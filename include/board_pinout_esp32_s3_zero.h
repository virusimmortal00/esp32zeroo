#pragma once

/*
  ESP32-S3-Zero (Waveshare) - quick pinout reference

  This project uses an ESP32-S3-Zero style board. Notes gathered from the vendor
  pinout + your board notes:

  - GPIO33..GPIO37: NOT exposed (used by Octal PSRAM on this board)
  - WS2812 RGB LED (NeoPixel) DIN: GPIO21
  - Boot button: GPIO0 (hold BOOT while plugging USB-C to enter flashing mode)
  - UART0 default pins:
    - TX: GPIO43
    - RX: GPIO44

  Exposed header labels from the board pinout image:

  Power / control:
  - 5V
  - GND
  - 3V3(OUT)
  - BOOT: GPIO0

  Left side (top->bottom, as labeled):
  - GPIO1
  - GPIO2
  - GPIO3
  - GPIO4
  - GPIO5
  - GPIO6

  Right side (top->bottom, as labeled):
  - UART0 TX: GPIO43
  - UART0 RX: GPIO44
  - GPIO13
  - GPIO12
  - GPIO11
  - GPIO10
  - GPIO9
  - GPIO8
  - GPIO7
  - GPIO16
  - GPIO15
  - GPIO14

  Bottom/extra pads (top->bottom on the back view, as labeled):
  - GPIO45
  - GPIO42
  - GPIO41
  - GPIO40
  - GPIO39
  - GPIO38
  - GPIO18
  - GPIO17

  Tip:
  - If you want a single place to keep project-specific pin choices, define them
    in a small section below and include this header from your sources.
*/

// Project-specific defaults (edit as needed)
static constexpr uint8_t PIN_NEOPIXEL_DIN = 21; // WS2812 DIN
static constexpr uint8_t PIN_BOOT = 0;
static constexpr uint8_t PIN_UART0_TX = 43;
static constexpr uint8_t PIN_UART0_RX = 44;

// DRV8833 (single DC motor) suggested defaults:
// - Wire DRV8833 IN1/IN2 to these GPIOs.
// - Avoids BOOT/UART pins and the NeoPixel pin.
static constexpr uint8_t PIN_DRV8833_AIN1 = 15;
static constexpr uint8_t PIN_DRV8833_AIN2 = 16;

