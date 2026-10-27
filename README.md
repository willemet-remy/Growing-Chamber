# Growing chamber gas sampling system

This project automates the selection of gas lines from several plant chambers so they can be sampled by one shared gas analyser. An ESP32 controls a solenoid valve manifold through the SENSE PCB V2.0.

The controller switches the gas path and records when each line is selected. The analyser and sampling pump are separate parts of the setup; this project does not read analyser measurements.

![Assembled system with the PCB and valve manifold](assets/images/hardware-assembly-overview.jpeg)

*The assembled setup: SENSE PCB V2.0 connected to an SMC VV100 valve manifold.*

## How it works

Each chamber and the reference or flush line connects to its own valve on the manifold. The manifold joins those lines at a common outlet leading to the sampling pump and analyser. Opening one valve at a time selects which line the pump draws from.

The ESP32 talks to an MCP23017 I/O expander on the PCB over I²C. The expander controls a MOSFET driver for each valve. The board has 12 outputs; in the pictured setup, stations 1–4 are blanked, station 5 is the flush/reference line, and stations 6–12 serve seven chambers.

A sampling round follows this sequence:

```text
Flush/reference line → Chamber 1 → Flush/reference line → Chamber 2 → …
```

The controller holds each line open for a configured time. Flushing between chambers helps clear gas left in the shared manifold, tubing, and analyser cell before the next chamber is sampled. After the enabled chambers have been visited, the controller can pause for a configured rest period or begin another round.

The flush line needs to be connected to a suitable gas source for your experiment, such as ambient air, zero gas, or a reference gas. The right source and flush duration depend on your plumbing and measurement protocol.

## What’s in this repository

- `hardware/pcb/PCB_V2/` — KiCad schematic and board files, bill of materials, and fabrication outputs for SENSE PCB V2.0.
- `hardware/pcb/PCB_V1/` — earlier board revision.
- `hardware/cad/` — mechanical CAD files.
- `firmware/` — ESP32 firmware, including the cycle controller, web dashboard, and serial commands.
- `software/pc_app/` — Python desktop GUI and command-line client for controlling the firmware and logging valve events.
- `docs/` — hardware, software, and gas sampling notes.
- `assets/images/` — project photos and PCB views.

![SENSE PCB V2.0](assets/images/pcb-v2.png)

*PCB V2.0 rendering.*

## Hardware at a glance

- Arduino Nano ESP32 is the configured default controller; PlatformIO environments for ESP32-S3 and ESP32 DevKit boards are also included.
- MCP23017 I²C expander, with address selected by the board’s DIP switch.
- Twelve low-side MOSFET valve drivers with flyback diodes and channel indicator LEDs.
- 24 V DC supply for the solenoid coils, connected separately from the controller’s 3.3 V logic supply.
- Current manifold arrangement: channels 1–4 unused, channel 5 flush/reference, channels 6–12 chambers 1–7.

See [Hardware documentation](docs/hardware.md) for the connector pinout, channel mapping, and wiring details. The [gas sampling guide](docs/gas-sampling-guide.md) covers the plumbing concept and timing considerations.

## Getting started

### Build and upload the firmware

Install [PlatformIO](https://platformio.org/) and connect the ESP32 over USB. From the repository root, run:

```sh
pio run -d firmware -e nanoesp32
pio run -d firmware -e nanoesp32 --target upload
```

For another supported board, replace `nanoesp32` with the appropriate environment from `firmware/platformio.ini`.

### Connect to the controller

The firmware starts a Wi-Fi access point named `GrowingChamber-Valves`. Connect to it and open [http://192.168.4.1/](http://192.168.4.1/) in a browser to view the dashboard. The default access point is open; change the firmware configuration if that does not suit your lab.

The dashboard lets you configure the flush channel, enabled chamber channels, and phase durations, then start, pause, resume, or stop a cycle. Configuration is stored on the ESP32 between restarts. The firmware also accepts commands over USB serial.

### Optional: desktop app

The Python app can control the ESP32 over USB serial or Wi-Fi and save valve event logs. To install and launch the GUI:

```sh
cd software/pc_app
pip install -r requirements.txt
python gui_app.py
```

See the [software guide](docs/software-guide.md) for connection details and command examples.

## Notes before using the design

This repository contains design files and example firmware, not a turnkey measurement system. You will need a compatible valve manifold, tubing, pump, analyser, power supplies, and a sampling protocol suited to your experiment. Check the board files and component ratings against the valves and supply you plan to use before assembling the hardware.

The firmware’s default mapping and cycle settings are in [config.h](firmware/include/config.h). Defaults use channel 5 for flushing and channels 6–12 for chambers, with 60 seconds of flushing and 180 seconds of sampling per chamber. These are starting values; set durations based on your system’s flow rate, internal volume, and analyser response.

## License

The hardware design and software have separate licenses. Hardware files are licensed under CERN-OHL-P v2; firmware and software are dedicated to the public domain under CC0 1.0. See [LICENSE](LICENSE) for the license texts.
