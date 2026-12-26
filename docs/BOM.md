# Bill of materials

The references match the [wiring diagrams](wiring.md). This build uses one 12 V heater and two 5 V Noctua fans.

| Ref. | Qty. | Material | Specification or selection |
| --- | ---: | --- | --- |
| J1 | 1 pair | XT30 DC input connector | Use the recessed-contact half on the 12 V supply lead. Verify polarity before connecting the drybox and fit strain relief. |
| PSU | 1 | 12 V regulated DC supply | Reuse a NerdQAxe brick if its output rating accommodates the combined cold-start load. Start with the 10 A unit if available. |
| F1–F3 | 3 sets | DC inline fuse holders and matching fuses | F1 at the 12 V input, F2 on the shared 5 V fan feed and F3 on the 12 V feed to the buck and K1 coil. Choose holder and fuse ratings for DC, the measured loads and the smallest protected conductors. |
| U1 | 1 | 38-pin ESP32-WROOM-32D DevKitC-style board | Use the USB-C CP2102 board. Match the GPIO labels and verify the 5 V pin on your specific board. |
| U2 | 1 | 12 V to 5 V adjustable buck converter | Reuse the HW-64 after checking its IC and testing the output with the DevKit, LCD, and both fans operating. Each NF-A6x15 5V is rated at up to 0.17 A. Allow for startup transients. |
| U3 | 1 | SHT30 I²C breakout | Power from 3.3 V. ESPHome uses `sht3xd` at 0x44. Confirm the breakout address before mounting. |
| LCD1, ENC1 | 1 assembly | 2.4-inch ST7789 TFT with EC11 encoder, V1.2 | 320×240 in landscape, 12-pin SPI and encoder header. Power the assembly from 3.3 V. |
| Q1 | 1 | XY-MOS 400 W dual-MOSFET board | Reuse one board for the heater. Verify active-high switching from 3.3 V and size it for the measured cold-start current. |
| U4 | 1 | 5 V high-side load-switch module | The diagram uses a Pololu Mini MOSFET Slide Switch with Reverse Voltage Protection, LV (2810). Use the `ON` input at 3.3 V logic with the slide set to OFF. |
| R1, R3, R4 | 3 | 10 kΩ resistors, ¼ W | R1 holds Q1 TRIG low at boot. R3 and R4 pull the two tach lines up to 3.3 V. |
| M1, M2 | 2 | Noctua NF-A6x15 5V, 3-pin | Reuse both 60 × 60 × 15 mm fans. Mount M1 on the cool side of the heater and M2 at the exhaust vent. Both tach outputs produce two pulses per revolution. |
| H1 | 1 | 12 V, 50 W electrically insulated ceramic PTC heater | Reuse after verifying mount, clearances, airflow, and current. The advertised element surface is around 230 °C. |
| K1 | 1 | Normally open DC power relay with 12 V coil | Use a socket or insulated terminals. Select contacts rated for the actual 12 V DC heater load and cold-start current. The drawing gives COM, NO and coil terminals, with ISO numbers for relays that use them. |
| TCO1 | 1 | Normally closed one-shot thermal cutoff | The MICROTEMP G4 has a published 5 A at 24 V DC resistive rating. Confirm interruption with the actual diode-suppressed K1 coil per the manufacturer's application notes. Choose the opening temperature for the measured mounting point and nearby materials. |
| D1 | 1 | Relay-coil flyback diode | Use a 1N4007 or equivalent across an unsuppressed K1 coil, with the cathode at coil positive. Verify polarity and any built-in suppression. |
| — | 1 set | Enclosure, spool supports, intake and exhaust vents | Reuse the drybox body and spool hardware. Keep the heater isolated from the plastic parts. |
| — | 1 set | Metal heater bracket, guard and heat shield | Use noncombustible support and hardware with clearances to plastic, spool, fan, insulation, and wiring. |
| — | 1 set | Copper wire, DC junction terminals, insulated crimps, heat shrink, and strain relief | Size power conductors for their fuses, load, and installation temperature. Use heat-rated wiring and insulation near the heater. Use a suitable crimp or the thermal-cutoff manufacturer's mounting method. |
| — | 1 | USB data cable | Match the DevKit port for the initial flash. |

The diagram starts at the isolated low-voltage output of the external brick. Enclose any exposed mains terminals if using a different supply.
