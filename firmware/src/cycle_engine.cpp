#include "cycle_engine.h"

CycleEngine engine;

CycleEngine::CycleEngine()
    : _state(STATE_IDLE),
      _pausedState(STATE_IDLE),
      _totalActiveChambers(0),
      _chamberIndex(0),
      _phaseStartTimeMs(0),
      _phaseDurationMs(0),
      _remainingPausedMs(0),
      _cycleCount(0),
      _totalRunStartTimeMs(0) {
    // Defaults
    _config.flushChannel = DEFAULT_FLUSH_CHANNEL;
    _config.activeChambersMask = DEFAULT_ACTIVE_CHAMBERS_MASK;
    _config.flushDurationS = DEFAULT_FLUSH_DURATION_S;
    _config.sampleDurationS = DEFAULT_SAMPLE_DURATION_S;
    _config.restDurationS = DEFAULT_REST_DURATION_S;
    _config.maxCycles = DEFAULT_MAX_CYCLES;
}

void CycleEngine::begin() {
    loadFromNVS();
    rebuildActiveChamberList();
    valves.closeAllValves();
    _state = STATE_IDLE;
}

void CycleEngine::loadFromNVS() {
    _prefs.begin("chamber_cfg", true);
    _config.flushChannel = _prefs.getUChar("flush_ch", DEFAULT_FLUSH_CHANNEL);
    _config.activeChambersMask = _prefs.getUShort("active_mask", DEFAULT_ACTIVE_CHAMBERS_MASK);
    _config.flushDurationS = _prefs.getULong("flush_s", DEFAULT_FLUSH_DURATION_S);
    _config.sampleDurationS = _prefs.getULong("sample_s", DEFAULT_SAMPLE_DURATION_S);
    _config.restDurationS = _prefs.getULong("rest_s", DEFAULT_REST_DURATION_S);
    _config.maxCycles = _prefs.getULong("max_cycles", DEFAULT_MAX_CYCLES);
    _prefs.end();

    // Sanity checks
    if (_config.flushChannel < 1 || _config.flushChannel > TOTAL_VALVE_CHANNELS) {
        _config.flushChannel = DEFAULT_FLUSH_CHANNEL;
    }
    if (_config.flushDurationS == 0) _config.flushDurationS = 10;
    if (_config.sampleDurationS == 0) _config.sampleDurationS = 30;
}

void CycleEngine::saveToNVS() {
    _prefs.begin("chamber_cfg", false);
    _prefs.putUChar("flush_ch", _config.flushChannel);
    _prefs.putUShort("active_mask", _config.activeChambersMask);
    _prefs.putULong("flush_s", _config.flushDurationS);
    _prefs.putULong("sample_s", _config.sampleDurationS);
    _prefs.putULong("rest_s", _config.restDurationS);
    _prefs.putULong("max_cycles", _config.maxCycles);
    _prefs.end();
    Serial.println("[CycleEngine] Configuration saved to NVS.");
}

void CycleEngine::rebuildActiveChamberList() {
    _totalActiveChambers = 0;
    for (uint8_t i = 1; i <= TOTAL_VALVE_CHANNELS; i++) {
        // Must be checked in mask and NOT equal to flush channel
        if ((_config.activeChambersMask & (1 << (i - 1))) && (i != _config.flushChannel)) {
            _activeChambers[_totalActiveChambers++] = i;
        }
    }
    Serial.printf("[CycleEngine] Active chambers count: %d (Flush channel: %d)\n",
                  _totalActiveChambers, _config.flushChannel);
}

void CycleEngine::setConfig(const CycleConfig& cfg) {
    _config = cfg;
    rebuildActiveChamberList();
    saveToNVS();
}

CycleConfig CycleEngine::getConfig() const {
    return _config;
}

bool CycleEngine::isChamberEnabled(uint8_t channel) const {
    if (channel < 1 || channel > TOTAL_VALVE_CHANNELS) return false;
    if (channel == _config.flushChannel) return false;
    return (_config.activeChambersMask & (1 << (channel - 1))) != 0;
}

bool CycleEngine::start() {
    rebuildActiveChamberList();
    if (_totalActiveChambers == 0) {
        Serial.println("[CycleEngine] ERROR: No active chambers selected!");
        return false;
    }

    _cycleCount = 1;
    _chamberIndex = 0;
    _totalRunStartTimeMs = millis();
    enterFlushPhase();
    return true;
}

bool CycleEngine::pause() {
    if (_state != STATE_FLUSH && _state != STATE_SAMPLE && _state != STATE_REST) {
        return false;
    }

    uint32_t elapsed = millis() - _phaseStartTimeMs;
    if (elapsed < _phaseDurationMs) {
        _remainingPausedMs = _phaseDurationMs - elapsed;
    } else {
        _remainingPausedMs = 0;
    }

    _pausedState = _state;
    _state = STATE_PAUSED;
    valves.closeAllValves(); // Safety: close all valves while paused
    Serial.println("[CycleEngine] PAUSED. Valves closed.");
    return true;
}

bool CycleEngine::resume() {
    if (_state != STATE_PAUSED) return false;

    _state = _pausedState;
    _phaseDurationMs = _remainingPausedMs;
    _phaseStartTimeMs = millis();

    if (_state == STATE_FLUSH) {
        valves.openValve(_config.flushChannel);
    } else if (_state == STATE_SAMPLE) {
        valves.openValve(_activeChambers[_chamberIndex]);
    }

    Serial.printf("[CycleEngine] RESUMED into %s. Remaining: %lu ms\n",
                  getStateName(), (unsigned long)_phaseDurationMs);
    return true;
}

void CycleEngine::stop() {
    valves.closeAllValves();
    _state = STATE_IDLE;
    Serial.println("[CycleEngine] STOPPED. All valves closed.");
}

bool CycleEngine::manualOpenValve(uint8_t channel) {
    if (_state == STATE_FLUSH || _state == STATE_SAMPLE || _state == STATE_REST) {
        Serial.println("[CycleEngine] Cannot manually open valve while cycle is running. Stop cycle first.");
        return false;
    }
    _state = STATE_MANUAL;
    return valves.openValve(channel);
}

void CycleEngine::manualCloseValves() {
    valves.closeAllValves();
    _state = STATE_IDLE;
}

void CycleEngine::enterFlushPhase() {
    _state = STATE_FLUSH;
    _phaseDurationMs = _config.flushDurationS * 1000UL;
    _phaseStartTimeMs = millis();
    valves.openValve(_config.flushChannel);

    Serial.printf("[CycleEngine] >> PHASE: FLUSH (Valve %d) | Target next: Chamber %d (Valve %d) | Duration: %lus | Round %lu\n",
                  _config.flushChannel, _chamberIndex + 1, _activeChambers[_chamberIndex],
                  (unsigned long)_config.flushDurationS, (unsigned long)_cycleCount);
}

void CycleEngine::enterSamplePhase() {
    _state = STATE_SAMPLE;
    _phaseDurationMs = _config.sampleDurationS * 1000UL;
    _phaseStartTimeMs = millis();
    uint8_t currentChamberValve = _activeChambers[_chamberIndex];
    valves.openValve(currentChamberValve);

    Serial.printf("[CycleEngine] >> PHASE: SAMPLE | Chamber %d (Valve %d) | Duration: %lus | Round %lu\n",
                  _chamberIndex + 1, currentChamberValve,
                  (unsigned long)_config.sampleDurationS, (unsigned long)_cycleCount);
}

void CycleEngine::enterRestPhase() {
    _state = STATE_REST;
    _phaseDurationMs = _config.restDurationS * 1000UL;
    _phaseStartTimeMs = millis();
    valves.closeAllValves();

    Serial.printf("[CycleEngine] >> PHASE: REST | All valves closed | Rest time: %lus | Round %lu finished\n",
                  (unsigned long)_config.restDurationS, (unsigned long)_cycleCount);
}

void CycleEngine::update() {
    if (_state == STATE_IDLE || _state == STATE_PAUSED || _state == STATE_MANUAL) {
        return;
    }

    uint32_t now = millis();
    if (now - _phaseStartTimeMs >= _phaseDurationMs) {
        // Phase timer elapsed! Determine next phase
        if (_state == STATE_FLUSH) {
            // Flush complete -> Switch to sampling current chamber
            enterSamplePhase();
        } else if (_state == STATE_SAMPLE) {
            // Sampling current chamber complete
            _chamberIndex++;

            if (_chamberIndex < _totalActiveChambers) {
                // More chambers in this round -> Flush before the next chamber!
                enterFlushPhase();
            } else {
                // Completed all chambers in this round!
                Serial.printf("[CycleEngine] Round %lu complete!\n", (unsigned long)_cycleCount);

                if (_config.maxCycles > 0 && _cycleCount >= _config.maxCycles) {
                    Serial.println("[CycleEngine] Max cycles reached. Entering IDLE.");
                    stop();
                    return;
                }

                _cycleCount++;
                _chamberIndex = 0;

                if (_config.restDurationS > 0) {
                    enterRestPhase();
                } else {
                    // Continuous: start next round with flush immediately
                    enterFlushPhase();
                }
            }
        } else if (_state == STATE_REST) {
            // Rest phase complete -> Start next round with flush
            _chamberIndex = 0;
            enterFlushPhase();
        }
    }
}

CycleState CycleEngine::getState() const {
    return _state;
}

const char* CycleEngine::getStateName() const {
    switch (_state) {
        case STATE_IDLE:    return "IDLE";
        case STATE_FLUSH:   return "FLUSHING";
        case STATE_SAMPLE:  return "SAMPLING";
        case STATE_REST:    return "RESTING";
        case STATE_PAUSED:  return "PAUSED";
        case STATE_MANUAL:  return "MANUAL";
        default:            return "UNKNOWN";
    }
}

uint8_t CycleEngine::getCurrentChamberChannel() const {
    if (_state == STATE_SAMPLE && _chamberIndex < _totalActiveChambers) {
        return _activeChambers[_chamberIndex];
    }
    if (_state == STATE_FLUSH) {
        return _config.flushChannel;
    }
    return valves.getActiveValve();
}

uint8_t CycleEngine::getCurrentChamberNumber() const {
    if (_state == STATE_SAMPLE || _state == STATE_FLUSH) {
        return _chamberIndex + 1;
    }
    return 0;
}

uint8_t CycleEngine::getTotalActiveChambers() const {
    return _totalActiveChambers;
}

uint32_t CycleEngine::getRemainingSeconds() const {
    if (_state == STATE_IDLE || _state == STATE_MANUAL) return 0;
    if (_state == STATE_PAUSED) return _remainingPausedMs / 1000UL;

    uint32_t elapsed = millis() - _phaseStartTimeMs;
    if (elapsed >= _phaseDurationMs) return 0;
    return (_phaseDurationMs - elapsed) / 1000UL;
}

uint32_t CycleEngine::getElapsedPhaseSeconds() const {
    if (_state == STATE_IDLE || _state == STATE_MANUAL) return 0;
    return (millis() - _phaseStartTimeMs) / 1000UL;
}

uint32_t CycleEngine::getCycleCount() const {
    return _cycleCount;
}

uint32_t CycleEngine::getTotalRunSeconds() const {
    if (_state == STATE_IDLE) return 0;
    return (millis() - _totalRunStartTimeMs) / 1000UL;
}
