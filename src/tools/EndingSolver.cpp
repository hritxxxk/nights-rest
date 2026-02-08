#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include "../include/GameState.h"
#include "../include/DrinkSystem.h"
#include "../include/DialogueToneSystem.h"
#include "../include/NightManager.h"

// Helper to run a single step
void RunStep(GameState& state, DrinkType drink, DialogueTone tone) {
    // 1. Base Effects (v1.3 Spec)
    float dS = 0, dV = 0, dD = 0, dI = 0;
    switch(drink) {
        case DrinkType::Sedative:  dS = 10; dV = 6;  dD = 8;  dI = 0; break;
        case DrinkType::Stimulant: dS = -6; dV = -10; dD = 0;  dI = 20; break;
        case DrinkType::Clarifier: dS = -6; dV = -10; dD = -40; dI = 0; break;
    }

    // 2. Tone Modifiers
    switch(tone) {
        case DialogueTone::Deflect: dS *= 0.5f; dI *= 0.5f; break;
        case DialogueTone::Probe:   dS *= 2.0f; dI *= 1.5f; break;
        case DialogueTone::Comfort: dS += 6.0f; dI = 0.0f; break; // +6 Flat
    }

    // v1.4 Psychosis Cap: Truth cannot be learned when the mind is broken
    if (state.stability < 15.0f) {
        dI = 0.0f;  // No insight gain when stability < 15
    }

    // 3. Apply to State (before clamping for cascading failure)
    float newStability = state.stability + dS;
    float newVeil = state.veil + dV;
    float newDependency = state.dependency + dD;
    float newInsight = state.insight + dI;

    // v1.4 Cascading Failure: If Stability hits zero, damage spills into Veil
    if (newStability < 0.0f) {
        float overflow = -newStability;
        newStability = 0.0f;
        newVeil -= overflow * 2.0f;
    }

    // 4. Apply to State
    state.stability = newStability;
    state.veil = newVeil;
    state.dependency = newDependency;
    state.insight = newInsight;

    // 5. Entropy (v1.4 Burden of Truth)
    float baseEntropy =
        (state.night <= 3) ? 0.5f :
        (state.night <= 6) ? 2.0f :
                             3.0f; // Night 7

    int flagCount = (state.knowsLoop?1:0) + (state.knowsOutside?1:0) + (state.knowsSelf?1:0) + (state.knowsPurpose?1:0);
    float burden = flagCount * 0.25f; // Max +1.0

    float ent = baseEntropy + burden;
    state.stability -= ent;

    // 6. Clamp
    state.stability = std::fmax(0.0f, std::fmin(100.0f, state.stability));
    state.veil = std::fmin(100.0f, state.veil);  // Only clamp upper bound for Veil
    state.dependency = std::fmax(0.0f, std::fmin(100.0f, state.dependency));
    state.insight = std::fmax(0.0f, std::fmin(100.0f, state.insight));

    // 6. Flags
    int currentFlags = (state.knowsLoop?1:0) + (state.knowsOutside?1:0) + (state.knowsSelf?1:0) + (state.knowsPurpose?1:0);
    if (state.insight >= 75.0f && currentFlags < 4) {
         if (!state.knowsLoop) state.knowsLoop = true;
         else if (!state.knowsOutside) state.knowsOutside = true;
         else if (!state.knowsSelf) state.knowsSelf = true;
         else if (!state.knowsPurpose) state.knowsPurpose = true;
    }

    // 7. Time
    state.drinksServedThisNight++;
    if (state.drinksServedThisNight >= 3) {
        state.night++;
        state.drinksServedThisNight = 0;
    }
}

bool VerifyUsurpation() {
    std::cout << "--- VERIFYING USURPATION STRATEGY ---\n";
    GameState state; // Init 50/50/0/0
    
    // STRATEGY:
    // Nights 1-7: Alternating Cycle to shred Veil while buffing Stability.
    // Cycle: 2 Stimulants + 1 Sedative (All Comfort).
    // Net per 3 turns (Night 7): 
    // Stim (-6+6-3 = -3) * 2 = -6 Stab, -20 Veil.
    // Sed  (10+6-3 = +13) * 1 = +13 Stab, +6 Veil.
    // Total: +7 Stability, -14 Veil.
    
    for (int i=0; i<21; i++) {
        if (i % 3 == 2) RunStep(state, DrinkType::Sedative, DialogueTone::Comfort);
        else RunStep(state, DrinkType::Stimulant, DialogueTone::Comfort);
        
        if (state.dependency >= 100) { std::cout << "DIED of Dependency.\n"; return false; }
        if (state.stability <= 0) { std::cout << "DIED of Instability.\n"; return false; }
    }
    
    std::cout << "Final: S=" << state.stability << " V=" << state.veil << "\n";
    return (state.veil < 20 && state.stability > 80);
}

bool VerifyGoldenHour() {
    std::cout << "\n--- VERIFYING GOLDEN HOUR STRATEGY ---\n";
    GameState state;
    
    // STRATEGY:
    // Night 1: RUSH INSIGHT. Stimulant + Probe.
    // Cost: High Stability Dmg. Gain: Massive Insight.
    for (int i=0; i<3; i++) RunStep(state, DrinkType::Stimulant, DialogueTone::Probe);
    
    if (state.insight < 75) { std::cout << "Failed Insight Rush.\n"; return false; }
    
    // Nights 2-7: SURVIVE & MANAGE DEPENDENCY.
    // Ratio: 5 Sedatives (Heal Stab) to 1 Clarifier (Fix Dep). All Comfort.
    for (int i=0; i<18; i++) {
        if (state.dependency > 40) RunStep(state, DrinkType::Clarifier, DialogueTone::Comfort);
        else RunStep(state, DrinkType::Sedative, DialogueTone::Comfort);
    }

    std::cout << "Final: S=" << state.stability << " D=" << state.dependency << " Flags=";
    int flags = (state.knowsLoop?1:0) + (state.knowsOutside?1:0) + (state.knowsSelf?1:0) + (state.knowsPurpose?1:0);
    std::cout << flags << "\n";
    
    return (flags == 4 && state.stability > 55 && state.dependency < 80);
}

int main() {
    bool u = VerifyUsurpation();
    bool g = VerifyGoldenHour();
    
    if (u && g) {
        std::cout << "\n>>> BALANCE VERIFIED: v1.3 IS SOLVABLE <<<\n";
        return 0;
    } else {
        std::cout << "\n>>> BALANCE FAILED <<<\n";
        return 1;
    }
}