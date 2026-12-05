# Firmware notes

`nudge_b1/nudge_b1.ino` is the firmware for the Nudge B1 core board. It draws the
animated face on the screen, drives the LED and the touch sensor in the head, buzzes
the vibration motor, and takes commands over USB serial.

It compiles, but it has not been run on a real B1 board yet.

## Board settings

Built with the Arduino ESP32 core, version 3.3.12.

- Board: **ESP32C3 Dev Module**
- USB CDC On Boot: **Enabled**

CDC On Boot has to be enabled. GPIO20 is the vibration motor on this board, and it is
also the UART0 RX pin, so the serial port has to be the USB one. The sketch refuses to
build if the setting is wrong.

## Libraries

| Library | Version |
| --- | --- |
| Adafruit GFX Library | 1.12.6 |
| Adafruit ST7735 and ST7789 Library | 1.11.0 |
| Adafruit NeoPixel | 1.15.5 |

## Pins

| What | Pin |
| --- | --- |
| Screen SCK | GPIO6 |
| Screen SDA / MOSI | GPIO5 |
| Screen CS | GPIO10 |
| Screen DC | GPIO1 |
| Screen RST | GPIO0 |
| Touch sensor out | GPIO3 |
| LED data in | GPIO7 |
| Vibration motor | GPIO20 |
| Boot button | GPIO9 |

Reset is on the EN pin. The screen backlight is tied to 3V3, so there is no brightness
control for it. GPIO2 and GPIO8 are strapping pins and GPIO4 is not connected.

## Serial commands

115200 baud, one command per line.

| Command | What it does |
| --- | --- |
| `MOOD <name>` | HAPPY, CALM, WORRIED, GRUMPY, SLEEPY, LOVE, THINKING or SURPRISED |
| `LED <rrggbb>` | Set the LED colour, or `LED AUTO` to follow the mood |
| `BRIGHT <0-255>` | LED brightness |
| `DEMO ON\|OFF` | Cycle through every mood on its own |
| `VIBE <ms>` | Buzz the motor once, 1 to 500 ms |
| `PING` | Answers `PONG` |
| `HELP` | Lists the commands |

It prints `TOUCH TAP`, `TOUCH DOUBLE` or `TOUCH HOLD` when the head is touched, and
`HELLO nudge-b1` when it starts.

## Things to check on the first real board

- The screen. The pin order on 8-pin ST7789V modules changes between sellers, so check
  the module against J2 before powering it up.
- If the picture is sideways or upside down, change `SCREEN_ROTATION` (0 to 3).
- If the picture is blank or the colours are noisy, try `DISPLAY_SPI_MODE = SPI_MODE3`.
- If the colours look inverted, add `tft.invertDisplay(false);` after `tft.init()`.
- The motor. Change the pulse lengths in the `BUZZ_` arrays if the buzz is too weak or
  too harsh.
