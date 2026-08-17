# Hardware documentation

## Design assets

`hardware/pcb/PCB_V1/` preserves the first controller-board revision. `hardware/pcb/PCB_V2/` contains the later revision, including KiCad sources, BOMs, and production exports. `hardware/cad/Fusion_360/` holds the related mechanical and CAD assets.

Record the exact PCB revision and fabrication outputs used for each measurement campaign. Do not mix a BOM or Gerber set from one revision with source files from another.

## Functional roles

The controller selects pneumatic channels through electrically actuated valves, operates or enables the pump as required by the wiring design, and coordinates the sampling sequence. The gas analyser is downstream of the selected chamber line and provides the measurement result.

The MCP23017 I/O expander is used for output control. The present prototype tests eight outputs, but the hardware documentation and chamber map must define the actual output-to-actuator assignment before operation.

## Pre-operation checklist

1. Confirm the PCB revision, board voltage, and connector pinout.
2. Verify each selector valve's channel, normally-open/normally-closed state, voltage, and current requirement.
3. Check pump direction, flow range, and analyser inlet requirements.
4. Leak-test each chamber line and label it with its chamber ID.
5. Create or update `chamber-map.csv` and `hardware-config.md` for the campaign.
6. Test that startup and error states de-energise actuators or reach the documented safe configuration.

Fabrication files are implementation artefacts, not evidence that a particular assembled board passed electrical testing. Store assembly and test records with the campaign metadata.
