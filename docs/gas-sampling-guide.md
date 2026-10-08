# Gas Sampling Automation & Measurement Workflow

## Concept & Pneumatic Architecture

In plant physiology and greenhouse phenotyping research, multi-chamber gas exchange measurements quantify carbon assimilation (\(\text{CO}_2\) uptake) and transpiration (\(\text{H}_2\text{O}\) vapor release). High-precision gas analyzers (e.g., infrared gas analyzers (IRGA), cavity ring-down spectrometers (CRDS)) are significant capital investments; therefore, an automated multi-valve manifold switches gas lines sequentially from multiple growing chambers into a single shared analyzer.

```text
+-------------------+      +-------------------------------------------+
| Growing Chamber 1 | ---> | Station 6 (Valve 6)                       |
+-------------------+      |                                           |
+-------------------+      |                                           |
| Growing Chamber 2 | ---> | Station 7 (Valve 7)                       |
+-------------------+      |                                           |
         ...               |                    SMC VV100 MANIFOLD     | ===> Common Sample Line
+-------------------+      |                                           |      |
| Growing Chamber 7 | ---> | Station 12 (Valve 12)                     |      v
+-------------------+      |                                           |    +----------------+
+-------------------+      |                                           |    | Sampling Pump  |
| Reference / Flush | ---> | Station 5 (Valve 5 - Flush/Zero Line)    |    +----------------+
+-------------------+      +-------------------------------------------+      |
                                                                              v
                                                                    +--------------------+
                                                                    |    Gas Analyser    |
                                                                    | (CO2 / H2O / N2O)  |
                                                                    +--------------------+
```

---

## Sampling Sequence & Flush Strategy

### Why Flush Between Every Chamber?
When switching from Chamber \(A\) to Chamber \(B\):
1. **Dead Volume Purge**: The common manifold volume, tubing run, filter, and analyzer optical measurement cell retain gas from Chamber \(A\).
2. **Eliminating Memory Effects**: Plant chambers can exhibit widely divergent gas concentrations (e.g., light vs. dark phases, high vs. low biomass). If gas from Chamber \(B\) is introduced immediately after Chamber \(A\) without flushing, the analyzer takes several minutes to stabilize and will report skewed readings.
3. **Reference / Baseline Calibration**: Drawing ambient air, scrubbed zero gas, or certified span gas through the Flush valve between each measurement establishes an immutable baseline and allows detection of analyzer drift.

### The Standard Deterministic Cycle

The sampling state machine executes in the following sequence:

```text
[START ROUND]
    │
    ▼
┌────────────────────────────────────────────────────────┐
│ Phase 1: FLUSH (Valve 5 OPEN for T_flush seconds)      │  ---> Purges dead volume & establishes baseline
└────────────────────────────────────────────────────────┘
    │
    ▼
┌────────────────────────────────────────────────────────┐
│ Phase 2: SAMPLE CH 1 (Valve 6 OPEN for T_sample sec)   │  ---> Gas Analyser acquires Chamber 1 data
└────────────────────────────────────────────────────────┘
    │
    ▼
┌────────────────────────────────────────────────────────┐
│ Phase 3: FLUSH (Valve 5 OPEN for T_flush seconds)      │  ---> Cleans line & purges Chamber 1 residual gas
└────────────────────────────────────────────────────────┘
    │
    ▼
┌────────────────────────────────────────────────────────┐
│ Phase 4: SAMPLE CH 2 (Valve 7 OPEN for T_sample sec)   │  ---> Gas Analyser acquires Chamber 2 data
└────────────────────────────────────────────────────────┘
    │
    ▼
   ... (repeats for all enabled chambers)
    │
    ▼
┌────────────────────────────────────────────────────────┐
│ Phase 5: REST / INTER-ROUND DELAY (T_rest seconds)     │  ---> All valves closed; standby before next round
└────────────────────────────────────────────────────────┘
    │
    ▼
[REPEAT ROUND]
```

---

## Timing Parameters Guidelines

| Parameter | Recommended Range | Determination Criteria |
| :--- | :--- | :--- |
| **Flush Duration (\(T_{\text{flush}}\))** | 30 – 90 seconds | \(T_{\text{flush}} \ge 3 \times \frac{V_{\text{tubing}} + V_{\text{cell}}}{\text{Flow Rate}}\). Ensure at least 3 volume exchanges. |
| **Sample Duration (\(T_{\text{sample}}\))** | 120 – 300 seconds | Must include **Settling Time** (typically 30–60s) + **Measurement Plateau** (60–120s for averaging). |
| **Rest Interval (\(T_{\text{rest}}\))** | 0 – 3600 seconds | Set to `0` for continuous back-to-back cycling, or set an interval to synchronize with diurnal or experimental intervals. |

---

## Synchronizing with Analyzer Data

To achieve traceable scientific measurements:
1. **Clock Synchronization**: Ensure the PC running the companion logger and the Gas Analyzer PC synchronize with a shared NTP time server.
2. **Controller Event Logs**: The controller logs every valve transition with timestamp:
   ```csv
   Timestamp_ISO,State,Active_Valve,Chamber_Num,Total_Chambers,Round_Num,Remaining_Sec,Elapsed_Sec
   2026-10-08T14:30:00.124,FLUSHING,5,1,7,1,60,0
   2026-10-08T14:31:00.231,SAMPLING,6,1,7,1,180,0
   2026-10-08T14:34:00.345,FLUSHING,5,2,7,1,60,0
   ```
3. **Data Merging**: In post-processing (e.g., Python / R scripts in `data/processed/`), match analyzer measurement timestamps to the time interval where `State == "SAMPLING"` and discard the first \(N\) seconds of each interval to eliminate pneumatic transient mixing.
