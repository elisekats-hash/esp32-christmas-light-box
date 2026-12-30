# ESP32 Christmas Light Box

A rechargeable, remote-controlled Christmas decoration built as a handmade gift. The prototype combines an ESP32-S3, an OLED display, eight decorative LEDs and a buzzer, assembled on two soldered perfboards.

## Finished Prototype

![Completed Christmas Light Box](images/front.jpeg)

| Rear Board | Side Profile |
| :---: | :---: |
| ![Rear board](images/rear.jpeg) | ![Side profile](images/side.jpeg) |

## Project Demonstration

A demonstration of battery-powered operation, IR remote control, OLED animations, LED effects and buzzer playback.

https://github.com/user-attachments/assets/e90c8a79-cb46-4316-8c88-40f6f30f6625

## Circuit Schematic

![Circuit Schematic](hardware/schematic.png)

[View PDF](hardware/Xmas2026.pdf) |
[KiCad Source](hardware/Xmas2026.kicad_sch)

## Features

- Ten OLED animations on a 128 x 64 SH1106 display.
- Eight independently controlled LEDs driven by a 74HC595 serial-to-parallel shift register, with nine selectable effects (including off).
- Infrared remote control for pattern selection, LED effects, playback and software standby.
- Three buzzer melodies with PWM-based volume control.
- Modular Arduino C++ firmware with separate display, IR control and buzzer modules.
- Non-blocking timing for concurrent animation, IR input and music playback.
- Rechargeable 3.7 V Li-ion battery with a removable JST connector.

## Hardware

| Component | Description |
|---|---|
| Microcontroller | Seeed Studio XIAO ESP32-S3 |
| Display | 128 x 64 SH1106 I2C OLED (address `0x3C`) |
| LED driver | 74HC595, eight LEDs and individual current-limiting resistors |
| User control | IR receiver and remote; firmware also supports a pushbutton |
| Audio | Buzzer |
| Power | 3.7 V rechargeable Li-ion battery, 500 mAh, JST connector |
| Construction | Two double-sided perfboards joined into a freestanding display |

The front perfboard holds the OLED, decorative LEDs and IR receiver. The rear perfboard holds the XIAO, shift register, associated circuitry and buzzer.

### Pin assignments

| XIAO pin | GPIO | Connection |
|---|---:|---|
| D0 | 1 | 74HC595 RCLK / latch (pin 12) |
| D1 | 2 | 74HC595 SRCLK / clock (pin 11) |
| D2 | 3 | 74HC595 SER / data (pin 14) |
| D3 | 4 | IR receiver output |
| D4 | 5 | OLED SDA |
| D5 | 6 | OLED SCL |
| D6 | 43 | Optional pushbutton to GND (internal pull-up) |
| D7 | 44 | Buzzer |
| D8 | 7 | Power indicator LED through a resistor |
| 3V3 | — | 3.3 V peripheral supply |
| GND | — | Common ground |

Power the 74HC595 at 3.3 V, connect OE (pin 13) to GND and SRCLR/MR (pin 10) to 3.3 V, and use a 100 nF bypass capacitor near the IC. Each LED requires its own current-limiting resistor; choose resistor values within the driver and LED ratings.

The battery connects to the XIAO's dedicated BAT+ and BAT− pads, not the 3V3 pin. Verify the polarity and use a compatible protected rechargeable single-cell battery. Disconnect power before wiring or soldering.

## Firmware

```text
XmasFinal/
├── XmasFinal.ino   # Setup, main loop and application state
├── Control.cpp    # IR decoding and button-repeat handling
├── Control.h
├── Display.cpp    # OLED and external LED animations
├── Display.h
├── Buzzer.cpp     # Non-blocking audio playback and volume
├── Buzzer.h
└── pitches.h      # Note frequency constants
```

### Build and upload

1. Install Arduino IDE and the ESP32 Arduino board package (3.x).
2. Install the IRremote, Adafruit SH110X, Adafruit GFX and Adafruit BusIO libraries.
3. Open `XmasFinal/XmasFinal.ino`.
4. Select the Seeed Studio XIAO ESP32-S3 and the correct USB port. Enable USB CDC On Boot if the setting is available.
5. Compile and upload the sketch.

## Remote controls

| Button | Function |
|---|---|
| POWER | Enter or exit software standby |
| 0–9 | Select an OLED animation |
| Fast back / forward | Previous / next animation |
| Pause | Freeze / resume animations |
| FUNC/STOP | Return to the main menu and stop music |
| EQ | Cycle through LED effects |
| UP / DOWN | Adjust the number of active LEDs |
| VOL+ / VOL− | Adjust buzzer volume |
| ST/REPT | Play, pause or resume music |

Software standby does not disconnect the battery. Unplug the battery and USB for complete power-off.

## Prototyping and Assembly

The circuit was initially assembled and tested on a 
breadboard before being transferred to two hand-soldered 
perfboards. The front board houses the OLED, decorative 
LEDs and IR receiver, while the rear board houses the 
microcontroller, shift register and buzzer.

| Breadboard Testing | Perfboard Assembly |
| :---: | :---: |
| ![Breadboard](images/breadboard.jpeg) | ![Soldering](images/soldering.jpeg) |

## Prototype notes

- The gift was assembled and tested in December 2026. The final physical pushbutton was unreliable, so everyday operation uses the IR remote. Pushbutton support remains in the firmware.
- The final build uses the removable battery connector instead of a dedicated slide switch.
- An OLED startup issue occurred on battery power and was resolved by resetting the XIAO. A future revision could improve cold-start reliability and add a dedicated power switch.
