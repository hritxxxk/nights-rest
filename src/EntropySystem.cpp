#include "EntropySystem.h"

void EntropySystem::ApplyEntropy(GameState& state) {
    // Apply entropy decay based on the current night
    // This is called whenever a drink is served

    // v1.4 Burden of Truth: Knowledge permanently increases mental strain
    float baseEntropy =
        (state.night <= 3) ? 0.5f :
        (state.night <= 6) ? 2.0f :
                             3.0f; // Updated from 4.0 to 3.0 as per v1.3

    int flagCount =
        (state.knowsLoop ? 1 : 0) +
        (state.knowsOutside ? 1 : 0) +
        (state.knowsSelf ? 1 : 0) +
        (state.knowsPurpose ? 1 : 0);

    float burden = flagCount * 0.25f; // Max +1.0

    float entropyCost = baseEntropy + burden;

    state.stability -= entropyCost;
    state.stability = Clamp(state.stability);
}

void EntropySystem::UpdateIdleTime(GameState& state, float deltaTime) {
    state.idleTimeSeconds += deltaTime;
    
    // Check for anti-stall events based on idle time
    if (state.idleTimeSeconds >= 120.0f) {
        // 120 seconds: THE BREACH - Immediate -20 Stability hit
        state.stability -= 20.0f;
        state.stability = Clamp(state.stability);
        state.idleTimeSeconds = 0.0f; // Reset timer after breach
    }
}

bool EntropySystem::ShouldBreachDueToInactivity(const GameState& state) {
    // The static pressure increases as time passes without action
    // 60 seconds: Warning
    // 90 seconds: Horror beat
    // 120 seconds: Breach
    return state.idleTimeSeconds >= 120.0f;
}

void EntropySystem::ApplyStaticBreach(GameState& state) {
    // Apply the effects of a static breach
    state.stability -= 20.0f;
    state.stability = Clamp(state.stability);
    state.idleTimeSeconds = 0.0f; // Reset the idle timer
}

float EntropySystem::Clamp(float value) {
    if (value < 0.0f) {
        return 0.0f;
    }
    if (value > 100.0f) {
        return 100.0f;
    }
    return value;
}