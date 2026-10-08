#ifndef CYCLE_ENGINE_H
#define CYCLE_ENGINE_H

#include <Arduino.h>
#include <Preferences.h>
#include "valve_controller.h"
#include "config.h"

enum CycleState {
    STATE_IDLE = 0,
    STATE_FLUSH,
    STATE_SAMPLE,
    STATE_REST,
    STATE_PAUSED,
    STATE_MANUAL
};

struct CycleConfig {
    uint8_t  flushChannel;          // Channel designated as Flush/Control (1..12)
    uint16_t activeChambersMask;    // Bitmask for enabled chambers (bit 0 = ch 1, ..., bit 11 = ch 12)
    uint32_t flushDurationS;        // Flush duration in seconds
    uint32_t sampleDurationS;       // Sample duration in seconds
    uint32_t restDurationS;         // Rest duration between rounds in seconds
    uint32_t maxCycles;             // Total rounds to execute (0 = infinite)
};

class CycleEngine {
public:
    CycleEngine();

    void begin();
    void update(); // Call frequently in loop()

    // Control actions
    bool start();
    bool pause();
    bool resume();
    void stop();
    bool manualOpenValve(uint8_t channel);
    void manualCloseValves();

    // Configuration
    void setConfig(const CycleConfig& cfg);
    CycleConfig getConfig() const;
    void loadFromNVS();
    void saveToNVS();

    // Query status
    CycleState getState() const;
    const char* getStateName() const;
    uint8_t getCurrentChamberChannel() const;
    uint8_t getCurrentChamberNumber() const;
    uint8_t getTotalActiveChambers() const;
    uint32_t getRemainingSeconds() const;
    uint32_t getElapsedPhaseSeconds() const;
    uint32_t getCycleCount() const;
    uint32_t getTotalRunSeconds() const;

    // Helper to check if a channel is enabled as a chamber
    bool isChamberEnabled(uint8_t channel) const;

private:
    CycleConfig _config;
    CycleState  _state;
    CycleState  _pausedState;

    uint8_t  _activeChambers[TOTAL_VALVE_CHANNELS];
    uint8_t  _totalActiveChambers;
    uint8_t  _chamberIndex;       // Index into _activeChambers array

    uint32_t _phaseStartTimeMs;
    uint32_t _phaseDurationMs;
    uint32_t _remainingPausedMs;
    uint32_t _cycleCount;
    uint32_t _totalRunStartTimeMs;

    Preferences _prefs;

    void rebuildActiveChamberList();
    void enterFlushPhase();
    void enterSamplePhase();
    void enterRestPhase();
};

extern CycleEngine engine;

#endif // CYCLE_ENGINE_H
