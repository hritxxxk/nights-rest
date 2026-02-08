#include "FeedbackEventSystem.h"
#include <cmath>

void FeedbackEventSystem::AddEvent(GameState& state, const FeedbackEvent& event) {
    // Add the event to the state's event log
    state.eventLog.push_back(event);
}

std::vector<FeedbackEvent> FeedbackEventSystem::GetEvents(const GameState& state) {
    // Return a copy of the event log
    return state.eventLog;
}

void FeedbackEventSystem::ClearEvents(GameState& state) {
    // Clear the event log
    state.eventLog.clear();
}

size_t FeedbackEventSystem::GetEventCount(const GameState& state) {
    // Return the number of events in the log
    return state.eventLog.size();
}

FeedbackEventSeverity FeedbackEventSystem::DetermineSeverity(float changeMagnitude) {
    float absChange = std::abs(changeMagnitude);

    if (absChange >= 20.0f) {
        return FeedbackEventSeverity::CRITICAL;
    } else if (absChange >= 10.0f) {
        return FeedbackEventSeverity::HIGH;
    } else if (absChange >= 5.0f) {
        return FeedbackEventSeverity::MEDIUM;
    } else {
        return FeedbackEventSeverity::LOW;
    }
}

std::string FeedbackEventSystem::GetEventDescription(FeedbackEventType type, float valueBefore, float valueAfter) {
    float change = valueAfter - valueBefore;

    switch (type) {
        case FeedbackEventType::DRINK_SERVED:
            return "Drink served to Silas";
        case FeedbackEventType::STABILITY_CHANGE:
            return "Stability changed: " + std::to_string(valueBefore) + " -> " + std::to_string(valueAfter) +
                   " (" + (change >= 0 ? "+" : "") + std::to_string(change) + ")";
        case FeedbackEventType::VEIL_CHANGE:
            return "Veil changed: " + std::to_string(valueBefore) + " -> " + std::to_string(valueAfter) +
                   " (" + (change >= 0 ? "+" : "") + std::to_string(change) + ")";
        case FeedbackEventType::DEPENDENCY_CHANGE:
            return "Dependency changed: " + std::to_string(valueBefore) + " -> " + std::to_string(valueAfter) +
                   " (" + (change >= 0 ? "+" : "") + std::to_string(change) + ")";
        case FeedbackEventType::INSIGHT_CHANGE:
            return "Insight changed: " + std::to_string(valueBefore) + " -> " + std::to_string(valueAfter) +
                   " (" + (change >= 0 ? "+" : "") + std::to_string(change) + ")";
        default:
            return "Unknown event";
    }
}