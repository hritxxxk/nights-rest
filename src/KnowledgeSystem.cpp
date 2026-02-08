#include "KnowledgeSystem.h"

bool KnowledgeSystem::IsSystemShock(const GameState& state) {
    // System shocks are triggered when insight reaches 75 or higher
    // Only when the game is not over
    return state.insight >= 75 && !state.gameOver;
}

void KnowledgeSystem::UnlockKnowledgeFlag(GameState& state, int flagIndex) {
    switch (flagIndex) {
        case 0: // Loop flag
            state.knowsLoop = true;
            break;
        case 1: // Outside flag
            state.knowsOutside = true;
            break;
        case 2: // Self flag
            state.knowsSelf = true;
            break;
        case 3: // Purpose flag
            state.knowsPurpose = true;
            break;
    }
}

bool KnowledgeSystem::CanUnlockKnowledgeLoop(const GameState& state) {
    // Knowledge Loop can be unlocked during system shock
    return IsSystemShock(state);
}

bool KnowledgeSystem::CanUnlockKnowledgeOutside(const GameState& state) {
    // Knowledge Outside requires Loop to be known and system shock
    return state.knowsLoop && IsSystemShock(state);
}

bool KnowledgeSystem::CanUnlockKnowledgeSelf(const GameState& state) {
    // Knowledge Self requires Outside to be known and system shock
    return state.knowsOutside && IsSystemShock(state);
}

bool KnowledgeSystem::CanUnlockKnowledgePurpose(const GameState& state) {
    // Knowledge Purpose requires Loop, Outside, and Self to be known,
    // plus system shock and sufficient insight
    return state.knowsLoop && state.knowsOutside && state.knowsSelf &&
           IsSystemShock(state) && state.insight >= 90;
}

bool KnowledgeSystem::AreAllKnowledgeFlagsUnlocked(const GameState& state) {
    return state.knowsLoop && state.knowsOutside && state.knowsSelf && state.knowsPurpose;
}