#ifndef GAME_H
#define GAME_H

#include "GameState.h"
#include "DrinkSystem.h"
#include "DialogueToneSystem.h"
#include "NightManager.h"
#include "KnowledgeSystem.h"
#include "EndingResolver.h"
#include "EntropySystem.h"

class Game {
public:
    // Process a player action through the correct execution order
    static void ProcessPlayerAction(GameState& state, DrinkType drink, DialogueTone tone);
    
    // Apply the correct execution order: drink -> tone -> entropy -> shock -> fail states -> counters
    static void ExecuteActionSequence(GameState& state, DrinkType drink, DialogueTone tone);

private:
    // Helper to apply tone modifiers correctly
    // static void ApplyToneEffects(GameState& state, DialogueTone tone, float baseStabilityDelta, float baseInsightDelta);  // COMMENTED: never defined or called
};

#endif // GAME_H