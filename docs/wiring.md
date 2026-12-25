# Wiring

See the [electrical schematic](schematic.md) for the circuit symbols, supply rails, and relay contact and coil connections.

The diagrams describe the 12 V brick and HW-64 build. Repeated net names are electrical connections across sections and sheets. A filled dot is a junction. The relay contact and coil marked K1 belong to the same relay.

Sheet 1 shows both fans together. R3 is the same 10 kΩ pull-up shown for M1 on sheet 2.

## Sheet 1 · Power and independent heater limit

![Power and independent heater limit wiring with M2 exhaust and M1 circulation fans together](wiring-power.svg)

[Open full-size wiring diagram with both fans](wiring-power.svg)

Use 3-pin NF-A6x15 5V fans for M1 and M2. The buck supplies both fans. M1 has constant power. Q2 switches the positive 5 V feed to M2 and leaves its ground tied to the ESP32 ground for tach feedback. Before powering M2, use the 5 V load-switch wiring on this sheet. The older 12 V exhaust wiring exceeds the Noctua's supply rating.

The normally closed temperature limit TCO1 carries only K1 coil current. If TCO1 opens, K1 releases and its normally open contact removes 12 V from Q1 and the heater. Q1 independently switches the heater's low side during normal operation. K1 stays energized while the drybox is powered and the temperature limit is closed.

| Net or point | Connections |
| --- | --- |
| +12_RAW | J1 positive to F1 input. Locate F1 close to the power inlet. |
| +12_FUSED | F1 output to K1 terminal 30 and F3 input. |
| HEAT_12V | K1 normally open terminal 87 to Q1 VIN+. Q1 OUT+ and OUT− go to H1. |
| CTRL_12V | F3 output to U2 IN+ and TCO1 input. |
| K1 coil + | TCO1 output to K1 terminal 86 and D1 cathode. Terminal 85 and D1 anode go to ground. |
| +5V | U2 OUT+ set to 5.0 V. Feeds the DevKit 5 V input, M1 pin 2, F2 input, the LCD, and the level shifter's high-voltage side. |
| M2_5V | Q2 VOUT to M2 pin 2. D2 cathode goes to M2_5V and anode to GND. |
| GND | J1 negative, Q1 VIN− and signal ground, Q2 GND, both fans' pin 1, K1 terminal 85, buck ground, and control wiring ground. Use a distribution point for power returns so heater and fan current stays out of the ESP32 signal wiring. |

The Q1 drawing assumes an XY-MOS-style module with separate load terminals and low-side switching. Check its terminal markings, default-off behavior, 3.3 V trigger compatibility, and voltage drop under load. If its trigger input is isolated, follow the module's documented input return wiring and recheck reset behavior.

### Q2 TPS22918 connections

| Pin on the IC | Connection |
| --- | --- |
| 1 VIN | F2 output from the regulated 5 V rail. Place C1 from VIN to GND next to the IC. |
| 2 GND | Shared GND. |
| 3 ON | GPIO26 with R2, 10 kΩ, to GND. |
| 4 CT | Open for the default rise time. |
| 5 QOD | Connect to VOUT for output discharge when Q2 is off. |
| 6 VOUT | M2_5V. |

Match the labels of a populated load-switch module to this table. R2 holds ON low during reset. With the heater disconnected, check that M2 stops when commanded off and both fans stay within their supply rating during switching. [TPS22918 datasheet](https://www.ti.com/lit/ds/symlink/tps22918.pdf)

Mount the fuse holders outside the heated chamber. Keep the 12 V high-current wiring physically clear of the encoder, I²C, and tachometer wiring.

## Sheet 2 · ESP32, display, encoder and fans

![ESP32 control and peripherals wiring](wiring-control.svg)

[Open full-size control diagram](wiring-control.svg)

| ESP32 connection | Peripheral |
| --- | --- |
| 5V, GND | Regulated 5 V rail and shared ground. Use the DevKit's documented 5 V input. Unplug this feed when powering it from USB. |
| GPIO21 SDA, GPIO22 SCL | 3.3 V side of the I²C bus. Connect U3 SHT31 here, along with U4's LV channels. Power U3 and U4 LV from 3.3 V. |
| U4 HV SDA and SCL | LCD1 SDA and SCL. The LCD and U4 HV use 5 V with shared ground. If the backpack is verified to use 3.3 V logic, use a compatible direct bus connection. |
| GPIO32, GPIO33, GPIO23 | HW-040 CLK, DT, and push switch respectively. Connect its supply to 3.3 V and its ground to GND. |
| GPIO27 | M1 tach output with R3 pull-up to 3.3 V. The firmware expects two pulses per revolution. On the 3-pin NF-A6x15 5V, connect pin 1 to GND, pin 2 to the regulated 5 V rail, and pin 3 to the tach input. |
| GPIO19 | M2 tach output with its own R4 pull-up to 3.3 V. Connect pin 1 to GND, pin 2 to M2_5V, and pin 3 to GPIO19. |
| GPIO25 | Heater MOSFET Q1 TRIG. R1 pulls this input to GND in hardware when the GPIO is high impedance. |
| GPIO26 | Q2 high-side load-switch ON. R2 holds this input low when the GPIO is high impedance. |

Use the fan's connector pinout for its exact model. Confirm stable RPM and correct airflow direction with both fans mounted. RPM indicates that the rotors are turning. Verify the independent thermal cutoff separately.

## Commissioning the heater

- Keep the 230 °C-rated PTC surface and its radiant heat away from the tote, printed supports, spool, fan, and ordinary wire. Use a metal mount and guard with a cool-side circulation fan blowing toward the element.
- Measure current from a cold start with the correct supply, airflow, and enclosure assembled. Check each fuse against the wire size, steady current, cold-start pulse, and holder rating. Confirm the brick does not drop out or sag enough to reset the controller.
- Establish the normal and maximum allowable temperature at the independent limit's mounting point. Use a temperature-rated probe and select the cutoff trip point and installation method from the component data. Account for temperature rise after power cuts. Exposed cutoff bodies and leads require the insulation specified by their manufacturer.
- Verify the independent cut before connecting the heater. Use an indicator load and open the TCO1 circuit while commanding Q1 on. Confirm the relay releases and the load loses power. Verify the actual cutoff's response using a controlled heat source and the manufacturer's test method. Also check that GPIO25 is off at power-up and reset.
- With protections installed and verified, supervise the first empty-box run and measure temperature at the spool position and around the heater, mount, and enclosure. Check the cold-start load and that the chamber stays within its material limits.

## Technical references

- [Independent temperature limit and contactor](https://www.watlow.com/-/media/documents/user-manuals/series-c-users-manual-rev-f.ashx#page=11)
- [Thermal cutoff ratings and installation](https://www.sensience.com/wp-content/uploads/2022/12/Microtemp_Catalog.pdf)
- [Noctua tachometer and PWM wiring](https://www.noctua.at/en/support/faqs/microcontroller-guide-pwm-setup-and-rpm-monitoring)
- [Noctua NF-A6x15 5V pinout](https://www.noctua.at/en/products/nf-a6x15-5v/specifications)
- [ESP32 DevKitC headers and power inputs](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-devkitc/user_guide.html)
- [DC blade fuse ratings and time-current curves](https://www.littelfuse.com/assetdocs/littelfuse-datasheet-287-atof?assetguid=43DCDCE8-8CA2-426F-8998-7E566F048D40)
