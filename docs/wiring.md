# Wiring and schematics

The two sheets use the terminal names printed on each module. A filled dot marks a junction. Matching net labels connect across sheets. Each coil and contact marked with the same K number belongs to one relay.

## Sheet 1 · Power and fans

![Power wiring for the heater MOSFET, cutoff relay, exhaust MOSFET and relay, and both fan tach inputs](wiring-power.svg)

[Open the full-size power and fan sheet](wiring-power.svg)

- **Q1 switches the heater return.** K1's normally open contact is in series with the heater's 12 V feed. TCO1 carries only K1 coil current. If TCO1 opens, K1 drops out even if Q1 is stuck on. Identify COM, NO and both coil terminals from the selected relay's datasheet. [XY-MOS markings](https://make.epfl.ch/storage/media/1426/Module_D4184.pdf)
- **Q2 drives K2 to switch the exhaust fan.** Connect GPIO26 to Q2 TRIG. Q2 runs from `CTRL_12V` and switches the K2 coil. Connect D2 across the coil with its cathode at coil positive. Connect K2 COM to `FANS_5V` and K2 NO to M2 pin 2. Connect M2 pin 1 directly to common GND so its tach has a ground reference. For a two-pole relay, use one pole and leave the other unconnected. [Omron G5V-2-H1 terminal layout](https://omronfs.omron.com/en_US/ecb/products/pdf/en-g5v_2.pdf#page=3)
- **F2 protects both 5 V fan feeds.** Connect M1 pin 2 directly to the fused fan supply so circulation runs whenever 5 V is available. M1 pin 3 goes to GPIO27 and M2 pin 3 goes to GPIO19. Each tach has a separate 10 kΩ pull-up to 3.3 V. [Noctua pinout](https://www.noctua.at/en/products/nf-a6x15-5v/specifications)

Put the recessed XT30 contacts on the 12 V supply lead and verify polarity at J1 with a meter. Fit F1 close to the inlet and keep the fuses outside the heated chamber. Use a common ground distribution point for heater and fan returns. Route the heater current through appropriately rated wire and terminals. Confirm active-high triggering of Q1 and Q2 at 3.3 V and verify that both stay off at reset. Set the buck to 5.0 V before plugging in either fan.

## Sheet 2 · ESP32 and peripherals

![ESP32 header connections for both fan tach inputs, heater and exhaust controls, SHT30, and the SPI TFT with EC11](wiring-control.svg)

[Open the full-size ESP32 sheet](wiring-control.svg)

Use the 38-pin ESP32-WROOM-32D DevKitC-style board. Match the header's printed GPIO labels. For USB bench power, disconnect the buck's 5 V feed to the DevKit and keep signal ground common. The SHT30 uses 3.3 V and the existing `sht3xd` driver at 0x44. [ESPHome SHT3x integration](https://esphome.io/components/sensor/sht3xd/)

The drawing follows the 12-pin header on the **2.4-inch ST7789 + EC11 V1.2** board. On that header, **SCL and SDA are SPI clock and data**. The SHT30's I²C clock and data use separate GPIOs. The encoder's PUSH is the front-panel click input.

Use 3.3 V at VCC. Leave K0 unused. Start with BLK open for the board's default backlight behavior. If the backlight stays dark, verify BLK's circuit before wiring it. [ESPHome TFT backlight notes](https://esphome.io/components/display/mipi_spi/#lcd-backlights)

With the heater disconnected, verify that M2 stops and its RPM falls to zero between purges. Check airflow direction with both fans mounted. Exercise each tach fault and the independent thermal cutoff separately.

## Commissioning the heater

- Keep the hot PTC surface and its radiant heat away from the tote, printed supports, spool, fan, and ordinary wire. Use a metal mount and guard with a cool-side circulation fan blowing toward the element.
- Measure current from a cold start with the correct supply, airflow, and enclosure assembled. Check each fuse against the wire size, steady current, cold-start pulse, and holder rating. Confirm the brick does not drop out or sag enough to reset the controller.
- Establish the normal and maximum allowable temperature at the independent limit's mounting point. Use a temperature-rated probe and select the cutoff trip point and installation method from the component data. Account for temperature rise after power cuts. Exposed cutoff bodies and leads require the insulation specified by their manufacturer.
- Verify the independent cut with an indicator load before connecting the heater. Command Q1 on and open the TCO1 circuit. Confirm the load loses power while Q1 is still commanded on. Verify the cutoff's thermal response and interruption of the actual diode-suppressed coil circuit using the manufacturer's test guidance. Fit a fresh cutoff of the same spec after a one-shot test.
- With the same indicator load, verify that losing the circulation tach, the exhaust tach during a purge, or the SHT30 drops the heater command. Confirm power restoration or reset leaves the heater off until you start a new cycle locally.
- Supervise commissioning runs. With the enclosure assembled, check cold-start current and measure temperatures at the spool position, around the heater and mount, at the independent limit, and near the surrounding materials. Verify the independent limit location and trip point against fault conditions such as lost airflow using a controlled test setup.

## Technical references

- [Independent temperature limit and contactor](https://www.watlow.com/-/media/documents/user-manuals/series-c-users-manual-rev-f.ashx#page=11)
- [Thermal cutoff DC ratings, testing and installation](https://www.sensience.com/wp-content/uploads/2025/01/Thermal-Fuse-Application-Notes.pdf#page=9)
- [Noctua tachometer and PWM wiring](https://www.noctua.at/en/support/faqs/microcontroller-guide-pwm-setup-and-rpm-monitoring)
- [Noctua NF-A6x15 5V pinout](https://www.noctua.at/en/products/nf-a6x15-5v/specifications)
- [ESP32 DevKitC headers and power inputs](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-devkitc/user_guide.html)
- [DC blade fuse ratings and time-current curves](https://www.littelfuse.com/assetdocs/littelfuse-datasheet-287-atof?assetguid=43DCDCE8-8CA2-426F-8998-7E566F048D40)
