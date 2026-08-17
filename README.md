# Growing Chamber Gas-Exchange Automation

This repository supports the development of an automated sampling system for plant-growing chambers. Its purpose is to route air from one selected chamber to a gas analyser, while a pump provides the required sample flow. The project combines the valve-control hardware, controller firmware, mechanical/CAD designs, and the documentation needed to produce traceable measurement data.

![PCB version 2](assets/images/pcb-v2.png)

## Measurement concept

Each growing chamber has a sampling line connected to a gas-selector valve. For a measurement, the controller selects one chamber, starts the pump, waits for the tubing and analyser to flush, then records the analyser result together with the chamber identity and the switching event. The sequence is repeated according to a configurable schedule. A reference or ambient-air line can be handled in the same way when included in the plumbing.

```text
Growing chamber -> selector valve -> pump -> gas analyser -> raw analyser export
                                      ^
                                      |
                              controller / firmware log
```

The selector state, timing, pump status, analyser readings, and calibration context must remain linked in the final dataset. See [the data-management plan](docs/data-management-plan.md) for the required records and file-naming convention.

## Repository layout

```text
assets/images/              Project images used by the documentation
data/
  raw/                      Immutable analyser exports, organised by campaign
  processed/                Derived and quality-controlled datasets
  metadata/                 Data dictionaries, chamber maps, and run metadata
docs/                       System, hardware, software, and data documentation
hardware/
  cad/Fusion_360/           Mechanical and CAD models
  pcb/PCB_V1/               First PCB revision and fabrication outputs
  pcb/PCB_V2/               Current PCB revision and fabrication outputs
software/
  server/                   Reserved for analyser/data-acquisition services
pio_project/                Current PlatformIO firmware project (to become software/firmware)
arduino-esp32/              Upstream Arduino-ESP32 source snapshot
```

The `pio_project` directory remains at the repository root for the moment because it is open and locked by a local PlatformIO/VS Code process. Once it is closed, move it to `software/firmware/`; no source-code changes are required for that relocation.

## Hardware

The controller is designed around an Arduino Nano ESP32 (with an AVR Nano configuration also retained for earlier tests) and an MCP23017 I/O expander. The current firmware test cycles eight expander outputs, which provides the basis for controlling selector-valve channels and related actuators.

The PCB sources, fabrication exports, BOMs, and 3D models are separated from the software so that a measurement campaign can record the exact hardware revision used. Consult [hardware documentation](docs/hardware.md) before manufacturing or wiring a board.

## Software status

The firmware is an early hardware-control prototype, not a completed acquisition system. It currently initializes the MCP23017 and exercises its outputs. The repository contains starter modules for Wi-Fi, a local web interface, Blynk, and serial communication, but they are not yet integrated into the main measurement workflow.

Before measurements begin, the software needs a chamber-to-output map, a timed sampling state machine, pump/valve interlocks, analyser communication or file ingestion, durable event logging, and fault handling. The proposed implementation milestones are in [the software roadmap](docs/software-roadmap.md).

## Building the firmware

Install [PlatformIO](https://platformio.org/) and open `pio_project/`, or run:

```powershell
pio run -d pio_project -e nanoesp32
```

Select the environment that matches the connected controller. Review all pin assignments and valve electrical requirements before uploading firmware.

## Data management

Place received analyser files in `data/raw/<campaign-id>/` without editing them. Store transformations and quality-control outputs in `data/processed/<campaign-id>/`, and record the corresponding chamber map, hardware revision, calibration, and run log in `data/metadata/<campaign-id>/`.

Do not commit measurements, credentials, tokens, or private network certificates unless a project-specific access and retention decision has been made.

## Safety and operating boundaries

Validate the pneumatic routing, valve voltage/current ratings, pump direction, and gas-analyser flow requirements with the equipment documentation before energising the system. The controller must default to a safe state on startup, communication loss, or power recovery.

## Authors

- Remy Willemet - Remy.Willemet@ilvo.vlaanderen.be
- Rens Accou

## Status

Prototype under active development.
