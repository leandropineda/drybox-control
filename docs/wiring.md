# Wiring and schematics

The two sheets use the terminal names printed on each module. A filled dot marks a junction. Matching net labels connect across sheets. Each pair of coil and contact symbols with the same K number belongs to one relay.

## Sheet 1 · Power and fans

![Power wiring with the heater cutoff, both MOSFET modules, both relay coils and contacts, and both fan tach connections](wiring-power.svg)

[Open the full-size power and fan sheet](wiring-power.svg)

- **Q1 and K1 control the heater.** Q1 switches the heater return. The normally closed TCO1 carries K1 coil current. If TCO1 opens, K1 opens the heater's 12 V feed independently of the ESP32.
- **Q2 drives K2 for the exhaust.** The spare XY-MOS-style board switches the 12 V relay coil on its low side. K2 COM receives fused 5 V and K2 NO feeds M2 pin 2. Wire M2 pin 1 straight to GND so its tach stays referenced to the ESP32. Use the relay datasheet to identify the coil, COM and NO terminals. [XY-MOS markings](https://make.epfl.ch/storage/media/1426/Module_D4184.pdf) · [Example 12 V relay datasheet](https://omronfs.omron.com/en_US/ecb/products/pdf/en-g5v_1.pdf)
- **Use the regulated 5 V rail for both fans.** M1 pin 3 goes to GPIO27 via the M1_TACH net. M2 pin 3 goes to GPIO19 via the M2_TACH net. Each has its own 10 kΩ pull-up to 3.3 V. [Noctua pinout](https://www.noctua.at/en/products/nf-a6x15-5v/specifications)

Put the recessed XT30 contacts on the 12 V supply lead and verify polarity at J1 with a meter. Fit F1 close to the inlet and keep the fuses outside the heated chamber. Use a common ground distribution point for heater and fan returns. Check the XY-MOS terminal markings, confirm active-high triggering at 3.3 V and verify that each output stays off at reset. Set the buck to 5.0 V before plugging in either fan.

## Sheet 2 · ESP32 and peripherals

![ESP32 header connections for both fan tach inputs, MOSFET commands, SHT30, and the SPI TFT with EC11](wiring-control.svg)

[Open the full-size ESP32 sheet](wiring-control.svg)

Use the 38-pin ESP32-WROOM-32D DevKitC-style board. Match the header's printed GPIO labels. For USB bench power, disconnect the buck's 5 V feed to the DevKit and keep signal ground common. The SHT30 uses 3.3 V and the existing `sht3xd` driver at 0x44. [ESPHome SHT3x integration](https://esphome.io/components/sensor/sht3xd/)

The drawing follows the 12-pin header on the **2.4-inch ST7789 + EC11 V1.2** board. On that header, **SCL and SDA are SPI clock and data**. The SHT30's I²C clock and data use separate GPIOs. The encoder's PUSH is the front-panel click input.

Use 3.3 V at VCC. Leave K0 unused. Start with BLK open for the board's default backlight behavior. If the backlight stays dark, verify BLK's circuit before wiring it. [ESPHome TFT backlight notes](https://esphome.io/components/display/mipi_spi/#lcd-backlights)

With the heater disconnected, verify that M2 stops and its RPM falls to zero between purges. Check airflow direction with both fans mounted. Exercise each tach fault and the independent thermal cutoff separately.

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
