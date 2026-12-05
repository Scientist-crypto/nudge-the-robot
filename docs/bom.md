# Notes on buying the parts

The actual list, with prices and links, is in the README and in `bom.csv`. This file is
the stuff that does not fit in a table: what gets assembled for you, what to watch out
for, and which part numbers caused trouble.

The whole build came to about $87 in single quantities. Most of that is the board and the
assembly, not the parts.

## What JLCPCB does and what you do

The B1 board was ordered from JLCPCB with assembly, so everything surface mount is
soldered on when it arrives, including the ESP32-C3 module. You do not solder the chip.
That is the point of the custom board, the stage 1 version had modules on a carrier and
was a pain.

The ESP32-C3-MINI-1-H4X needs JLCPCB's Standard assembly service rather than Economic.

What is left for you is the head wiring, the screen cable, the motor, the print and the
screws.

## Part numbers worth writing down

These are the ones where the design files are the truth and a close-looking part is the
wrong part.

The buttons are XKB TS-1187A-B-A-B, LCSC C318884. That variant is 1.5 mm tall with a
1.6 N press. There is a C-D-B variant, C318888, which looks identical in a listing but is
2 mm tall and 2.6 N. The footprint takes either one, so nothing will stop you fitting the
wrong one.

The USB-C receptacle is LCSC C165948. If you see C16594 written anywhere that is a typo,
a digit short.

The capacitors: 100nF is C14663, 1uF is C17032, both 0603. 10uF is C15850, 22uF is
C45783, both 0805.

## The touch sensor problem

The TTP223 originally picked was Tontek C80757. That LCSC code is dead now, the product
page is gone and a search for the code returns nothing, and it had zero stock at JLCPCB
before that anyway.

A replacement has not been chosen yet. There are TDSEMIC versions around but their
pinouts are not the same as the Tontek one and I have not verified them. If you are
building this, check the pinout of whatever TTP223 you get against `wiring.md` rather
than assuming.

This is why the sensor is on a cable in the head instead of on the board. A breakout from
anywhere will do.

## The screen

A 2.0 inch ST7789V, 240x320, with an 8 pin connector. The pin order is not standardised
between sellers, so the one you get may not match J2. Check it before plugging it in,
`wiring.md` has the table.

The firmware is written for 240x320. A 1.8 inch ST7735 will not just work, the driver and
the face layout are both different.

## The USB cable

A lot of cheap USB-C cables are charge only. The robot needs data, it talks to the laptop
over serial on the same cable that powers it. If the board powers up but nothing shows
on the serial port, try another cable before you start debugging anything else.

## 3D models

Some of the 3D models for the footprints are not in this repo. JST's STEP files are
behind a license that does not allow passing them on, and the button model came from the
LCSC part page. The board files and the gerbers are complete without them, the models
only affect the 3D preview in KiCad.
