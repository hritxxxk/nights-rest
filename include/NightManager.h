#ifndef NIGHT_MANAGER_H
#define NIGHT_MANAGER_H

#include "GameState.h"

class NightManager {
public:
    // Advance to the next night
    static void AdvanceNight(GameState& state);
    
    // Get the entropy cost for the current night
    static float GetEntropyCost(int night);
    
    // Apply decay to stability based on the current night
    static void ApplyDecay(GameState& state);
    
    // Check if we've reached the final night
    static bool IsFinalNight(const GameState& state);

private:
    static float Clamp(float value);
};

#endif // NIGHT_MANAGER_H