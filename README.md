# Filament drybox with ESPHome

An ESP32 controller for Werner Riemann's heated and ventilated filament drybox. This version uses a 12 V PTC heater and two 3-pin 5 V Noctua fans with separate RPM feedback. The original Arduino Nano sketch is in the repository root. Its build instructions are in the [upstream README](https://github.com/werner-rh/drybox-control/blob/5b30de962ea5db1f7ae26eb56a1da5e9c876f51b/README.md).

- [Materials and quantities](docs/BOM.md)
- [Wiring and schematics](docs/wiring.md)
- [ESPHome configuration for the SPI TFT and EC11](esphome/filament-drybox-tft.yaml)

## Operation

Use the encoder to select temperature, duration, or start. Click to edit a setting and click again to exit editing. Click during a cycle to stop it. A click acknowledges a recovered fault. Starting another cycle requires a separate click.

The defaults are 45 °C and six hours, including warm-up. Finishing an edit saves the target and duration for the next cycle. The circulation fan runs whenever the dryer has power. The exhaust runs for 20 seconds at startup and every five minutes during drying. After a completed or stopped cycle, it runs for 30 seconds.

The heater waits for a fresh chamber reading and valid circulation RPM. Heat also pauses at the start of each exhaust run until the fan has spun up for five seconds and passed its RPM check. Loss of circulation RPM during drying, or loss of exhaust RPM while running after spin-up, ends the cycle and latches a fault. An exhaust failure during cooldown also latches a fault. A 60 °C chamber reading, sensor loss, or lack of heating progress also stops the heater. The thermal cutoff and normally open power relay can interrupt heater power independently of the controller.

Home Assistant receives read-only chamber temperature, humidity, circulation RPM, exhaust RPM, target, remaining time, output commands, and fault status through the native ESPHome API. Exhaust RPM should fall to zero between runs. The encoder, timer, and heater control run locally. A restart or firmware update ends the cycle.

## Flash and test

1. Leave the heater physically disconnected. Use a data-capable USB cable or the regulated 5 V rail to power the DevKit, one source at a time.
2. Copy `esphome/secrets.example.yaml` to `esphome/secrets.yaml`. Enter your Wi-Fi credentials and a device-specific key for the encrypted API and OTA updates. The file is ignored by Git.
3. With ESPHome 2026.12.1 or later, run the 2.4-inch ST7789 bench build from the repository root. The heater is disabled by default.

   ```sh
   esphome run esphome/filament-drybox-tft.yaml
   ```

4. Check the SHT30 readings, display, encoder direction, and both RPM readings. Start a bench cycle and confirm the exhaust starts immediately and its RPM drops to zero after the purge. Test the SHT30 and each tach separately. Interrupt the exhaust tach during a purge or before starting a cycle. Each failed input should end the cycle and display its fault.
5. Wire the hardware limit and use an indicator load in place of the heater. Use the heat-enabled build to verify that the MOSFET output stays off through power-up, reset, and stop. Check that heat pauses at each exhaust startup and that opening the temperature limit removes heater output while the controller still commands heat.

   ```sh
   esphome -s heater_enabled true run esphome/filament-drybox-tft.yaml
   ```

6. Run the [thermal and electrical commissioning checks](docs/wiring.md#commissioning-the-heater) under supervision. The acceptable enclosure temperatures, the cutoff selection and its trip response all depend on the assembled unit.

For the original 16×2 PCF8574 display and separate encoder, use the [character LCD configuration](esphome/filament-drybox.yaml).

## Software checks

The controller rules can be exercised on a desktop with a C++17 compiler.

```sh
c++ -std=c++17 -Wall -Wextra -Werror -Iesphome tests/drybox_cycle_test.cpp -o /tmp/drybox-cycle-test
/tmp/drybox-cycle-test
```
