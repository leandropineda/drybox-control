# Electrical schematic

Use the [wiring guide](wiring.md) for module terminal markings, ground distribution, and commissioning. The [bill of materials](BOM.md) uses the same reference designators.

## Both fans

```mermaid
flowchart LR
    Buck["Regulated 5 V"] --- M1["M1 · Circulation fan"]
    M1 -. tach .-> GPIO27["ESP32 GPIO27"]
    Fuse["Fused 12 V"] --- M2["M2 · Exhaust fan"]
    M2 --- Q2["Q2 switches return"]
```

Both motors are on the [power schematic](#power-and-heater-protection). Follow the 5 V output of U2 at the lower right to find M1. The [ESP32 sheet](#esp32-and-peripherals) shows M1's three pins and tach pull-up.

| Fan | Original Arduino Nano | ESP32 fork |
| --- | --- | --- |
| **M1 · Circulation** at the heater | D10 varies fan speed through a MOSFET. | The **3-pin NF-A6x15 5V** runs at full speed from the regulated 5 V rail whenever the box has power. Its tach output goes to GPIO27. The controller requires valid RPM before enabling heat. [ESP32 sheet](#esp32-and-peripherals) |
| **M2 · Exhaust** at the vent | D9 runs the air exchange fan through a MOSFET at a configured PWM duty. | GPIO26 switches the **two-wire 12 V fan** on and off through Q2. It runs for 20 seconds every five minutes during drying and for 30 seconds after a completed or stopped cycle. [Power sheet](#power-and-heater-protection) |

The Nano uses its pins as control signals. The MOSFETs switch the fan current from the supply. The fork powers M1 continuously so its tach signal remains available before heating and after the heater stops. Pin 3 on the NF-A6x15 5V reports RPM. The separate PWM speed input belongs to the four-pin PWM variant. [Original Nano outputs](https://github.com/werner-rh/drybox-control/blob/5b30de962ea5db1f7ae26eb56a1da5e9c876f51b/DryBoxControl.ino#L32-L38) · [Noctua pinout](https://www.noctua.at/en/products/nf-a6x15-5v/specifications)

## Power and heater protection

![Power schematic showing the heater, thermal limit, M2 exhaust fan at center, and M1 circulation fan at lower right](schematic-power.svg)

[Open full-size power schematic](schematic-power.svg)

K1 is drawn with its coil de-energized. TCO1 is normally closed and supplies the coil through F3. If TCO1 opens, K1 opens terminals 30 to 87 and disconnects the heater feed. Q1 is the heater's normal low-side switch. D1 and D2 point their cathodes toward the positive sides of the coil and exhaust fan, respectively.

## ESP32 and peripherals

![Electrical schematic of the ESP32, encoder, circulation fan, and both sides of the I²C level shifter](schematic-control.svg)

[Open full-size ESP32 schematic](schematic-control.svg)

A filled dot marks a junction. Identical net labels connect across sheets. The Q1 and Q2 symbols show the switching paths of the assumed modules. Match their actual terminal markings to the wiring guide.

## Heater circuit overview

```mermaid
flowchart TD
    Input["12 V input"] --- F1["F1 main fuse"] --- Rail["Fused 12 V"]
    Rail --- Contact["K1 normally open contact · 30–87"]
    Contact --- Heater["H1 heater"] --- Q1["Q1 low-side switch"] --- Ground["GND"]
    Rail --- F3["F3 control fuse"] --- Limit["TCO1 normally closed limit"]
    Limit --- Coil["K1 relay coil · 86–85"] --- Ground
    Coil -. closes .-> Contact
```

Solid lines show the main heater and relay-coil current paths. The dotted arrow shows the mechanical link inside K1. Both fans and the buck are shown on the power schematic above.
