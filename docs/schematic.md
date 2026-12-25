# Electrical schematic

Use the [wiring guide](wiring.md) for module terminal markings, ground distribution, and commissioning. The [bill of materials](BOM.md) uses the same reference designators.

## Power and heater protection

![Electrical schematic of the 12 V distribution, heater, thermal limit, exhaust, and buck converter](schematic-power.svg)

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

Solid lines show the main heater and relay-coil current paths. The dotted arrow shows the mechanical link inside K1. The power schematic above includes the diode, exhaust, and buck connections.
