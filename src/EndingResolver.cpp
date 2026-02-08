#include "EndingResolver.h"

Ending EndingResolver::ResolveEnding(const GameState& state) {
    // Check for Empty Shell ending first (dependency too high)
    if (IsEndingEmptyShell(state)) {
        return Ending::EmptyShell;
    }
    
    // Check for Golden Hour ending (all knowledge flags + high stability + low dependency)
    if (IsEndingGoldenHour(state)) {
        return Ending::GoldenHour;
    }
    
    // Check for Sacrifice ending (low veil and stability)
    if (IsEndingSacrifice(state)) {
        return Ending::Sacrifice;
    }
    
    // Check for Usurpation ending (low veil, high stability)
    if (IsEndingUsurpation(state)) {
        return Ending::Usurpation;
    }
    
    // Check for Loop ending (high veil and stability)
    if (IsEndingLoop(state)) {
        return Ending::Loop;
    }
    
    // Check for Limbo ending (middling state)
    if (IsEndingLimbo(state)) {
        return Ending::Limbo;
    }
    
    // Default fallback
    return Ending::Loop;
}

bool EndingResolver::IsEndingLoop(const GameState& state) {
    // Condition: Veil_Integrity > 50% AND Anchor_Stability > 50%
    // This represents the "Eternal Recurrence" ending where Silas remains happy but ignorant
    return state.veil > 50.0f && state.stability > 50.0f;
}

bool EndingResolver::IsEndingSacrifice(const GameState& state) {
    // Condition: Veil_Integrity < 20% AND Anchor_Stability < 20%
    // This represents the "Sacrifice" ending where Silas is broken and reality is exposed
    return state.veil < 20.0f && state.stability < 20.0f;
}

bool EndingResolver::IsEndingUsurpation(const GameState& state) {
    // Condition: Veil_Integrity < 20% (He knows the truth) AND Anchor_Stability > 80% (He is strong)
    // This represents the "Usurpation" ending where Silas is strong enough to fight but is betrayed
    return state.veil < 20.0f && state.stability > 80.0f;
}

bool EndingResolver::IsEndingGoldenHour(const GameState& state) {
    // Condition: All Knowledge_Flags = True AND Final_Stability > 55% AND Dependency < 80%
    // This represents the "Golden Hour" ending where Silas knows the truth but is stable enough to handle it
    return AreAllKnowledgeFlagsUnlocked(state) &&
           state.stability > 55.0f &&
           state.dependency < 80.0f;
}

bool EndingResolver::IsEndingLimbo(const GameState& state) {
    // Condition: Player reaches Night 7 without committing to any specific path
    // This represents the "Grey Drift" ending where the player failed to make meaningful choices
    if (state.night >= 7) {
        // Not ending A (Loop), B (Sacrifice), C (Usurpation), or D (GoldenHour)
        bool notLoop = !(state.veil > 50.0f && state.stability > 50.0f);
        bool notSacrifice = !(state.veil < 20.0f && state.stability < 20.0f);
        bool notUsurpation = !(state.veil < 20.0f && state.stability > 80.0f);
        bool notGoldenHour = !(AreAllKnowledgeFlagsUnlocked(state) &&
                               state.stability > 55.0f &&
                               state.dependency < 80.0f);
        
        return notLoop && notSacrifice && notUsurpation && notGoldenHour;
    }
    return false;
}

bool EndingResolver::IsEndingEmptyShell(const GameState& state) {
    // Condition: Dependency hits 100% - the "Empty Shell" ending
    return state.dependency >= 100.0f;
}

bool EndingResolver::AreAllKnowledgeFlagsUnlocked(const GameState& state) {
    return state.knowsLoop && state.knowsOutside && state.knowsSelf && state.knowsPurpose;
}