#ifndef ENDING_RESOLVER_H
#define ENDING_RESOLVER_H

#include "GameState.h"
#include <string>

class EndingResolver {
public:
    // Determine the ending based on the current game state
    static Ending ResolveEnding(const GameState& state);
    
    // Check conditions for each specific ending
    static bool IsEndingLoop(const GameState& state);      // Ending A: The Eternal Recurrence
    static bool IsEndingSacrifice(const GameState& state); // Ending B: The Sacrifice
    static bool IsEndingUsurpation(const GameState& state); // Ending C: The Usurpation
    static bool IsEndingGoldenHour(const GameState& state); // Ending D: The Golden Hour
    static bool IsEndingLimbo(const GameState& state);     // Ending E: The Grey Drift
    static bool IsEndingEmptyShell(const GameState& state); // Ending F: The Hollow Shell
    
private:
    static bool AreAllKnowledgeFlagsUnlocked(const GameState& state);
};

#endif // ENDING_RESOLVER_H