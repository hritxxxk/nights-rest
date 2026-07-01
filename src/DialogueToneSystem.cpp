#include "DialogueToneSystem.h"

void DialogueToneSystem::ApplyToneModifiers(GameState& state, DialogueTone tone, float& stabilityDelta, float& insightDelta) {
    switch (tone) {
        case DialogueTone::Deflect:
            // Mitigation: Reduces ALL Stability damage and Insight gain from the drink by 50%
            stabilityDelta *= 0.5f;
            insightDelta *= 0.5f;
            break;
            
        case DialogueTone::Probe:
            // Amplification: Increases Insight gain by 50%, but doubles the Stability cost
            insightDelta *= 1.5f;
            stabilityDelta *= 2.0f;
            break;
            
        case DialogueTone::Comfort:
            // Conversion: Reduces Insight gain to 0, adds +6 flat Stability
            insightDelta = 0.0f;
            stabilityDelta += 6.0f; // +6 flat stability
            break;
    }
}

// void DialogueToneSystem::ApplyTone(GameState& state, DialogueTone tone) {
//     // This function would be called after a drink is applied to modify the state based on tone
//     // For now, we'll implement the core modifier functionality in ApplyToneModifiers
// }  // COMMENTED: never called

float DialogueToneSystem::Clamp(float value) {
    if (value < 0.0f) {
        return 0.0f;
    }
    if (value > 100.0f) {
        return 100.0f;
    }
    return value;
}