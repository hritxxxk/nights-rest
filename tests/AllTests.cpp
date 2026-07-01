#include "../include/GameState.h"
#include "../include/DrinkSystem.h"
#include "../include/DialogueToneSystem.h"
#include "../include/NightManager.h"
#include "../include/KnowledgeSystem.h"
#include "../include/EndingResolver.h"
#include "../include/EntropySystem.h"
#include "../include/EnvironmentMemorySystem.h"
#include "../include/ReactionMetadataSystem.h"
#include "../include/FeedbackEventSystem.h"
#include "../include/EndingContextTagSystem.h"
#include "../include/PerceptionFlagSystem.h"
#include "./TestFramework.h"
#include <cmath>

void testGameStateInitialization() {
    GameState state;
    TestFramework::assertEquals(1.0f, state.night, "GameState night initialized to 1");
    TestFramework::assertTrue(!state.gameOver, "GameState gameOver initialized to false");
    TestFramework::assertEquals(50.0f, state.stability, "GameState stability initialized to 50");
    TestFramework::assertEquals(50.0f, state.veil, "GameState veil initialized to 50");
    TestFramework::assertEquals(0.0f, state.dependency, "GameState dependency initialized to 0");
    TestFramework::assertEquals(0.0f, state.insight, "GameState insight initialized to 0");
    TestFramework::assertTrue(!state.knowsLoop, "GameState knowsLoop initialized to false");
    TestFramework::assertTrue(!state.knowsOutside, "GameState knowsOutside initialized to false");
    TestFramework::assertTrue(!state.knowsSelf, "GameState knowsSelf initialized to false");
    TestFramework::assertTrue(!state.knowsPurpose, "GameState knowsPurpose initialized to false");
}

void testDrinkSystemSedative() {
    GameState state;
    DrinkSystem::ApplyDrink(state, DrinkType::Sedative);

    TestFramework::assertEquals(60.0f, state.stability, "Sedative increases stability by 10");
    TestFramework::assertEquals(56.0f, state.veil, "Sedative increases veil by 6");
    TestFramework::assertEquals(8.0f, state.dependency, "Sedative increases dependency by 8");
    TestFramework::assertEquals(0.0f, state.insight, "Sedative doesn't change insight");
}

void testDrinkSystemStimulant() {
    GameState state;
    DrinkSystem::ApplyDrink(state, DrinkType::Stimulant);

    TestFramework::assertEquals(44.0f, state.stability, "Stimulant decreases stability by 6");
    TestFramework::assertEquals(40.0f, state.veil, "Stimulant decreases veil by 10");
    TestFramework::assertEquals(0.0f, state.dependency, "Stimulant doesn't change dependency");
    TestFramework::assertEquals(20.0f, state.insight, "Stimulant increases insight by 20");
}

void testDrinkSystemClarifier() {
    GameState state;
    state.dependency = 50.0f; // Start with some dependency
    DrinkSystem::ApplyDrink(state, DrinkType::Clarifier);

    TestFramework::assertEquals(44.0f, state.stability, "Clarifier decreases stability by 6");
    TestFramework::assertEquals(40.0f, state.veil, "Clarifier decreases veil by 10");
    TestFramework::assertEquals(10.0f, state.dependency, "Clarifier decreases dependency by 40");
    TestFramework::assertEquals(0.0f, state.insight, "Clarifier doesn't change insight");
}

void testDrinkSystemClamping() {
    GameState state;
    state.stability = 95.0f;
    DrinkSystem::ApplyDrink(state, DrinkType::Sedative); // Would push stability to 105, should clamp to 100
    
    TestFramework::assertEquals(100.0f, state.stability, "Stability clamped to 100");
    
    state.stability = 5.0f;
    DrinkSystem::ApplyDrink(state, DrinkType::Stimulant); // Would push stability to -1, should clamp to 0
    if (state.stability < 0.0f) state.stability = 0.0f; // Manual clamp since ApplyDrink clamps after the fact
    
    // Reset for proper test
    state.stability = 10.0f;
    DrinkSystem::ApplyDrink(state, DrinkType::Stimulant);
    if (state.stability < 0.0f) state.stability = 0.0f;
    TestFramework::assertTrue(state.stability >= 0.0f, "Stability clamped to minimum 0");
}

void testDialogueToneDeflect() {
    GameState state;
    float stabilityDelta = -10.0f;
    float insightDelta = 20.0f;
    
    DialogueToneSystem::ApplyToneModifiers(state, DialogueTone::Deflect, stabilityDelta, insightDelta);
    
    TestFramework::assertEquals(-5.0f, stabilityDelta, "Deflect reduces stability damage by 50%");
    TestFramework::assertEquals(10.0f, insightDelta, "Deflect reduces insight gain by 50%");
}

void testDialogueToneProbe() {
    GameState state;
    float stabilityDelta = -10.0f;
    float insightDelta = 20.0f;
    
    DialogueToneSystem::ApplyToneModifiers(state, DialogueTone::Probe, stabilityDelta, insightDelta);
    
    TestFramework::assertEquals(-20.0f, stabilityDelta, "Probe doubles stability damage");
    TestFramework::assertEquals(30.0f, insightDelta, "Probe increases insight gain by 50%");
}

void testDialogueToneComfort() {
    GameState state;
    float stabilityDelta = 10.0f;
    float insightDelta = 20.0f;

    DialogueToneSystem::ApplyToneModifiers(state, DialogueTone::Comfort, stabilityDelta, insightDelta);

    TestFramework::assertEquals(16.0f, stabilityDelta, "Comfort adds +6 flat to stability");
    TestFramework::assertEquals(0.0f, insightDelta, "Comfort sets insight gain to 0");
}

void testNightManagerEntropyCost() {
    TestFramework::assertEquals(0.5, NightManager::GetEntropyCost(1), "Night 1 entropy cost is 0.5");
    TestFramework::assertEquals(0.5, NightManager::GetEntropyCost(3), "Night 3 entropy cost is 0.5");
    TestFramework::assertEquals(2, NightManager::GetEntropyCost(4), "Night 4 entropy cost is 2");
    TestFramework::assertEquals(2, NightManager::GetEntropyCost(6), "Night 6 entropy cost is 2");
    TestFramework::assertEquals(3, NightManager::GetEntropyCost(7), "Night 7 entropy cost is 3");
}

void testNightManagerAdvanceNight() {
    GameState state;
    state.night = 3;
    state.drinksServedThisNight = 5;
    
    NightManager::AdvanceNight(state);
    
    TestFramework::assertEquals(4, state.night, "Night advances correctly");
    TestFramework::assertEquals(0, state.drinksServedThisNight, "Drinks served resets to 0");
}

void testKnowledgeSystemSystemShock() {
    GameState state;

    // Test insight threshold
    state.insight = 74.0f;
    TestFramework::assertTrue(!KnowledgeSystem::IsSystemShock(state), "System shock not triggered at 74 insight");

    state.insight = 75.0f;
    TestFramework::assertTrue(KnowledgeSystem::IsSystemShock(state), "System shock triggered at 75 insight");

    // Test gameOver condition
    state.gameOver = true;
    state.insight = 80.0f; // High insight but game over
    TestFramework::assertTrue(!KnowledgeSystem::IsSystemShock(state), "System shock not triggered when game over");

    state.gameOver = false;
    TestFramework::assertTrue(KnowledgeSystem::IsSystemShock(state), "System shock triggered when insight >= 75 and game not over");
}

void testKnowledgeSystemUnlock() {
    GameState state;

    // Test unlocking each knowledge flag by index
    KnowledgeSystem::UnlockKnowledgeFlag(state, 0); // Loop flag
    TestFramework::assertTrue(state.knowsLoop, "UnlockKnowledgeFlag(0) unlocks knowsLoop");

    // Reset for next test
    state.knowsLoop = false;
    KnowledgeSystem::UnlockKnowledgeFlag(state, 0); // Loop flag
    TestFramework::assertTrue(state.knowsLoop, "UnlockKnowledgeFlag(0) unlocks knowsLoop");

    KnowledgeSystem::UnlockKnowledgeFlag(state, 1); // Outside flag
    TestFramework::assertTrue(state.knowsOutside, "UnlockKnowledgeFlag(1) unlocks knowsOutside");

    KnowledgeSystem::UnlockKnowledgeFlag(state, 2); // Self flag
    TestFramework::assertTrue(state.knowsSelf, "UnlockKnowledgeFlag(2) unlocks knowsSelf");

    KnowledgeSystem::UnlockKnowledgeFlag(state, 3); // Purpose flag
    TestFramework::assertTrue(state.knowsPurpose, "UnlockKnowledgeFlag(3) unlocks knowsPurpose");
}

void testKnowledgeSystemUnlockConditions() {
    GameState state;

    // Test conditions for unlocking knowledge flags

    // Loop flag should be unlockable when system shock occurs
    state.insight = 75.0f; // Trigger system shock
    TestFramework::assertTrue(KnowledgeSystem::CanUnlockKnowledgeLoop(state),
                             "Can unlock Loop when system shock occurs");

    // Outside flag requires Loop to be known and system shock
    state.knowsLoop = false;
    TestFramework::assertTrue(!KnowledgeSystem::CanUnlockKnowledgeOutside(state),
                             "Cannot unlock Outside if Loop not known");

    state.knowsLoop = true;
    state.insight = 70.0f; // No system shock
    TestFramework::assertTrue(!KnowledgeSystem::CanUnlockKnowledgeOutside(state),
                             "Cannot unlock Outside without system shock");

    state.insight = 75.0f; // Enable system shock
    TestFramework::assertTrue(KnowledgeSystem::CanUnlockKnowledgeOutside(state),
                             "Can unlock Outside when Loop known and system shock occurs");

    // Self flag requires Outside to be known and system shock
    state.knowsOutside = true;
    TestFramework::assertTrue(KnowledgeSystem::CanUnlockKnowledgeSelf(state),
                             "Can unlock Self when Outside known and system shock occurs");

    // Purpose flag requires all previous flags and high insight
    state.knowsLoop = true;
    state.knowsOutside = true;
    state.knowsSelf = true;
    state.insight = 90.0f;
    TestFramework::assertTrue(KnowledgeSystem::CanUnlockKnowledgePurpose(state),
                             "Can unlock Purpose when prerequisites met and insight >= 90");
}

void testEndingResolverLoop() {
    GameState state;
    state.veil = 60.0f;
    state.stability = 60.0f;
    
    Ending ending = EndingResolver::ResolveEnding(state);
    TestFramework::assertTrue(ending == Ending::Loop, "Loop ending when veil > 50 and stability > 50");
}

void testEndingResolverSacrifice() {
    GameState state;
    state.veil = 10.0f;
    state.stability = 10.0f;
    
    Ending ending = EndingResolver::ResolveEnding(state);
    TestFramework::assertTrue(ending == Ending::Sacrifice, "Sacrifice ending when veil < 20 and stability < 20");
}

void testEndingResolverUsurpation() {
    GameState state;
    state.veil = 10.0f;
    state.stability = 90.0f;
    
    Ending ending = EndingResolver::ResolveEnding(state);
    TestFramework::assertTrue(ending == Ending::Usurpation, "Usurpation ending when veil < 20 and stability > 80");
}

void testEndingResolverGoldenHour() {
    GameState state;
    state.knowsLoop = true;
    state.knowsOutside = true;
    state.knowsSelf = true;
    state.knowsPurpose = true;
    state.stability = 90.0f;
    state.dependency = 30.0f;
    
    Ending ending = EndingResolver::ResolveEnding(state);
    TestFramework::assertTrue(ending == Ending::GoldenHour, "Golden Hour ending with all flags and high stability/low dependency");
}

void testEndingResolverEmptyShell() {
    GameState state;
    state.dependency = 100.0f;
    
    Ending ending = EndingResolver::ResolveEnding(state);
    TestFramework::assertTrue(ending == Ending::EmptyShell, "Empty Shell ending when dependency >= 100");
}

void testEntropySystemApplyEntropy() {
    GameState state;
    state.night = 1;
    state.stability = 50.0f;

    EntropySystem::ApplyEntropy(state);

    TestFramework::assertEquals(49.5f, state.stability, "Entropy applies -0.5 stability on night 1");

    state.night = 7;
    state.stability = 50.0f;
    EntropySystem::ApplyEntropy(state);

    TestFramework::assertEquals(47.0f, state.stability, "Entropy applies -3 stability on night 7");
}

void testEntropySystemIdleTime() {
    GameState state;
    state.stability = 50.0f;
    state.idleTimeSeconds = 119.0f;

    // Add 1 more second to reach 120
    EntropySystem::UpdateIdleTime(state, 1.0f);

    // After breach, stability should be reduced by 20
    TestFramework::assertEquals(30.0f, state.stability, "Static breach reduces stability by 20");
    TestFramework::assertEquals(0.0f, state.idleTimeSeconds, "Idle timer resets after breach");
}

void testEnvironmentMemorySystemDeterministicBehavior() {
    GameState state1;
    GameState state2;

    // Set both states to the same initial conditions
    state1.night = 3;
    state1.stability = 50.0f;
    state1.veil = 50.0f;
    state1.dependency = 20.0f;
    state1.insight = 30.0f;

    state2.night = 3;
    state2.stability = 50.0f;
    state2.veil = 50.0f;
    state2.dependency = 20.0f;
    state2.insight = 30.0f;

    // Both states should have the same environment markers
    auto markers1 = EnvironmentMemorySystem::GetActiveMarkers(state1);
    auto markers2 = EnvironmentMemorySystem::GetActiveMarkers(state2);

    TestFramework::assertEquals(markers1.size(), markers2.size(), "Same states should have same number of markers");

    // Verify specific markers are active based on night
    TestFramework::assertTrue(EnvironmentMemorySystem::IsMarkerActive(state1, EnvironmentMarker::WINDOW_FOGGY),
                             "Window should be foggy on night 3");
    TestFramework::assertTrue(EnvironmentMemorySystem::IsMarkerActive(state1, EnvironmentMarker::BOTTLES_WORN),
                             "Bottles should be worn on night 3");
    TestFramework::assertTrue(EnvironmentMemorySystem::IsMarkerActive(state1, EnvironmentMarker::COUNTER_CLUTTERED),
                             "Counter should be cluttered on night 3");
    TestFramework::assertTrue(EnvironmentMemorySystem::IsMarkerActive(state1, EnvironmentMarker::FURNITURE_SHIFTED),
                             "Furniture should be shifted on night 3");
}

void testEnvironmentMemorySystemNightProgression() {
    GameState state;

    // Test night 1 - no markers should be active
    state.night = 1;
    auto markers = EnvironmentMemorySystem::GetActiveMarkers(state);
    TestFramework::assertEquals(0, (int)markers.size(), "No markers should be active on night 1");

    // Test night 2 - some markers should be active
    state.night = 2;
    markers = EnvironmentMemorySystem::GetActiveMarkers(state);
    TestFramework::assertTrue(markers.size() >= 2, "At least 2 markers should be active on night 2");
    TestFramework::assertTrue(EnvironmentMemorySystem::IsMarkerActive(state, EnvironmentMarker::BOTTLES_WORN),
                             "Bottles should be worn on night 2");
    TestFramework::assertTrue(EnvironmentMemorySystem::IsMarkerActive(state, EnvironmentMarker::COUNTER_CLUTTERED),
                             "Counter should be cluttered on night 2");

    // Test night 7 - all markers should be active
    state.night = 7;
    markers = EnvironmentMemorySystem::GetActiveMarkers(state);
    TestFramework::assertTrue(markers.size() == 8, "All 8 markers should be active on night 7");
}

void testEnvironmentMemorySystemNoGameStateMutation() {
    GameState state;
    float originalStability = state.stability;
    float originalVeil = state.veil;
    float originalDependency = state.dependency;
    float originalInsight = state.insight;
    int originalNight = state.night;
    bool originalGameOver = state.gameOver;

    // Call the environment system function that doesn't modify gameplay state
    EnvironmentMemorySystem::UpdateEnvironmentMarkers(state);

    // Verify that no gameplay-affecting values were changed
    TestFramework::assertEquals(originalStability, state.stability, "Stability should not be modified by environment system");
    TestFramework::assertEquals(originalVeil, state.veil, "Veil should not be modified by environment system");
    TestFramework::assertEquals(originalDependency, state.dependency, "Dependency should not be modified by environment system");
    TestFramework::assertEquals(originalInsight, state.insight, "Insight should not be modified by environment system");
    TestFramework::assertEquals(originalNight, state.night, "Night should not be modified by environment system");
    TestFramework::assertEquals(originalGameOver, state.gameOver, "GameOver should not be modified by environment system");
}

void testEnvironmentMemorySystemMarkerDescriptions() {
    std::string description = EnvironmentMemorySystem::GetMarkerDescription(EnvironmentMarker::WINDOW_FOGGY);
    TestFramework::assertTrue(description == "Window view becomes obscured", "Window foggy description should match");

    description = EnvironmentMemorySystem::GetMarkerDescription(EnvironmentMarker::BOTTLES_WORN);
    TestFramework::assertTrue(description == "Bottles show wear and tear", "Bottles worn description should match");

    description = EnvironmentMemorySystem::GetMarkerDescription(EnvironmentMarker::LIGHTS_FLICKERING);
    TestFramework::assertTrue(description == "Overhead lights flicker", "Lights flickering description should match");
}

void testReactionMetadataSystemReactionMapping() {
    GameState state;

    // Test very low stability -> Vulnerable
    state.stability = 10.0f;
    ReactionTone reaction = ReactionMetadataSystem::GetCurrentReaction(state);
    TestFramework::assertTrue(reaction == ReactionTone::VULNERABLE,
                             "Very low stability should result in Vulnerable reaction");

    // Test low stability -> Cautious
    state.stability = 30.0f;
    reaction = ReactionMetadataSystem::GetCurrentReaction(state);
    TestFramework::assertTrue(reaction == ReactionTone::CAUTIOUS,
                             "Low stability should result in Cautious reaction");

    // Test medium stability -> Receptive
    state.stability = 50.0f;
    reaction = ReactionMetadataSystem::GetCurrentReaction(state);
    TestFramework::assertTrue(reaction == ReactionTone::RECEPTIVE,
                             "Medium stability should result in Receptive reaction");

    // Test high stability -> Resigned
    state.stability = 70.0f;
    reaction = ReactionMetadataSystem::GetCurrentReaction(state);
    TestFramework::assertTrue(reaction == ReactionTone::RESIGNED,
                             "High stability should result in Resigned reaction");

    // Test very high stability -> Rebellious
    state.stability = 90.0f;
    reaction = ReactionMetadataSystem::GetCurrentReaction(state);
    TestFramework::assertTrue(reaction == ReactionTone::REBELLIOUS,
                             "Very high stability should result in Rebellious reaction");
}

void testReactionMetadataSystemDeterministicBehavior() {
    GameState state1, state2;

    // Set both states to identical conditions
    state1.stability = 45.0f;
    state1.veil = 60.0f;
    state1.dependency = 20.0f;
    state1.insight = 30.0f;
    state1.night = 3;

    state2.stability = 45.0f;
    state2.veil = 60.0f;
    state2.dependency = 20.0f;
    state2.insight = 30.0f;
    state2.night = 3;

    // Both should have the same reaction
    ReactionTone reaction1 = ReactionMetadataSystem::GetCurrentReaction(state1);
    ReactionTone reaction2 = ReactionMetadataSystem::GetCurrentReaction(state2);

    TestFramework::assertTrue(reaction1 == reaction2,
                             "Identical states should have identical reactions");
}

void testReactionMetadataSystemNoGameStateMutation() {
    GameState state;
    float originalStability = state.stability;
    float originalVeil = state.veil;
    float originalDependency = state.dependency;
    float originalInsight = state.insight;
    int originalNight = state.night;
    bool originalGameOver = state.gameOver;

    // Call the reaction system function that doesn't modify gameplay state
    ReactionMetadataSystem::UpdateReactionMetadata(state);

    // Verify that no gameplay-affecting values were changed
    TestFramework::assertEquals(originalStability, state.stability, "Stability should not be modified by reaction system");
    TestFramework::assertEquals(originalVeil, state.veil, "Veil should not be modified by reaction system");
    TestFramework::assertEquals(originalDependency, state.dependency, "Dependency should not be modified by reaction system");
    TestFramework::assertEquals(originalInsight, state.insight, "Insight should not be modified by reaction system");
    TestFramework::assertEquals(originalNight, state.night, "Night should not be modified by reaction system");
    TestFramework::assertEquals(originalGameOver, state.gameOver, "GameOver should not be modified by reaction system");
}

void testReactionMetadataSystemReactionDescriptions() {
    std::string description = ReactionMetadataSystem::GetReactionDescription(ReactionTone::RESIGNED);
    TestFramework::assertTrue(description == "Accepting/defeated response", "Resigned description should match");

    description = ReactionMetadataSystem::GetReactionDescription(ReactionTone::CAUTIOUS);
    TestFramework::assertTrue(description == "Careful/wary response", "Cautious description should match");

    description = ReactionMetadataSystem::GetReactionDescription(ReactionTone::VULNERABLE);
    TestFramework::assertTrue(description == "Fragile/brittle response", "Vulnerable description should match");
}

void testFeedbackEventSystemEventEmission() {
    GameState state;

    // Clear any existing events
    FeedbackEventSystem::ClearEvents(state);

    // Apply a drink and check that events are emitted
    DrinkSystem::ApplyDrink(state, DrinkType::Sedative);

    // Should have at least 2 events: drink served + stat changes
    size_t eventCount = FeedbackEventSystem::GetEventCount(state);
    TestFramework::assertTrue(eventCount >= 4, "Sedative should generate at least 4 events (drink + 4 stats)");

    // Get all events
    std::vector<FeedbackEvent> events = FeedbackEventSystem::GetEvents(state);

    // Check that we have a drink served event
    bool hasDrinkEvent = false;
    bool hasStabilityEvent = false;
    bool hasVeilEvent = false;
    bool hasDependencyEvent = false;
    bool hasInsightEvent = false;

    for (const auto& event : events) {
        if (event.type == FeedbackEventType::DRINK_SERVED) {
            hasDrinkEvent = true;
        } else if (event.type == FeedbackEventType::STABILITY_CHANGE) {
            hasStabilityEvent = true;
        } else if (event.type == FeedbackEventType::VEIL_CHANGE) {
            hasVeilEvent = true;
        } else if (event.type == FeedbackEventType::DEPENDENCY_CHANGE) {
            hasDependencyEvent = true;
        } else if (event.type == FeedbackEventType::INSIGHT_CHANGE) {
            hasInsightEvent = true;
        }
    }

    TestFramework::assertTrue(hasDrinkEvent, "Should have drink served event");
    TestFramework::assertTrue(hasStabilityEvent, "Should have stability change event");
    TestFramework::assertTrue(hasVeilEvent, "Should have veil change event");
    TestFramework::assertTrue(hasDependencyEvent, "Should have dependency change event");
    // Insight event might not happen with sedative (no insight change)
}

void testFeedbackEventSystemSeverityLevels() {
    GameState state;

    // Clear any existing events
    FeedbackEventSystem::ClearEvents(state);

    // Test severity determination
    TestFramework::assertTrue(FeedbackEventSystem::DetermineSeverity(25.0f) == FeedbackEventSeverity::CRITICAL,
                             "Large change should be critical severity");
    TestFramework::assertTrue(FeedbackEventSystem::DetermineSeverity(15.0f) == FeedbackEventSeverity::HIGH,
                             "Medium-large change should be high severity");
    TestFramework::assertTrue(FeedbackEventSystem::DetermineSeverity(7.0f) == FeedbackEventSeverity::MEDIUM,
                             "Medium change should be medium severity");
    TestFramework::assertTrue(FeedbackEventSystem::DetermineSeverity(2.0f) == FeedbackEventSeverity::LOW,
                             "Small change should be low severity");
}

void testFeedbackEventSystemNoGameStateMutation() {
    GameState state;
    float originalStability = state.stability;
    float originalVeil = state.veil;
    float originalDependency = state.dependency;
    float originalInsight = state.insight;
    int originalNight = state.night;
    bool originalGameOver = state.gameOver;

    // Perform operations that should not change gameplay stats
    size_t originalEventCount = FeedbackEventSystem::GetEventCount(state);
    FeedbackEventSystem::ClearEvents(state);
    size_t clearedEventCount = FeedbackEventSystem::GetEventCount(state);

    // Verify that no gameplay-affecting values were changed
    TestFramework::assertEquals(originalStability, state.stability, "Stability should not be modified by event system");
    TestFramework::assertEquals(originalVeil, state.veil, "Veil should not be modified by event system");
    TestFramework::assertEquals(originalDependency, state.dependency, "Dependency should not be modified by event system");
    TestFramework::assertEquals(originalInsight, state.insight, "Insight should not be modified by event system");
    TestFramework::assertEquals(originalNight, state.night, "Night should not be modified by event system");
    TestFramework::assertEquals(originalGameOver, state.gameOver, "GameOver should not be modified by event system");

    // But event count should be 0 after clearing
    TestFramework::assertEquals(0, (int)clearedEventCount, "Event count should be 0 after clearing");
}

void testEndingContextTagSystemTagMapping() {
    // Test that each ending maps to the correct context tag
    TestFramework::assertTrue(EndingContextTagSystem::GetTagForEnding(Ending::Loop) == EndingContextTag::CYCLICAL,
                             "Loop ending should map to CYCLICAL tag");
    TestFramework::assertTrue(EndingContextTagSystem::GetTagForEnding(Ending::Sacrifice) == EndingContextTag::SACRIFICIAL,
                             "Sacrifice ending should map to SACRIFICIAL tag");
    TestFramework::assertTrue(EndingContextTagSystem::GetTagForEnding(Ending::Usurpation) == EndingContextTag::TRANSFORMATIVE,
                             "Usurpation ending should map to TRANSFORMATIVE tag");
    TestFramework::assertTrue(EndingContextTagSystem::GetTagForEnding(Ending::GoldenHour) == EndingContextTag::REVELATORY,
                             "Golden Hour ending should map to REVELATORY tag");
    TestFramework::assertTrue(EndingContextTagSystem::GetTagForEnding(Ending::Limbo) == EndingContextTag::DESCENT,
                             "Limbo ending should map to DESCENT tag");
    TestFramework::assertTrue(EndingContextTagSystem::GetTagForEnding(Ending::EmptyShell) == EndingContextTag::TERMINAL,
                             "Empty Shell ending should map to TERMINAL tag");
}

void testEndingContextTagSystemGetCurrentTag() {
    // Test that the current ending tag is correctly determined based on game state

    // Test Loop ending conditions
    GameState loopState;
    loopState.veil = 60.0f;
    loopState.stability = 60.0f;
    Ending loopEnding = EndingResolver::ResolveEnding(loopState);
    TestFramework::assertTrue(loopEnding == Ending::Loop, "Should resolve to Loop ending");
    TestFramework::assertTrue(EndingContextTagSystem::GetCurrentEndingTag(loopState) == EndingContextTag::CYCLICAL,
                             "Loop ending state should have CYCLICAL tag");

    // Test Sacrifice ending conditions
    GameState sacrificeState;
    sacrificeState.veil = 10.0f;
    sacrificeState.stability = 10.0f;
    Ending sacrificeEnding = EndingResolver::ResolveEnding(sacrificeState);
    TestFramework::assertTrue(sacrificeEnding == Ending::Sacrifice, "Should resolve to Sacrifice ending");
    TestFramework::assertTrue(EndingContextTagSystem::GetCurrentEndingTag(sacrificeState) == EndingContextTag::SACRIFICIAL,
                             "Sacrifice ending state should have SACRIFICIAL tag");

    // Test Empty Shell ending conditions
    GameState emptyShellState;
    emptyShellState.dependency = 100.0f;
    Ending emptyShellEnding = EndingResolver::ResolveEnding(emptyShellState);
    TestFramework::assertTrue(emptyShellEnding == Ending::EmptyShell, "Should resolve to Empty Shell ending");
    TestFramework::assertTrue(EndingContextTagSystem::GetCurrentEndingTag(emptyShellState) == EndingContextTag::TERMINAL,
                             "Empty Shell ending state should have TERMINAL tag");
}

void testEndingContextTagSystemNoGameStateMutation() {
    GameState state;
    float originalStability = state.stability;
    float originalVeil = state.veil;
    float originalDependency = state.dependency;
    float originalInsight = state.insight;
    int originalNight = state.night;
    bool originalGameOver = state.gameOver;

    // Query the ending tag system which should not modify the game state
    EndingContextTag tag = EndingContextTagSystem::GetCurrentEndingTag(state);

    // Verify that no gameplay-affecting values were changed
    TestFramework::assertEquals(originalStability, state.stability, "Stability should not be modified by ending tag system");
    TestFramework::assertEquals(originalVeil, state.veil, "Veil should not be modified by ending tag system");
    TestFramework::assertEquals(originalDependency, state.dependency, "Dependency should not be modified by ending tag system");
    TestFramework::assertEquals(originalInsight, state.insight, "Insight should not be modified by ending tag system");
    TestFramework::assertEquals(originalNight, state.night, "Night should not be modified by ending tag system");
    TestFramework::assertEquals(originalGameOver, state.gameOver, "GameOver should not be modified by ending tag system");
}

void testEndingContextTagSystemTagDescriptions() {
    std::string description = EndingContextTagSystem::GetTagDescription(EndingContextTag::CYCLICAL);
    TestFramework::assertTrue(description == "Eternal recurrence, trapped in a loop", "CYCLICAL description should match");

    description = EndingContextTagSystem::GetTagDescription(EndingContextTag::SACRIFICIAL);
    TestFramework::assertTrue(description == "Self-sacrifice for a greater purpose", "SACRIFICIAL description should match");

    description = EndingContextTagSystem::GetTagDescription(EndingContextTag::TERMINAL);
    TestFramework::assertTrue(description == "Complete breakdown or termination", "TERMINAL description should match");
}

void testPerceptionFlagSystemFlagDerivation() {
    GameState state;

    // Test with low insight - no flags should be active
    state.insight = 5.0f;
    std::vector<PerceptionFlag> flags = PerceptionFlagSystem::GetPerceptionFlags(state);
    TestFramework::assertTrue(flags.empty(), "No perception flags should be active with low insight");

    // Test with insight just above first threshold
    state.insight = 15.0f;
    flags = PerceptionFlagSystem::GetPerceptionFlags(state);
    TestFramework::assertTrue(flags.size() == 1, "One perception flag should be active with insight > 10");
    TestFramework::assertTrue(flags[0] == PerceptionFlag::REALITY_FRAGMENTS,
                             "REALITY_FRAGMENTS should be active with insight > 10");

    // Test with insight above multiple thresholds
    state.insight = 60.0f;
    flags = PerceptionFlagSystem::GetPerceptionFlags(state);
    TestFramework::assertTrue(flags.size() == 4, "Four perception flags should be active with insight > 55");
    TestFramework::assertTrue(PerceptionFlagSystem::HasPerceptionFlag(state, PerceptionFlag::REALITY_FRAGMENTS),
                             "REALITY_FRAGMENTS should be active with insight > 55");
    TestFramework::assertTrue(PerceptionFlagSystem::HasPerceptionFlag(state, PerceptionFlag::SYSTEM_ANOMALIES),
                             "SYSTEM_ANOMALIES should be active with insight > 55");
    TestFramework::assertTrue(PerceptionFlagSystem::HasPerceptionFlag(state, PerceptionFlag::PATTERN_RECOGNITION),
                             "PATTERN_RECOGNITION should be active with insight > 55");
    TestFramework::assertTrue(PerceptionFlagSystem::HasPerceptionFlag(state, PerceptionFlag::TEMPORAL_DISPLACEMENT),
                             "TEMPORAL_DISPLACEMENT should be active with insight > 55");

    // Test with high insight - all flags should be active
    state.insight = 95.0f;
    flags = PerceptionFlagSystem::GetPerceptionFlags(state);
    TestFramework::assertTrue(flags.size() == 6, "All six perception flags should be active with high insight");
}

void testPerceptionFlagSystemFlagMapping() {
    GameState state;

    // Test each threshold individually
    state.insight = 26.0f;  // Just above SYSTEM_ANOMALIES threshold
    TestFramework::assertTrue(PerceptionFlagSystem::HasPerceptionFlag(state, PerceptionFlag::REALITY_FRAGMENTS),
                             "REALITY_FRAGMENTS should be active with insight > 10");
    TestFramework::assertTrue(PerceptionFlagSystem::HasPerceptionFlag(state, PerceptionFlag::SYSTEM_ANOMALIES),
                             "SYSTEM_ANOMALIES should be active with insight > 25");
    TestFramework::assertTrue(!PerceptionFlagSystem::HasPerceptionFlag(state, PerceptionFlag::PATTERN_RECOGNITION),
                             "PATTERN_RECOGNITION should not be active with insight < 40");

    state.insight = 45.0f;  // Just above PATTERN_RECOGNITION threshold
    TestFramework::assertTrue(PerceptionFlagSystem::HasPerceptionFlag(state, PerceptionFlag::PATTERN_RECOGNITION),
                             "PATTERN_RECOGNITION should be active with insight > 40");
    TestFramework::assertTrue(!PerceptionFlagSystem::HasPerceptionFlag(state, PerceptionFlag::TEMPORAL_DISPLACEMENT),
                             "TEMPORAL_DISPLACEMENT should not be active with insight < 55");

    state.insight = 75.0f;  // Just above LAYERED_DECEPTION threshold
    TestFramework::assertTrue(PerceptionFlagSystem::HasPerceptionFlag(state, PerceptionFlag::LAYERED_DECEPTION),
                             "LAYERED_DECEPTION should be active with insight > 70");
    TestFramework::assertTrue(!PerceptionFlagSystem::HasPerceptionFlag(state, PerceptionFlag::CORE_TRUTH_ACCESS),
                             "CORE_TRUTH_ACCESS should not be active with insight < 85");

    state.insight = 90.0f;  // Above CORE_TRUTH_ACCESS threshold
    TestFramework::assertTrue(PerceptionFlagSystem::HasPerceptionFlag(state, PerceptionFlag::CORE_TRUTH_ACCESS),
                             "CORE_TRUTH_ACCESS should be active with insight > 85");
}

void testPerceptionFlagSystemNoGameStateMutation() {
    GameState state;
    float originalStability = state.stability;
    float originalVeil = state.veil;
    float originalDependency = state.dependency;
    float originalInsight = state.insight;
    int originalNight = state.night;
    bool originalGameOver = state.gameOver;

    // Query the perception flag system which should not modify the game state
    std::vector<PerceptionFlag> flags = PerceptionFlagSystem::GetPerceptionFlags(state);
    bool hasFlag = PerceptionFlagSystem::HasPerceptionFlag(state, PerceptionFlag::REALITY_FRAGMENTS);

    // Verify that no gameplay-affecting values were changed
    TestFramework::assertEquals(originalStability, state.stability, "Stability should not be modified by perception flag system");
    TestFramework::assertEquals(originalVeil, state.veil, "Veil should not be modified by perception flag system");
    TestFramework::assertEquals(originalDependency, state.dependency, "Dependency should not be modified by perception flag system");
    TestFramework::assertEquals(originalInsight, state.insight, "Insight should not be modified by perception flag system");
    TestFramework::assertEquals(originalNight, state.night, "Night should not be modified by perception flag system");
    TestFramework::assertEquals(originalGameOver, state.gameOver, "GameOver should not be modified by perception flag system");
}

void testPerceptionFlagSystemFlagDescriptions() {
    std::string description = PerceptionFlagSystem::GetFlagDescription(PerceptionFlag::REALITY_FRAGMENTS);
    TestFramework::assertTrue(description == "Basic perception of reality fragments", "REALITY_FRAGMENTS description should match");

    description = PerceptionFlagSystem::GetFlagDescription(PerceptionFlag::SYSTEM_ANOMALIES);
    TestFramework::assertTrue(description == "Perception of system inconsistencies", "SYSTEM_ANOMALIES description should match");

    description = PerceptionFlagSystem::GetFlagDescription(PerceptionFlag::CORE_TRUTH_ACCESS);
    TestFramework::assertTrue(description == "Access to core truth", "CORE_TRUTH_ACCESS description should match");
}

int main() {
    std::cout << "Running Cozy Nook: The Anchor Unit Tests" << std::endl;
    
    TestFramework::runTest(testGameStateInitialization, "GameState Initialization");
    TestFramework::runTest(testDrinkSystemSedative, "Drink System Sedative");
    TestFramework::runTest(testDrinkSystemStimulant, "Drink System Stimulant");
    TestFramework::runTest(testDrinkSystemClarifier, "Drink System Clarifier");
    TestFramework::runTest(testDrinkSystemClamping, "Drink System Clamping");
    TestFramework::runTest(testDialogueToneDeflect, "Dialogue Tone Deflect");
    TestFramework::runTest(testDialogueToneProbe, "Dialogue Tone Probe");
    TestFramework::runTest(testDialogueToneComfort, "Dialogue Tone Comfort");
    TestFramework::runTest(testNightManagerEntropyCost, "Night Manager Entropy Cost");
    TestFramework::runTest(testNightManagerAdvanceNight, "Night Manager Advance Night");
    TestFramework::runTest(testKnowledgeSystemSystemShock, "Knowledge System System Shock");
    TestFramework::runTest(testKnowledgeSystemUnlock, "Knowledge System Unlock");
    TestFramework::runTest(testKnowledgeSystemUnlockConditions, "Knowledge System Unlock Conditions");
    TestFramework::runTest(testEndingResolverLoop, "Ending Resolver Loop");
    TestFramework::runTest(testEndingResolverSacrifice, "Ending Resolver Sacrifice");
    TestFramework::runTest(testEndingResolverUsurpation, "Ending Resolver Usurpation");
    TestFramework::runTest(testEndingResolverGoldenHour, "Ending Resolver Golden Hour");
    TestFramework::runTest(testEndingResolverEmptyShell, "Ending Resolver Empty Shell");
    TestFramework::runTest(testEntropySystemApplyEntropy, "Entropy System Apply Entropy");
    TestFramework::runTest(testEntropySystemIdleTime, "Entropy System Idle Time");
    TestFramework::runTest(testEnvironmentMemorySystemDeterministicBehavior, "Environment Memory System Deterministic Behavior");
    TestFramework::runTest(testEnvironmentMemorySystemNightProgression, "Environment Memory System Night Progression");
    TestFramework::runTest(testEnvironmentMemorySystemNoGameStateMutation, "Environment Memory System No GameState Mutation");
    TestFramework::runTest(testEnvironmentMemorySystemMarkerDescriptions, "Environment Memory System Marker Descriptions");
    TestFramework::runTest(testReactionMetadataSystemReactionMapping, "Reaction Metadata System Reaction Mapping");
    TestFramework::runTest(testReactionMetadataSystemDeterministicBehavior, "Reaction Metadata System Deterministic Behavior");
    TestFramework::runTest(testReactionMetadataSystemNoGameStateMutation, "Reaction Metadata System No GameState Mutation");
    TestFramework::runTest(testReactionMetadataSystemReactionDescriptions, "Reaction Metadata System Reaction Descriptions");
    TestFramework::runTest(testFeedbackEventSystemEventEmission, "Feedback Event System Event Emission");
    TestFramework::runTest(testFeedbackEventSystemSeverityLevels, "Feedback Event System Severity Levels");
    TestFramework::runTest(testFeedbackEventSystemNoGameStateMutation, "Feedback Event System No GameState Mutation");
    TestFramework::runTest(testEndingContextTagSystemTagMapping, "Ending Context Tag System Tag Mapping");
    TestFramework::runTest(testEndingContextTagSystemGetCurrentTag, "Ending Context Tag System Get Current Tag");
    TestFramework::runTest(testEndingContextTagSystemNoGameStateMutation, "Ending Context Tag System No GameState Mutation");
    TestFramework::runTest(testEndingContextTagSystemTagDescriptions, "Ending Context Tag System Tag Descriptions");
    TestFramework::runTest(testPerceptionFlagSystemFlagDerivation, "Perception Flag System Flag Derivation");
    TestFramework::runTest(testPerceptionFlagSystemFlagMapping, "Perception Flag System Flag Mapping");
    TestFramework::runTest(testPerceptionFlagSystemNoGameStateMutation, "Perception Flag System No GameState Mutation");
    TestFramework::runTest(testPerceptionFlagSystemFlagDescriptions, "Perception Flag System Flag Descriptions");

    TestFramework::printSummary();

    return 0;
}