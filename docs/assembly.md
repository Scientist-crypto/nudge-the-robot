# Putting one together

This is the B1 build, the one with the custom board. The stage 1 robot used a carrier
board with modules on it and is not described here.

Honest warning before you start: the board has been ordered from JLCPCB but a finished
robot has not been built on it yet. The firmware compiles and its pins match the board,
but it has not been run on real B1 hardware, and the enclosure bezel is not done. Treat
the steps below as the plan, not as something I have done end to end.

## What you need

- The B1 core board, assembled. JLCPCB solders everything, including the ESP32-C3 module.
- A 2.0 inch ST7789V screen, 240x320, with an 8 pin connector.
- A WS2812B type 5050 LED and a TTP223 touch breakout for the head.
- A 3V coin vibration motor.
- JST PH cables: one 8 pin for the screen, two 4 pin for the head, one 2 pin for the
  motor.
- A USB-C cable with data lines, not just a charging one.
- Four M2 screws.
- A 3D printer. `enclosure/step/` has the shell, the display cradle and the bezel.

The parts list with prices and links is in the README and in `bom.csv`.

## Print the shell first

Print the shell and the display cradle from `enclosure/step/`. PLA is fine. The bezel is
still being worked on, so leave it for now.

Print before you wire anything. If the print is off you want to find out before the
cables are in.

## Flash the board before it goes in the case

Plug the bare board into USB-C and flash `firmware/nudge_b1` while you can still reach
the BOOT and RESET buttons easily. The board settings and the library versions are in
`firmware/NOTES.md`.

Open a serial monitor at 115200. You should see `HELLO nudge-b1`. Type `PING` and it
should answer `PONG`. Nothing is connected yet, so that is all you are checking, that the
chip is alive and talking.

If you skip this and find out later that the board does not flash, you get to take the
whole thing apart again.

## The head

The LED and the touch sensor go in the head, on cables.

Solder the 4 pin cable to the LED: 5V, GND, data in, and leave the fourth wire off.
Solder a 100nF capacitor across the LED's power pins while you are there.

Solder the other 4 pin cable to the TTP223: 3V3, GND, output, and the fourth wire to
ground as well.

The touch pad has to sit flat against the inside of the head. An air gap kills the
sensitivity, so no space behind it.

Pinouts for both are in `wiring.md`.

## The screen

The screen goes in the display cradle. Run the 8 pin cable down to J2.

Check your module's pin order against the J2 table in `wiring.md` first. These modules
are not all wired the same way between sellers, and getting 3V3 and GND backwards will
end the screen.

## Everything else

Motor to J3. Head LED cable to J4, touch cable to J5. The connectors are vertical, so the
cables come straight up.

Board goes under the top panel, parts side facing down, on the four M2 holes. Keep the
back of the board flat against the panel, that is where the touch sensing wants to be.

Run the USB-C cable out of the opening at the back.

## Check it works

Plug in USB and open the serial monitor at 115200.

- `PING` should answer `PONG`.
- `MOOD HAPPY`, then `MOOD GRUMPY`. The face should change and the LED colour with it.
- `VIBE 100` should buzz the motor once.
- Touch the head. You should see `TOUCH TAP` come back. Hold it and you get `TOUCH HOLD`.
- `DEMO ON` runs through every mood on its own, which is the quickest way to see that the
  screen is drawing properly.

The full command list is in `firmware/NOTES.md`.

## If something is wrong

The screen is the usual suspect. A blank screen or noisy colours is almost always the
cable or the pin order, not the firmware. The screen's own rotation and SPI mode are
settings at the top of the sketch.

If the motor buzz is too weak or too harsh, the pulse lengths are in the sketch too.

If the LED does nothing, check that J4 pin 1 really has 5V on it. The LED will not run on
3.3V.
