#include "Game.h"

void Game::ProcessPlayerAction(GameState& state, DrinkType drink, DialogueTone tone) {
    // Execute the correct order as specified in the design:
    // 1. Apply base drink effects
    // 2. Apply dialogue tone modifiers  
    // 3. Apply entropy cost
    // 4. Check system shock
    // 5. Check fail states
    // 6. Update counters / night progression
    
    ExecuteActionSequence(state, drink, tone);
}

void Game::ExecuteActionSequence(GameState& state, DrinkType drink, DialogueTone tone) {
    // Get the base effects to determine how to modify them
    float baseStabilityDelta = 0.0f;
    float baseVeilDelta = 0.0f;
    float baseDependencyDelta = 0.0f;
    float baseInsightDelta = 0.0f;
    DrinkSystem::GetBaseDrinkEffects(drink, baseStabilityDelta, baseVeilDelta, baseDependencyDelta, baseInsightDelta);

    // Apply tone modifiers to the deltas
    float modifiedStabilityDelta = baseStabilityDelta;
    float modifiedInsightDelta = baseInsightDelta;
    DialogueToneSystem::ApplyToneModifiers(state, tone, modifiedStabilityDelta, modifiedInsightDelta);

    // 1. Apply base drink effects with tone modifications
    float newStability = state.stability + modifiedStabilityDelta;
    float newVeil = state.veil + baseVeilDelta;  // Veil is not modified by tone
    float newDependency = state.dependency + baseDependencyDelta;  // Dependency is not modified by tone
    float newInsight = state.insight + modifiedInsightDelta;

    // v1.4 Psychosis Cap: Truth cannot be learned when the mind is broken
    if (state.stability < 15.0f) {
        newInsight = state.insight;  // No insight gain when stability < 15
        modifiedInsightDelta = 0.0f;
    }

    // v1.4 Cascading Failure: If Stability hits zero, damage spills into Veil
    if (newStability < 0.0f) {
        float overflow = -newStability;
        newStability = 0.0f;
        newVeil -= overflow * 2.0f;
    }

    // Apply the final values to state
    state.stability = newStability;
    state.veil = newVeil;
    state.dependency = newDependency;
    state.insight = newInsight;

    // Clamp values to valid range (except for Veil which can go below 0 due to cascading failure)
    if (state.stability < 0.0f) state.stability = 0.0f;
    if (state.stability > 100.0f) state.stability = 100.0f;
    // Veil is NOT clamped at the lower bound to allow cascading failure to trigger Sacrifice ending
    if (state.veil > 100.0f) state.veil = 100.0f;
    if (state.dependency < 0.0f) state.dependency = 0.0f;
    if (state.dependency > 100.0f) state.dependency = 100.0f;
    if (state.insight < 0.0f) state.insight = 0.0f;
    if (state.insight > 100.0f) state.insight = 100.0f;

    // 3. Apply entropy cost (with v1.4 Burden of Truth)
    EntropySystem::ApplyEntropy(state);

    // 4. Check for system shock and unlock knowledge flags
    if (KnowledgeSystem::IsSystemShock(state)) {
        // Unlock flags sequentially based on prerequisites
        if (!state.knowsLoop && KnowledgeSystem::CanUnlockKnowledgeLoop(state)) {
            KnowledgeSystem::UnlockKnowledgeFlag(state, 0);
        } else if (!state.knowsOutside && KnowledgeSystem::CanUnlockKnowledgeOutside(state)) {
            KnowledgeSystem::UnlockKnowledgeFlag(state, 1);
        } else if (!state.knowsSelf && KnowledgeSystem::CanUnlockKnowledgeSelf(state)) {
            KnowledgeSystem::UnlockKnowledgeFlag(state, 2);
        } else if (!state.knowsPurpose && KnowledgeSystem::CanUnlockKnowledgePurpose(state)) {
            KnowledgeSystem::UnlockKnowledgeFlag(state, 3);
        }
    }

    // 5. Check for fail states
    if (state.dependency >= 100.0f) {
        state.gameOver = true;
        state.currentEnding = Ending::EmptyShell;
    }

    // 6. Update counters
    state.drinksServedThisNight++;

    // Check if night should advance (this might need to be handled externally in a real game)
    // For now, we'll keep this logic here as it's part of the game progression
    if (state.drinksServedThisNight >= 3) { // This should probably be configurable
        NightManager::AdvanceNight(state);
    }

    // Determine current ending
    state.currentEnding = EndingResolver::ResolveEnding(state);

    // Check if game should end (only on night > 7 or terminal conditions)
    if (state.night > 7 || state.stability <= 0.0f) {
        state.gameOver = true;
    }
}