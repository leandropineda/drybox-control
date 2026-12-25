# Bill of materials

The references match the [wiring diagrams](wiring.md). This build uses one 12 V heater and two 5 V Noctua fans.

| Ref. | Qty. | Material | Specification or selection |
| --- | ---: | --- | --- |
| J1 | 1 | DC input plug and mating socket | Use a matching barrel jack with a published DC current rating, or a 15 A XT30 pair with the recessed contacts on the supply lead. Match polarity. |
| PSU | 1 | 12 V regulated DC supply | Reuse a NerdQAxe brick if its output rating accommodates the combined cold-start load. Start with the 10 A unit if available. |
| F1–F3 | 3 sets | DC inline blade-fuse holders and matching fuses | F1 at the 12 V input, F2 on the 5 V exhaust branch after the buck, and F3 on the 12 V feed to the buck and limit-relay coil. Choose ratings and time-current curves for the measured loads and smallest protected conductors. |
| U1 | 1 | ESP32-WROOM-32D or -32E DevKit | Classic ESP32, with an onboard USB-to-UART bridge and the GPIOs shown on the control sheet. |
| U2 | 1 | 12 V to 5 V adjustable buck converter | Reuse the HW-64 after checking its IC and testing the output with the DevKit, LCD, and both fans operating. Each NF-A6x15 5V is rated at up to 0.17 A. Allow for startup transients. |
| U3 | 1 | SHT31-D I²C breakout | 3.3 V compatible, default address 0x44. |
| U4 | 1 | Bidirectional 3.3 V to 5 V I²C level shifter | BSS138-type board for a 5 V LCD backpack, as drawn. A 3.3 V-compatible LCD interface can share the low-voltage bus directly. |
| LCD1 | 1 | 16×2 HD44780-compatible display with I²C backpack | Reuse the existing LCD. The firmware defaults to a PCF8574-type backpack at 0x27. |
| ENC1 | 1 | HW-040 rotary encoder with push switch | Reuse at 3.3 V. |
| Q1 | 1 | Active-high DC low-side MOSFET module | Reuse one 400 W dual-MOSFET board if it accepts a 3.3 V trigger and can handle the heater's measured cold-start current. |
| Q2 | 1 | TPS22918 5 V high-side load switch on an adapter or module | Active-high `ON` input accepts 3.3 V. The switch must carry M2's startup current. See the pin table for the bare IC. |
| C1 | 1 | 10 µF ceramic capacitor, 16 V, X7R | Place between Q2 VIN and GND, close to Q2. Include it only once if the module already supplies equivalent input bypass. |
| R1–R4 | 4 | 10 kΩ resistors, ¼ W | R1 and R2 hold Q1 TRIG and Q2 ON low at boot. R3 and R4 pull the two separate tach lines up to 3.3 V. |
| M1, M2 | 2 | Noctua NF-A6x15 5V, 3-pin | Reuse both 60 × 60 × 15 mm fans. Mount M1 on the cool side of the heater and M2 at the exhaust vent. Both tach outputs produce two pulses per revolution. |
| H1 | 1 | 12 V, 50 W electrically insulated ceramic PTC heater | Reuse after verifying mount, clearances, airflow, and current. The advertised element surface is around 230 °C. |
| K1 | 1 | Normally open DC power relay with 12 V coil | Form A automotive relay with a matching socket or insulated terminals. Contacts rated for the actual 12 V DC heater load and cold-start current. The schematic shows ISO terminals 30, 87, 85 and 86. |
| TCO1 | 1 | Normally closed one-shot thermal cutoff or manual-reset temperature limit | Published DC switching rating for the 12 V relay coil with the specified suppression. A manufacturer-specified DC-rated Microtemp G4 is one example for the coil circuit. Select the opening temperature for the measured mounting point and adjacent materials. |
| D1 | 1 | Relay-coil flyback diode | 1N4007 or equivalent for a suitable unsuppressed 12 V coil. Verify the relay's terminal polarity and suppression requirements. |
| D2 | 1 | Exhaust-switch clamp diode | 1N5822 or equivalent with adequate current and reverse-voltage ratings. Fit across the fan with its cathode at fan positive. |
| — | 1 set | Enclosure, spool supports, intake and exhaust vents | Reuse the drybox body and spool hardware. Keep the heater isolated from the plastic parts. |
| — | 1 set | Metal heater bracket, guard and heat shield | Use noncombustible support and hardware with clearances to plastic, spool, fan, insulation, and wiring. |
| — | 1 set | Copper wire, DC junction terminals, insulated crimps, heat shrink, and strain relief | Size power conductors for their fuses, load, and installation temperature. Use heat-rated wiring and insulation near the heater. Use a suitable crimp or the thermal-cutoff manufacturer's mounting method. |
| — | 1 | USB data cable | Match the DevKit port for the initial flash. |

The diagram starts at the isolated low-voltage output of the external brick. Enclose any exposed mains terminals if using a different supply.
