#include "PerceptionFlagSystem.h"
#include <vector>
#include <string>

std::vector<PerceptionFlag> PerceptionFlagSystem::GetPerceptionFlags(const GameState& state) {
    return DeterminePerceptionFlags(state.insight);
}

bool PerceptionFlagSystem::HasPerceptionFlag(const GameState& state, PerceptionFlag flag) {
    std::vector<PerceptionFlag> flags = GetPerceptionFlags(state);
    for (const auto& f : flags) {
        if (f == flag) {
            return true;
        }
    }
    return false;
}

std::string PerceptionFlagSystem::GetFlagDescription(PerceptionFlag flag) {
    switch (flag) {
        case PerceptionFlag::REALITY_FRAGMENTS:
            return "Basic perception of reality fragments";
        case PerceptionFlag::SYSTEM_ANOMALIES:
            return "Perception of system inconsistencies";
        case PerceptionFlag::PATTERN_RECOGNITION:
            return "Recognition of underlying patterns";
        case PerceptionFlag::TEMPORAL_DISPLACEMENT:
            return "Perception of time distortions";
        case PerceptionFlag::LAYERED_DECEPTION:
            return "Understanding of layered deception";
        case PerceptionFlag::CORE_TRUTH_ACCESS:
            return "Access to core truth";
        default:
            return "Unknown perception flag";
    }
}

std::vector<PerceptionFlag> PerceptionFlagSystem::DeterminePerceptionFlags(float insight) {
    std::vector<PerceptionFlag> flags;
    
    if (insight > 10.0f) {
        flags.push_back(PerceptionFlag::REALITY_FRAGMENTS);
    }
    if (insight > 25.0f) {
        flags.push_back(PerceptionFlag::SYSTEM_ANOMALIES);
    }
    if (insight > 40.0f) {
        flags.push_back(PerceptionFlag::PATTERN_RECOGNITION);
    }
    if (insight > 55.0f) {
        flags.push_back(PerceptionFlag::TEMPORAL_DISPLACEMENT);
    }
    if (insight > 70.0f) {
        flags.push_back(PerceptionFlag::LAYERED_DECEPTION);
    }
    if (insight > 85.0f) {
        flags.push_back(PerceptionFlag::CORE_TRUTH_ACCESS);
    }
    
    return flags;
}