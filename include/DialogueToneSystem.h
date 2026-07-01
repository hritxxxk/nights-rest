#ifndef DIALOGUE_TONE_SYSTEM_H
#define DIALOGUE_TONE_SYSTEM_H

#include "GameState.h"

class DialogueToneSystem {
public:
    // Apply tone modifiers to drink effects
    static void ApplyToneModifiers(GameState& state, DialogueTone tone, float& stabilityDelta, float& insightDelta);
    
    // Apply tone to the final drink result
    // static void ApplyTone(GameState& state, DialogueTone tone);  // COMMENTED: defined but never called

private:
    static float Clamp(float value);
};

#endif // DIALOGUE_TONE_SYSTEM_H