#ifndef FEEDBACK_EVENT_SYSTEM_H
#define FEEDBACK_EVENT_SYSTEM_H

#include "GameState.h"

class FeedbackEventSystem {
public:
    // Add an event to the log
    static void AddEvent(GameState& state, const FeedbackEvent& event);

    // Get all events from the log
    static std::vector<FeedbackEvent> GetEvents(const GameState& state);

    // Clear all events
    static void ClearEvents(GameState& state);

    // Get count of events
    static size_t GetEventCount(const GameState& state);

    // Determine severity based on magnitude of change
    static FeedbackEventSeverity DetermineSeverity(float changeMagnitude);

    // Get description for an event
    static std::string GetEventDescription(FeedbackEventType type, float valueBefore, float valueAfter);
};

#endif // FEEDBACK_EVENT_SYSTEM_H