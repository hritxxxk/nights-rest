#ifndef GAME_VIEW_MODEL_H
#define GAME_VIEW_MODEL_H

#include "GameState.h"
#include "EnvironmentMemorySystem.h"
#include "PerceptionFlagSystem.h"
#include <vector>

// Read-only view model for UI presentation
struct GameViewModel {
    int currentNight;
    bool isGameOver;
    Ending currentEnding;
    std::vector<FeedbackEvent> recentEvents;
    std::vector<EnvironmentMarker> activeEnvironmentMarkers;
    std::vector<PerceptionFlag> activePerceptionFlags;

    // Core stats
    float stability;
    float veil;
    float dependency;
    float insight;

    // Knowledge flags
    bool knowsLoop;
    bool knowsOutside;
    bool knowsSelf;
    bool knowsPurpose;

    GameViewModel() :
        currentNight(1),
        isGameOver(false),
        currentEnding(Ending::Loop),
        stability(50.0f),
        veil(50.0f),
        dependency(0.0f),
        insight(0.0f),
        knowsLoop(false),
        knowsOutside(false),
        knowsSelf(false),
        knowsPurpose(false)
    {}
};

#endif // GAME_VIEW_MODEL_H