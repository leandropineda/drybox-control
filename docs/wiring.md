# Wiring

See the [electrical schematic](schematic.md) for the circuit symbols, supply rails, and relay contact and coil connections.

The diagrams describe the 12 V brick and HW-64 build. Repeated net names are electrical connections across sections and sheets. A filled dot is a junction. The relay contact and coil marked K1 belong to the same relay.

Sheet 1 shows both fans together. The fan section includes the M1 tach connection to GPIO27. R3 is the same 10 kΩ pull-up shown on sheet 2.

## Sheet 1 · Power and independent heater limit

![Power and independent heater limit wiring with M2 exhaust and M1 circulation fans together](wiring-power.svg)

[Open full-size wiring diagram with both fans](wiring-power.svg)

M2 uses the two-wire 12 V exhaust fan's power leads. It has no tach output. Home Assistant reports the Q2 on/off command for M2 and measured RPM for M1. The heater interlock uses M1's RPM.

The normally closed temperature limit TCO1 carries only K1 coil current. If TCO1 opens, K1 releases and its normally open contact removes 12 V from Q1 and the heater. Q1 independently switches the heater's low side during normal operation. K1 stays energized while the drybox is powered and the temperature limit is closed.

| Net or point | Connections |
| --- | --- |
| +12_RAW | J1 positive to F1 input. Locate F1 close to the power inlet. |
| +12_FUSED | F1 output to K1 terminal 30, F2 input, and F3 input. |
| HEAT_12V | K1 normally open terminal 87 to Q1 VIN+. Q1 OUT+ and OUT− go to H1. |
| EXHAUST_12V | F2 output to Q2 VIN+. Q2 OUT+ and OUT− go to M2. D2 cathode goes to OUT+ and anode to OUT−. |
| CTRL_12V | F3 output to U2 IN+ and TCO1 input. |
| K1 coil + | TCO1 output to K1 terminal 86 and D1 cathode. Terminal 85 and D1 anode go to ground. |
| +5V | U2 OUT+ set to 5.0 V. Feeds the DevKit 5 V input, M1, the LCD, and the level shifter's high-voltage side. |
| GND | J1 negative, Q1 and Q2 VIN− and signal grounds, K1 terminal 85, buck ground, and control wiring ground. Use a distribution point for power returns so heater and fan current stays out of the ESP32 signal wiring. |

The drawings assume XY-MOS-style modules with separate load terminals and low-side switching. Check your boards' marked terminals, default-off behavior, 3.3 V trigger compatibility, and voltage drop under load. If one module uses an isolated trigger input, follow its documented input return wiring and recheck reset behavior.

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
| GPIO25 | Heater MOSFET Q1 TRIG. R1 pulls this input to GND in hardware when the GPIO is high impedance. |
| GPIO26 | Exhaust MOSFET Q2 TRIG. R2 pulls this input to GND in hardware when the GPIO is high impedance. |

Use the fan's connector pinout for its exact model. If using the compatible 5 V four-pin PWM variant, leave its PWM wire open for full speed. Confirm stable RPM while the fan is mounted and check the airflow direction. RPM indicates that the rotor is turning. The independent heater limit also protects against hazards such as a blocked air path.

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
