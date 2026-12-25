# Filament drybox with ESPHome

An ESP32 controller for Werner Riemann's heated and ventilated filament drybox. This version uses a 12 V PTC heater, a 5 V circulation fan with RPM feedback, and a separate 12 V exhaust fan. The original Arduino Nano sketch is in the repository root. Its build instructions are in the [upstream README](https://github.com/werner-rh/drybox-control/blob/5b30de962ea5db1f7ae26eb56a1da5e9c876f51b/README.md).

- [Materials and quantities](docs/BOM.md)
- [Electrical schematic and fan comparison](docs/schematic.md)
- [Wiring diagrams, pin map, and heater protection](docs/wiring.md)
- [ESPHome configuration](esphome/filament-drybox.yaml)

## Operation

Use the encoder to select temperature, duration, or start. Click to edit a setting and click again to exit editing. Click during a cycle to stop it. A click acknowledges a recovered fault. Starting another cycle requires a separate click.

The defaults are 45 °C and six hours, including warm-up. Finishing an edit saves the target and duration for the next cycle. The exhaust runs for 20 seconds every five minutes, independently of the heater. It also runs for 30 seconds after a completed or stopped cycle. The circulation fan runs whenever the dryer has power.

The heater starts only with a fresh temperature measurement and valid fan RPM. It is switched off on sensor loss, fan failure, a 60 °C chamber reading, or less than 0.5 °C of progress over ten minutes of continuous heating. A physical temperature limit and relay interrupt the heater supply independently of the ESP32 and MOSFET.

Home Assistant receives read-only temperature, humidity, RPM, target, remaining time, output commands, and fault status through the native ESPHome API. The encoder, timer, and heater control run locally. A restart or firmware update ends the cycle.

## Flash and test

1. Leave the heater physically disconnected. Use a data-capable USB cable or the regulated 5 V rail to power the DevKit, one source at a time.
2. Copy `esphome/secrets.example.yaml` to `esphome/secrets.yaml`. Enter your Wi-Fi credentials and a device-specific key for the encrypted API and OTA updates. The file is ignored by Git.
3. With ESPHome 2026.12.1 or later, run the default bench build from the repository root.

   ```sh
   esphome run esphome/filament-drybox.yaml
   ```

4. Check the sensor readings, LCD, encoder direction, fan tachometer, and exhaust. Start a bench cycle and unplug the SHT31 or interrupt the fan tach signal separately. In each case the cycle should end with a fault.
5. Wire and verify the hardware limit with an indicator load. With the real heater still disconnected, the heat-enabled build can then exercise the MOSFET and relay using that load. Confirm the output is off through power-up, reset, and stop. Verify that opening the temperature limit removes heater output even while the controller commands heat.

   ```sh
   esphome -s heater_enabled true run esphome/filament-drybox.yaml
   ```

6. Complete the [thermal and electrical checks](docs/wiring.md#commissioning-the-heater) before connecting the heater for a supervised test.

## Software checks

The controller rules can be exercised on a desktop with a C++17 compiler.

```sh
c++ -std=c++17 -Wall -Wextra -Werror -Iesphome tests/drybox_cycle_test.cpp -o /tmp/drybox-cycle-test
/tmp/drybox-cycle-test
```
