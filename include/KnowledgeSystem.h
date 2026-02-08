#ifndef KNOWLEDGE_SYSTEM_H
#define KNOWLEDGE_SYSTEM_H

#include "GameState.h"

class KnowledgeSystem {
public:
    // Check if a system shock should occur (insight >= 75 and game not over)
    static bool IsSystemShock(const GameState& state);

    // Unlock a knowledge flag directly by type
    static void UnlockKnowledgeFlag(GameState& state, int flagIndex);

    // Check if a specific knowledge flag can be unlocked based on state
    static bool CanUnlockKnowledgeLoop(const GameState& state);
    static bool CanUnlockKnowledgeOutside(const GameState& state);
    static bool CanUnlockKnowledgeSelf(const GameState& state);
    static bool CanUnlockKnowledgePurpose(const GameState& state);

    // Check if all knowledge flags are unlocked
    static bool AreAllKnowledgeFlagsUnlocked(const GameState& state);

private:
    static bool Clamp(float value);
};

#endif // KNOWLEDGE_SYSTEM_H