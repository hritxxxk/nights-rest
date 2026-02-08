#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <cstddef>
#include <vector>
#include <string>

// Enum for feedback event types
enum class FeedbackEventType {
    DRINK_SERVED,
    STABILITY_CHANGE,
    VEIL_CHANGE,
    DEPENDENCY_CHANGE,
    INSIGHT_CHANGE
};

// Enum for severity levels based on magnitude of change
enum class FeedbackEventSeverity {
    LOW,
    MEDIUM,
    HIGH,
    CRITICAL
};

// Structure to hold feedback event information
struct FeedbackEvent {
    FeedbackEventType type;
    FeedbackEventSeverity severity;
    float valueBefore;
    float valueAfter;
    std::string description;

    FeedbackEvent(FeedbackEventType t, FeedbackEventSeverity s, float before, float after, const std::string& desc)
        : type(t), severity(s), valueBefore(before), valueAfter(after), description(desc) {}
};

// Enum for drink types
enum class DrinkType {
    Sedative,
    Stimulant,
    Clarifier
};

// Enum for dialogue tones
enum class DialogueTone {
    Deflect,
    Probe,
    Comfort
};

// Enum for player action types
enum class PlayerActionType {
    ServeDrink,
    Wait
};

// Enum for endings
enum class Ending {
    Loop,        // Ending A: The Eternal Recurrence
    Sacrifice,   // Ending B: The Sacrifice
    Usurpation,  // Ending C: The Usurpation
    GoldenHour,  // Ending D: The Golden Hour
    Limbo,       // Ending E: The Grey Drift
    EmptyShell   // Terminal state: Dependency too high
};

// Main game state structure
struct GameState {
    int night;                  // 1-7
    bool gameOver;
    Ending currentEnding;       // Current ending state

    // Core stats (0-100 range)
    float stability;             // 0-100: Silas's emotional/mental fortitude
    float veil;                  // 0-100: How intact the "Cozy Illusion" is
    float dependency;            // 0-100: Hidden stat - how medicated Silas is
    float insight;               // 0-100: Knowledge gained through Stimulants

    // Knowledge flags
    bool knowsLoop;
    bool knowsOutside;
    bool knowsSelf;
    bool knowsPurpose;

    // Meta
    int drinksServedThisNight;
    float idleTimeSeconds;      // For anti-stall mechanics

    // Event log for observability (does not affect gameplay)
    std::vector<struct FeedbackEvent> eventLog;

    // Constructor to initialize default values
    GameState() :
        night(1),
        gameOver(false),
        currentEnding(Ending::Loop),
        stability(50.0f),
        veil(50.0f),
        dependency(0.0f),
        insight(0.0f),
        knowsLoop(false),
        knowsOutside(false),
        knowsSelf(false),
        knowsPurpose(false),
        drinksServedThisNight(0),
        idleTimeSeconds(0.0f)
    {}
};

#endif // GAME_STATE_H