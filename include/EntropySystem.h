#ifndef ENTROPY_SYSTEM_H
#define ENTROPY_SYSTEM_H

#include "GameState.h"

class EntropySystem {
public:
    // Apply entropy effects to the game state
    static void ApplyEntropy(GameState& state);
    
    // Update idle time and check for anti-stall events
    static void UpdateIdleTime(GameState& state, float deltaTime);
    
    // Check if the static breach should occur due to inactivity
    static bool ShouldBreachDueToInactivity(const GameState& state);
    
    // Apply the static breach effect
    static void ApplyStaticBreach(GameState& state);

private:
    static float Clamp(float value);
};

#endif // ENTROPY_SYSTEM_H