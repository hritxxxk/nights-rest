#include "NightManager.h"

void NightManager::AdvanceNight(GameState& state) {
    state.night++;
    state.drinksServedThisNight = 0;
}

float NightManager::GetEntropyCost(int night) {
    if (night <= 3) return 0.5f;
    if (night <= 6) return 2.0f;
    return 3.0f;
}

void NightManager::ApplyDecay(GameState& state) {
    // Apply decay based on the current night
    // Nights 1-3: -0.5 Stability per Drink
    // Nights 4-6: -2 Stability per Drink
    // Night 7: -3 Stability per Drink
    float decayRate = 0;

    if (state.night <= 3) {
        decayRate = 0.5;
    } else if (state.night <= 6) {
        decayRate = 2;
    } else {
        decayRate = 3;
    }

    state.stability -= decayRate;
    state.stability = Clamp(state.stability);
}

bool NightManager::IsFinalNight(const GameState& state) {
    return state.night >= 7;
}

float NightManager::Clamp(float value) {
    if (value < 0.0f) {
        return 0.0f;
    }
    if (value > 100.0f) {
        return 100.0f;
    }
    return value;
}