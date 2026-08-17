# Software roadmap

## Current state

The PlatformIO project is a hardware-control prototype. Its active `main.cpp` initializes an MCP23017 I/O expander and switches the first eight outputs on and off. Wi-Fi, web-interface, Blynk, and serial helper modules are present but are not yet part of the measurement sequence. The `software/server/` area is reserved for future analyser ingestion and data services.

## Required measurement workflow

Implement a deterministic state machine:

```text
safe idle -> select chamber -> start pump -> flush line -> acquire analyser data
          -> validate/log event -> stop or switch -> next scheduled chamber
```

Each transition must write a timestamped event containing the run ID, chamber ID, valve output, pump state, and error code if applicable.

## Implementation priorities

1. Define a version-controlled chamber/output configuration and validate it at startup.
2. Implement valve and pump abstractions with a documented safe default state and interlocks.
3. Add configurable flush and acquisition durations, with a scheduler for all chambers and reference lines.
4. Integrate the gas analyser through its supported interface, or implement a file-ingestion service that links analyser timestamps to controller events.
5. Write append-only run logs in the schema described in the data-management plan.
6. Add recovery behaviour for reboot, I2C failure, analyser loss, and interrupted sampling.
7. Add unit tests for channel selection, timing, event formatting, and error transitions; perform a dry-run validation before live measurements.

## Configuration and secrets

Keep Wi-Fi, Blynk, and service credentials out of committed source. Use ignored local configuration files and commit only redacted example files that document the required variable names. Rotate any credentials that have previously been committed before sharing the repository.
