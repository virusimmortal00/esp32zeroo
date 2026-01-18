# ESP32-S3-Zero Pinout (project reference)

This repo targets the **Waveshare ESP32-S3-Zero** style board.

## Key notes
- **GPIO33..GPIO37**: not exposed (used for **Octal PSRAM** on this board)
- **WS2812 RGB LED (NeoPixel)**: DIN is **GPIO21**
- **BOOT button**: **GPIO0** (hold BOOT while plugging in USB-C to enter flashing mode)
- **UART0 pins**:
  - **TX**: GPIO43
  - **RX**: GPIO44

## Exposed pins (as labeled on the vendor pinout)

### Power / control
- 5V
- GND
- 3V3(OUT)
- BOOT: GPIO0

### Left side (top → bottom)
- GPIO1
- GPIO2
- GPIO3
- GPIO4
- GPIO5
- GPIO6

### Right side (top → bottom)
- UART0 TX (GPIO43)
- UART0 RX (GPIO44)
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

### Bottom / extra pads (as labeled on the back view, top → bottom)
- GPIO45
- GPIO42
- GPIO41
- GPIO40
- GPIO39
- GPIO38
- GPIO18
- GPIO17

## Where this is also stored in code
See `include/board_pinout_esp32_s3_zero.h` for the same info plus a few project pin constants.

## DRV8833 dual H-bridge (DC motor driver) wiring notes

This section is for the common small **DRV8833 dual H-bridge breakout** (often labeled `IN1..IN4`, `OUT1..OUT4`, `VCC`, `GND`).

### Power (important)
- **Motor power**: supply the driver’s motor power input from your motor source (often labeled `VM`, `VIN`, or sometimes `VCC` depending on board).
- **Logic power**: some breakouts use the same `VCC` for logic + motor; others separate them. Check your board silkscreen/datasheet.
- **Common ground**: ESP32 GND **must** connect to DRV8833 GND.
- **Do not power motors from 3V3(OUT)**: use a proper motor supply; the ESP32 3.3V rail is not a motor power source.

### Motor A (one DC motor)
- **OUT1/OUT2** → the two motor terminals (swap to reverse “forward” direction)
- **IN1/IN2** → two ESP32 GPIOs (direction + PWM)

Suggested project defaults (matches `include/board_pinout_esp32_s3_zero.h`):
- **DRV8833 IN1** → **GPIO15** (`PIN_DRV8833_AIN1`)
- **DRV8833 IN2** → **GPIO16** (`PIN_DRV8833_AIN2`)

### Motor B (optional second DC motor)
- **OUT3/OUT4** → motor terminals
- **IN3/IN4** → two more ESP32 GPIOs (choose any safe GPIOs not used by BOOT/UART/NeoPixel)
