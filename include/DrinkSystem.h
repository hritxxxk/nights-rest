#ifndef DRINK_SYSTEM_H
#define DRINK_SYSTEM_H

#include "GameState.h"

class DrinkSystem {
public:
    // Apply drink effects to the game state
    static void ApplyDrink(GameState& state, DrinkType drink);
    
    // Get base effects of a drink without modifiers
    static void GetBaseDrinkEffects(DrinkType drink, float& stability, float& veil, float& dependency, float& insight);

private:
    // Helper function to clamp values to [0, 100] range
    static float Clamp(float value);
};

#endif // DRINK_SYSTEM_H