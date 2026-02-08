#ifndef PERCEPTION_FLAG_SYSTEM_H
#define PERCEPTION_FLAG_SYSTEM_H

#include "GameState.h"
#include <vector>

// Enum for perception flags that indicate what the player may perceive
// These are derived from insight and are metadata only - they do not influence gameplay
enum class PerceptionFlag {
    REALITY_FRAGMENTS,      // Basic perception of reality fragments (insight > 10)
    SYSTEM_ANOMALIES,       // Perception of system inconsistencies (insight > 25)
    PATTERN_RECOGNITION,    // Recognition of underlying patterns (insight > 40)
    TEMPORAL_DISPLACEMENT,  // Perception of time distortions (insight > 55)
    LAYERED_DECEPTION,      // Understanding of layered deception (insight > 70)
    CORE_TRUTH_ACCESS       // Access to core truth (insight > 85)
};

class PerceptionFlagSystem {
public:
    // Get perception flags based on current insight level
    static std::vector<PerceptionFlag> GetPerceptionFlags(const GameState& state);
    
    // Check if a specific perception flag is active
    static bool HasPerceptionFlag(const GameState& state, PerceptionFlag flag);
    
    // Get description of a perception flag
    static std::string GetFlagDescription(PerceptionFlag flag);

private:
    // Helper function to determine which perception flags should be active based on insight
    static std::vector<PerceptionFlag> DeterminePerceptionFlags(float insight);
};

#endif // PERCEPTION_FLAG_SYSTEM_H