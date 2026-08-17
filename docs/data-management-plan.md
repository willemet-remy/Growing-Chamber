# Data-management plan

## Scope and principles

This plan covers air-sampling events from growing chambers and the gas-analyser results associated with them. It keeps raw data immutable, makes every derived value reproducible, and connects each observation to the chamber, hardware configuration, and calibration used.

## Directory convention

Use one stable campaign identifier, such as `2026-08-chamber-test-01`, across all files for the same experiment.

```text
data/
  raw/<campaign-id>/              Original analyser exports; never overwrite
  processed/<campaign-id>/        Cleaned tables, calculations, and QC outputs
  metadata/<campaign-id>/         Run logs, chamber map, calibration, and README
```

Use ISO 8601 timestamps in UTC and the filename format `<campaign-id>_<YYYYMMDDTHHMMSSZ>_<source>_<version>.<ext>`. For example: `2026-08-chamber-test-01_20260817T093000Z_analyser_raw.csv`.

## Required records

Maintain the following files for every campaign.

| File | Location | Minimum contents |
| --- | --- | --- |
| `run-log.csv` | `metadata/<campaign-id>/` | timestamp, run ID, selected chamber, valve output, pump state, flush time, acquisition window, operator, event/error |
| `chamber-map.csv` | `metadata/<campaign-id>/` | chamber ID, physical location, tubing line, selector output, treatment, plant/crop context |
| `hardware-config.md` | `metadata/<campaign-id>/` | PCB revision, firmware commit/version, controller, valve and pump models, analyser model, tubing configuration |
| `calibration.csv` | `metadata/<campaign-id>/` | timestamp, standard/reference ID, expected value, observed value, calibration result, operator |
| raw analyser export | `raw/<campaign-id>/` | unmodified instrument output and its native units |

At minimum, each merged measurement record must contain `timestamp_utc`, `campaign_id`, `run_id`, `chamber_id`, `valve_channel`, `pump_state`, `flush_duration_s`, `measurement_duration_s`, `analyser_value`, `analyser_unit`, `calibration_id`, and `qc_flag`.

## Processing and quality control

Keep data processing scripts and their version identifiers with the software. Derived tables must retain the raw-file name and row/time reference used as input. Do not replace a processed file in place: write a new version and document the reason for the change.

Flag, rather than silently remove, readings affected by insufficient flushing, valve/pump errors, analyser communication loss, failed calibration, or missing chamber metadata. A quality-control summary should state how many records were accepted, flagged, and excluded.

## Retention, backup, and access

Back up raw data to an institutional location at the end of each acquisition day and verify that the copy opens correctly. Keep raw files, metadata, and final processed data together for the project retention period. Restrict write access to the acquisition and data-management team; retain read-only copies for analysis. Credentials, private certificates, and personal identifiers must not be stored with measurement data or committed to version control.
