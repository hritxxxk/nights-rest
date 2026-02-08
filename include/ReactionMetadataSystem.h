#ifndef REACTION_METADATA_SYSTEM_H
#define REACTION_METADATA_SYSTEM_H

#include "GameState.h"
#include <string>

// Enum for reaction tones that represent character's emotional response
// These are metadata only and do not affect gameplay
enum class ReactionTone {
    RESIGNED,      // Accepting/defeated response
    CAUTIOUS,      // Careful/wary response
    RECEPTIVE,     // Open/receptive response
    VULNERABLE,    // Fragile/brittle response
    REBELLIOUS,    // Resistant/rebellious response
    WITHDRAWN      // Disconnected/withdrawn response
};

class ReactionMetadataSystem {
public:
    // Update reaction metadata based on current game state
    // This function does not modify the game state, only updates reaction metadata
    static void UpdateReactionMetadata(GameState& state);
    
    // Query the current reaction tone
    static ReactionTone GetCurrentReaction(const GameState& state);
    
    // Get description of a reaction tone
    static std::string GetReactionDescription(ReactionTone reaction);

private:
    // Helper function to determine the reaction tone based on state
    static ReactionTone DetermineReactionTone(const GameState& state);
};

#endif // REACTION_METADATA_SYSTEM_H