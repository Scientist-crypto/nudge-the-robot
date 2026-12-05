# Wiring

Everything on the B1 core board is soldered on. The only things you have to wire are the
five connectors. The board is 43 x 50 mm with four M2 holes, and it sits under the top
panel with the parts side facing down.

The head holds the LED and the touch sensor. They are not on the board, they sit on 4 pin
JST PH cables so they can go up into the head where you can see and touch them.

## The connectors

| Where | What | Pins |
| --- | --- | --- |
| J1 | USB-C | power and serial from the laptop |
| J2 | screen | 8 pin JST PH |
| J3 | vibration motor | 2 pin JST PH |
| J4 | head LED | 4 pin JST PH |
| J5 | head touch sensor | 4 pin JST PH |

All four PH connectors are vertical SMD parts, so the cables come straight up off the
board, not sideways. Pin 1 is marked on the silkscreen.

### J2, the screen

| Pin | Signal |
| --- | --- |
| 1 | 3V3 |
| 2 | GND |
| 3 | CS |
| 4 | RST |
| 5 | DC |
| 6 | SDA (MOSI) |
| 7 | SCK |
| 8 | 3V3 |

Pins 1 and 8 are both 3V3 because the backlight on these modules wants its own supply
pin. There is no brightness control, the backlight is just on.

SCK and SDA each go through a 33 ohm resistor on the board, R15 and R16, to keep the
edges from ringing down a loose cable.

The pin order on 8 pin ST7789V modules is not the same from every seller. Check yours
against this list before you plug it in.

### J4, the head LED

| Pin | Signal |
| --- | --- |
| 1 | 5V |
| 2 | GND |
| 3 | data in |
| 4 | not connected |

The LED is a WS2812B type, so it runs off 5V, not 3.3V. The ESP32-C3 only puts out 3.3V
logic, which is not enough to drive it reliably, so the data line goes through an
SN74AHCT1G125 buffer, U5, powered from 5V. After the buffer there is a 330 ohm resistor,
R11, in series with the data line.

Put a 100nF capacitor across the LED's own power pins up in the head. It is not on the
board because the LED is not on the board.

### J5, the head touch sensor

| Pin | Signal |
| --- | --- |
| 1 | 3V3 |
| 2 | GND |
| 3 | sensor output |
| 4 | GND |

A TTP223 breakout. Pin 4 is a second ground so the cable has a return right next to the
signal wire instead of the signal running on its own.

Touch works through plastic but it does not like an air gap. The sensor pad has to sit
flat against the inside of the head.

### J3, the motor

Two pins. Pin 1 is the positive side, pin 2 is the side the transistor switches.

The motor is a 3V coin type and the board only has 5V, so there is a 22 ohm resistor,
R14, in line to drop it. A MMBT3904, Q1, switches the low side, driven from GPIO20
through a 470 ohm resistor, and a 1N4148W, D3, sits across the motor to catch the kick
when it switches off.

## Pins on the ESP32-C3

| What | Pin |
| --- | --- |
| Screen SCK | GPIO6 |
| Screen SDA | GPIO5 |
| Screen CS | GPIO10 |
| Screen DC | GPIO1 |
| Screen RST | GPIO0 |
| Touch output | GPIO3 |
| LED data | GPIO7 |
| Motor | GPIO20 |
| BOOT button | GPIO9 |

RESET is on the EN pin, not a GPIO. GPIO2 and GPIO8 are strapping pins with 10k pullups
on the board, so leave them alone. GPIO4 is not connected to anything.

GPIO20 is also UART0 RX. That pin drives the motor here, so the hardware serial port is
gone and the firmware talks over USB CDC instead. See `firmware/NOTES.md`.

## USB

J1 is a HRO TYPE-C-31-M-12 receptacle, power and data on one cable. The CC pins have the
usual 5.1k resistors so a host sees it as a device. D+ and D- go through 22 ohm resistors
and a USBLC6-2SC6 for ESD, and the incoming 5V goes through a 1A resettable fuse. 3.3V
comes from a TLV1117LV33 in SOT-223.

A plain charging cable will power the board but will not talk to it. You need a cable
with data lines in it.

## Test points

Four pads on the board: 5V, 3V3, GND and TX. The TX pad is the chip's UART0 transmit
through a 470 ohm resistor, so you can watch the boot messages with a USB serial adapter
even though the motor has taken the RX pin.
