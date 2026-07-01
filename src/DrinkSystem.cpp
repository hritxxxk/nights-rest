#include "DrinkSystem.h"
#include "FeedbackEventSystem.h"

void DrinkSystem::ApplyDrink(GameState& state, DrinkType drink) {
    // Record original values for event logging
    float originalStability = state.stability;
    float originalVeil = state.veil;
    float originalDependency = state.dependency;
    float originalInsight = state.insight;

    float stabilityDelta = 0.0f;
    float veilDelta = 0.0f;
    float dependencyDelta = 0.0f;
    float insightDelta = 0.0f;

    // Get base effects of the drink
    GetBaseDrinkEffects(drink, stabilityDelta, veilDelta, dependencyDelta, insightDelta);

    // Apply the effects to the state
    state.stability += stabilityDelta;
    state.veil += veilDelta;
    state.dependency += dependencyDelta;
    state.insight += insightDelta;

    // Clamp all values to [0, 100] range
    state.stability = Clamp(state.stability);
    state.veil = Clamp(state.veil);
    state.dependency = Clamp(state.dependency);
    state.insight = Clamp(state.insight);

    // Emit events for the drink being served and stat changes
    // Drink served event
    FeedbackEvent drinkEvent(FeedbackEventType::DRINK_SERVED, FeedbackEventSeverity::LOW, 0.0f, 0.0f,
                             "Drink served: " + std::string(static_cast<int>(drink) == 0 ? "Sedative" :
                                                          static_cast<int>(drink) == 1 ? "Stimulant" : "Clarifier"));
    FeedbackEventSystem::AddEvent(state, drinkEvent);

    // Stability change event if there was a change
    if (originalStability != state.stability) {
        float change = state.stability - originalStability;
        FeedbackEventSeverity severity = FeedbackEventSystem::DetermineSeverity(change);
        std::string desc = FeedbackEventSystem::GetEventDescription(FeedbackEventType::STABILITY_CHANGE,
                                                                   originalStability, state.stability);
        FeedbackEvent stabilityEvent(FeedbackEventType::STABILITY_CHANGE, severity, originalStability, state.stability, desc);
        FeedbackEventSystem::AddEvent(state, stabilityEvent);
    }

    // Veil change event if there was a change
    if (originalVeil != state.veil) {
        float change = state.veil - originalVeil;
        FeedbackEventSeverity severity = FeedbackEventSystem::DetermineSeverity(change);
        std::string desc = FeedbackEventSystem::GetEventDescription(FeedbackEventType::VEIL_CHANGE,
                                                                   originalVeil, state.veil);
        FeedbackEvent veilEvent(FeedbackEventType::VEIL_CHANGE, severity, originalVeil, state.veil, desc);
        FeedbackEventSystem::AddEvent(state, veilEvent);
    }

    // Dependency change event if there was a change
    if (originalDependency != state.dependency) {
        float change = state.dependency - originalDependency;
        FeedbackEventSeverity severity = FeedbackEventSystem::DetermineSeverity(change);
        std::string desc = FeedbackEventSystem::GetEventDescription(FeedbackEventType::DEPENDENCY_CHANGE,
                                                                   originalDependency, state.dependency);
        FeedbackEvent dependencyEvent(FeedbackEventType::DEPENDENCY_CHANGE, severity, originalDependency, state.dependency, desc);
        FeedbackEventSystem::AddEvent(state, dependencyEvent);
    }

    // Insight change event if there was a change
    if (originalInsight != state.insight) {
        float change = state.insight - originalInsight;
        FeedbackEventSeverity severity = FeedbackEventSystem::DetermineSeverity(change);
        std::string desc = FeedbackEventSystem::GetEventDescription(FeedbackEventType::INSIGHT_CHANGE,
                                                                   originalInsight, state.insight);
        FeedbackEvent insightEvent(FeedbackEventType::INSIGHT_CHANGE, severity, originalInsight, state.insight, desc);
        FeedbackEventSystem::AddEvent(state, insightEvent);
    }
}

void DrinkSystem::GetBaseDrinkEffects(DrinkType drink, float& stability, float& veil, float& dependency, float& insight) {
    stability = 0.0f;
    veil = 0.0f;
    dependency = 0.0f;
    insight = 0.0f;
    
    switch (drink) {
        case DrinkType::Sedative:
            stability = 10.0f;  // +Stability (v1.3: was 8)
            veil = 6.0f;        // +Veil (v1.3: was 12)
            dependency = 8.0f;  // +Dependency (cost)
            insight = 0.0f;     // No insight
            break;

        case DrinkType::Stimulant:
            stability = -6.0f;  // -Stability (v1.3: was -8)
            veil = -10.0f;      // -Veil (v1.3: was -4)
            dependency = 0.0f;  // No dependency
            insight = 20.0f;    // +Insight (primary effect)
            break;

        case DrinkType::Clarifier:
            stability = -6.0f;  // -Stability (v1.3: was -12)
            veil = -10.0f;      // -Veil (v1.3: was -6)
            dependency = -40.0f;// -Dependency (primary effect - detox)
            insight = 0.0f;     // No insight
            break;
    }
}

float DrinkSystem::Clamp(float value) {
    if (value < 0.0f) {
        return 0.0f;
    }
    if (value > 100.0f) {
        return 100.0f;
    }
    return value;
}