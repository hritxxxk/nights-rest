#include "ReactionMetadataSystem.h"
#include <string>

void ReactionMetadataSystem::UpdateReactionMetadata(GameState& state) {
    // This function updates reaction metadata based on the current state
    // but does NOT modify any gameplay-affecting values in the GameState
    // The reaction is purely metadata for potential UI/rendering systems
}

ReactionTone ReactionMetadataSystem::GetCurrentReaction(const GameState& state) {
    return DetermineReactionTone(state);
}

std::string ReactionMetadataSystem::GetReactionDescription(ReactionTone reaction) {
    switch (reaction) {
        case ReactionTone::RESIGNED:
            return "Accepting/defeated response";
        case ReactionTone::CAUTIOUS:
            return "Careful/wary response";
        case ReactionTone::RECEPTIVE:
            return "Open/receptive response";
        case ReactionTone::VULNERABLE:
            return "Fragile/brittle response";
        case ReactionTone::REBELLIOUS:
            return "Resistant/rebellious response";
        case ReactionTone::WITHDRAWN:
            return "Disconnected/withdrawn response";
        default:
            return "Unknown reaction tone";
    }
}

ReactionTone ReactionMetadataSystem::DetermineReactionTone(const GameState& state) {
    // Determine reaction based on stability range
    if (state.stability < 20.0f) {
        return ReactionTone::VULNERABLE;  // Very low stability = fragile
    } else if (state.stability < 40.0f) {
        return ReactionTone::CAUTIOUS;    // Low stability = careful
    } else if (state.stability < 60.0f) {
        return ReactionTone::RECEPTIVE;   // Medium stability = receptive
    } else if (state.stability < 80.0f) {
        return ReactionTone::RESIGNED;    // High stability = accepting
    } else {
        return ReactionTone::REBELLIOUS;  // Very high stability = resistant
    }
}