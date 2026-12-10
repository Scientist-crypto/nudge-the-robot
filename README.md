# Nudge: the posture robot for your desk
Nudge is a small robot that sits on my desk and bugs me when I slouch. The webcam on the laptop watches how I'm sitting, there's a dashboard in the browser, and the robot (an ESP32) pulls a face.

Works on Windows, macOS and Linux with any webcam. The robot plugs in over USB (the older carrier board version also did Wi-Fi). Some extras are macOS only for now, I marked them (macOS).
## What it does
- Tells you when you slouch, lean in or crane your neck. The face goes worried, then grumpy, and the light goes amber then red.
- Reminds you to drink water every 30 minutes (goal is 8 glasses).
- Every 20 minutes it asks you to look far away for 20 seconds, the 20-20-20 thing.
- If you've been sitting 45 minutes it tells you to stretch. Getting up for more than a minute counts.
- Has a 25/5 focus timer.
- Asks for a high five when you hit a goal. You tap its head.
- Keeps stats for the day: how much of it you sat well, time at the desk, best streak, a chart and a log.
- Desktop notifications (macOS)
- It talks and makes sounds through your speakers (macOS). The dashboard clicks work in any browser.
- You can say "Hey Nudge" and talk to it. It can control the robot, call your phone, search the web and remember stuff about you. On macOS it can also run things on your computer. It works without the camera too. [more on this](#the-nudge-assistant)

All of this can be changed in Settings on the dashboard.

## Features
What works so far and what doesn't yet:

<img width="1200" height="1600" alt="IMG_3343" src="docs/images/prototype-sleeping.jpg" />

<img width="1200" height="1600" alt="IMG_3340" src="docs/images/prototype-front.jpg" />

| Feature | Status |
|---|---|
| Posture detection runs on your own laptop. No video gets sent anywhere or saved. | Working |
| It ignores normal stuff like looking at the keyboard or grabbing a drink. You have to slouch for a bit before it says anything. | Working |
| Face on a 2.0" screen: happy, calm, worried, grumpy, sleepy, love, thinking, surprised. It blinks. | Working |
| The top lights up in its mood colour, and you can tap, double tap or hold it | Working |
| "Hey Nudge" voice assistant. Uses your laptop speakers, so there's no mic or speaker in the robot. | Working (laptop app) |
| Break reminders, and a heads up before calendar events | Reminders and calendar work. Planning breaks around meetings isn't done |
| Checking in when you've been staring away for a while, instead of telling you off | Not started |
| Using keyboard and mouse activity to pick a good time to talk (not what you type, just how busy you are) | Not started |
| 3D printed body: shell, bezel, top panel, base, display mount | Still working on it |
| Just one USB-C cable, no battery | Working |

## How it works
Basically the laptop does all the thinking and the robot just does what it's told. The laptop sends it short messages over USB like "look worried", and the robot sends back when you tap or hold it. So the robot stays cheap.

### How it spots bad posture
A pose model on the laptop finds your head, shoulders and face in the webcam picture. First you sit up straight once so it knows what good looks like for you and your camera angle.

After that it keeps comparing: is your head dropping or going forward, are you leaning or tilted, are you too close to the screen. It smooths this out and waits a few seconds, otherwise it would go off every time you moved. Then it decides if you're good, warning, bad or away, and the robot reacts.

### The Nudge assistant
The wake word and speech to text run on the laptop, so your voice isn't uploaded. Only the text goes to a language model, plus the time and how your posture's been today. It can do timers, reminders, calendar and web search. If it's about to do something risky it asks you first and you have to say yes. It answers through the laptop speakers.

## Hardware
### The board
This is the Nudge B1 core, my custom 2 layer PCB. The 3D views come straight from the KiCad project in `pcb/`.

<p align="center">
  <img src="docs/images/pcb-3d-top.png" alt="Nudge B1 core PCB, 3D render, top" width="48%">
  <img src="docs/images/pcb-3d-bottom.png" alt="Nudge B1 core PCB, 3D render, bottom" width="48%">
</p>

The JST connector 3D models are not in this repo because JST's license does not allow redistributing them, and the button model comes from the LCSC part page for C318884, so it isn't included either. The board files and gerbers are complete without them.

### Bill of materials
Parts 2 to 17 are soldered onto it, and parts 18 to 26 plug into it or go around it. Prices and buying links are in the table.

|# | Part | Qty | Price | Link | Notes |
|---|---|---|---|---|---|
| 1 | Nudge B1 core PCB, 43 x 50 mm, 2 layer | 1 | $70 | https://jlcpcb.com | The custom board. Ordered from JLCPCB. Gerbers in `pcb/`. |
| 2 | ESP32-C3-MINI-1-H4X module | 1 | $2.79 | https://robu.in/product/espressif-esp32-c3-mini-1-h4-module/ | The brain. Soldered straight onto the board, not a carrier. LCSC C41349510. |
| 3 | TLV1117LV33 regulator, SOT-223 | 1 | $0.39 | https://www.ti.com/product/de-de/TLV1117LV/part-details/TLV1117LV33DCYR | Makes 3.3 V from the USB 5 V. |
| 4 | USBLC6-2SC6, SOT-23-6 | 1 | $0.15 | https://jlcpcb.com/partdetail/Stmicroelectronics-USBLC62SC6/C7519 | ESD protection on the USB lines. |
| 5 | SN74AHCT1G125 buffer, SOT-23-5 | 1 | $0.13 | https://www.ti.com/lit/ds/symlink/sn74ahct1g125.pdf | Shifts the LED data line from 3.3 V to 5 V. LCSC C7484. |
| 6 | MMBT3904 transistor, SOT-23 | 1 | $0.14 | https://www.digikey.com/en/products/detail/onsemi/MMBT3904/458868 | Switches the vibration motor. |
| 7 | 1N4148W diode, SOD-123 | 1 | $0.012 | https://robu.in/product/1n4148ws-slkor-75v-1-25v-4ns-150ma-sod-323-switching-diodes-rohs/ | Flyback diode across the motor. |
| 8 | 1 A resettable fuse, 1206 | 1 | $0.45 | https://www.mouser.com/en/c/circuit-protection/thermistors/resettable-fuses-pptc/ | On the incoming USB 5 V. |
| 9 | USB-C receptacle, HRO TYPE-C-31-M-12 | 1 | $0.086 | https://jlcpcb.com/partdetail/Korean_HropartsElec-TYPE_C_31_M12/C165948 | Power and serial over one cable. LCSC C165948. |
| 10 | JST PH 8 pin vertical SMD, B8B-PH-SM4-TB | 1 | $0.88 | https://www.digikey.in/en/products/detail/jst-sales-america-inc/B8B-PH-SM4-TB/926647 | Screen cable. LCSC C495548. |
| 11 | JST PH 4 pin vertical SMD, B4B-PH-SM4-TB | 2 | $1.32 | https://www.digikey.in/en/products/detail/jst-sales-america-inc/B4B-PH-SM4-TB/926643 | One for the LED, one for the touch sensor. LCSC C160354. |
| 12 | JST PH 2 pin vertical SMD, B2B-PH-SM4-TB | 1 | $0.47 | https://www.digikey.in/en/products/detail/jst-sales-america-inc/B2B-PH-SM4-TB/926641 | Vibration motor. LCSC C160352. |
| 13 | Tactile button, XKB TS-1187A-B-A-B | 2 | $0.08 | https://jlcpcb.com/partdetail/TS-1187A-B-A-B/C318884 | RESET and BOOT. 1.5 mm tall, 1.6 N. LCSC C318884. |
| 14 | 0603 resistors | 15 | $0.30 | https://robu.in/product/0603waf182jt5e-royal-ohm-100mw-thick-film-resistors-75v-%25c2%25b11-%25c2%25b1200ppm-%25e2%2584%2583-18-2%25cf%2589-0603-chip-resistor-surface-mount-rohs/ | 2 x 5.1k, 6 x 10k, 2 x 22R, 2 x 33R, 1 x 330R, 2 x 470R. |
| 15 | 22R resistor, 1206 | 1 | $0.13 | https://www.mouser.com/en/c/passive-components/resistors/smd-resistors-chip-resistors/current-sense-resistors/ | In series with the motor. |
| 16 | 0603 capacitors | 5 | $0.105 | https://jlcpcb.com/partdetail/CC0603KRX7R9BB104/C14663 | 4 x 100nF (LCSC C14663), 1 x 1uF (LCSC C17032). |
| 17 | 0805 capacitors | 4 | $0.34 | https://jlcpcb.com/partdetail/CL21A106KAYNNNE/C15850 | 3 x 10uF (LCSC C15850), 1 x 22uF (LCSC C45783). |
| 18 | 2.0 inch ST7789V colour screen, 240x320, 8 pin | 1 | $4.36 | https://www.buydisplay.com/2-inch-240x320-ips-tft-lcd-display-with-connector-fpc | The face. Plugs into the 8 pin connector. |
| 19 | WS2812B 5050 RGB LED | 1 | $0.85 | https://robu.in/product/16bit-ws2812b-5050-rgb-led-built-in-full-color-driving-lights-circular-development-board/ | The LED that glows through the top panel. Data goes through the 5 V buffer. |
| 20 | TTP223 capacitive touch sensor | 1 | $0.16 | https://robocraze.com/products/ttp223-touch-switch-module | In the head on a 4 pin cable. Feels a touch through 1 to 2 mm of plastic. |
| 21 | 3 V coin vibration motor | 1 | $0.24 | https://kitsguru.com/products/1027-10mm-diameter-2-7mm-width-flat-button-coin-type-micro-vibrator-motor-3v | On the 2 pin cable. |
| 22 | USB-C data cable | 1 | $1.32 | https://www.digikey.com/en/products/filter/usb-cables/455 | Careful, some cheap cables only charge. |
| 23 | PLA filament (shell, bezel, base, mount) | about 90 g | $0.77 | https://www.walmart.com/ip/Befenybay-3D-Printer-Filament-Holder-Universal-Adjustable-26-126mm-Filament-Mount-Rack-Bracket-PLA-ABS-Nylon-Wood-TPU-Other-3D-Printing-Material/1645412236 | Any opaque colour works. |
| 24 | Translucent or white PLA or PETG (top panel) | about 12 g | $0.10 | https://www.ebay.com/itm/800611113682 | Lets the LED glow through. |
| 25 | JST PH cables and jumper wires | about 14 | $1.08 | https://www.amazon.in/Male-Female-Connector-Pieces-Unbranded-connector/dp/B0HQWWXTKL?th=1 | For the screen, LED, touch sensor and motor. |
| 26 | M2 screws, 6 to 8 mm | 4 to 6 | $0.23 | https://onlyscrews.in/products/m2-x-6mm-phillips-round-head-laptop-screw | For the mount and the base. |
| | Total | |$86.88| | |

There is a machine readable copy in `bom.csv`.

## Why I made it
Before Nudge, I worked on a lot of software and hardware projects, and that meant sitting at my laptop for very long hours. I ended up with bad posture. I got lower back pain while thinking and coding, and I also had bad posture when I was standing.
I looked for a solution. I found two kinds. Wearables were too expensive, and they were uncomfortable to wear for long hours. Apps had too many false alarms, and they were easy to ignore, because it was only a notification on the screen. They were also annoying.
The idea came when I saw people making cute desk robots and desk buddies. I thought, what if a desk buddy could watch your posture and also can be an AI assistant that does work for you? I wanted Nudge to feel like a buddy. It should be happy for you, sad for you, and angry when you do something bad.
## How I built this
I am a solo founder, and I built Nudge with help from Claude. I have co-founders, but they did not have the hardware, software and debugging skills for this, so I had to do everything myself. I worked with Claude on the code, some of the CAD and the PCB layouts. I built, soldered, tested and debugged the hardware myself.
I did not make Claude do everything. I could have done it without Claude, but it would have taken much longer, and doing everything by hand is a poor use of time when the technology exists.
I coded for hours with Claude, and I debugged a lot. The code crashed many times and I kept going. After two or three months, the first introduction code ran perfectly. Then I added features, then the look of the dashboard, then the look of the enclosure and the hardware.
The hardware was very tough, because I had no friend to help me and I did it alone. I went through many enclosure versions over many months. Some were too cute, some were too soft, and some were very hard to make. I 3D printed them, added heat inserts, wired everything, bought many ESP32 boards and tested for months.
The last big failure was that the dashboard was not working with the robot. I solved it, but it cost me many ESP32 boards. The USB chip kept burning out because of an ungrounded soldering pad, and my soldering iron was shorting the chip. After many trials, the first posture robot worked flawlessly.
## Current progress

| Area | Status |
|---|---|
| Posture detection | Working |
| Robot face on the screen | Working |
| LED and touch sensor | Working |
| Basic robot firmware | Compiles, not run on the B1 board yet |
| Nudge voice assistant | Working in the laptop app |
| Dashboard | Working |
| Stage 1 prototype wiring | Working |
| Enclosure | In progress, bezel not done |
| Custom PCB | Final, ordered from JLCPCB |

The big Python app and the dashboard are in a private repository. This repository holds the hardware side of Nudge.
## Roadmap
- Finish the enclosure, including the bezel.
- Finish the custom PCB with the ESP32-C3 chip soldered on, to replace the stage 1 carrier board.
- Add the “thinking moment” check-ins, where Nudge checks in gently instead of telling you off.
- Add keyboard and mouse activity signals, so Nudge can pick a good moment to speak up.
- Plan breaks around meetings.
- Make versions for kids, the gym and yoga.
## Files

| What | Where |
|---|---|
| Enclosure files | `enclosure/` |
| PCB files | `pcb/` |
| Basic robot firmware | `firmware/nudge_b1/` |
| Board settings, pins and serial commands | `firmware/NOTES.md` |
| Documents | `docs/` |
| Pictures | `docs/images/` |
| Bill of materials | In this README, and in `bom.csv` |

### Repository layout
```text
nudge-the-robot/
  README.md
  LICENSE
  bom.csv
  docs/
    assembly.md
    bom.md
    wiring.md
    images/
  enclosure/
    step/
    stl/
  firmware/
    NOTES.md
    nudge_b1/
  pcb/
```
## License
MIT. See the LICENSE file. Copyright 2026 Vaishnav Naryal (Gyroid Robotics).
