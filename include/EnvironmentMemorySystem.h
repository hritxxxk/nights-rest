#ifndef ENVIRONMENT_MEMORY_SYSTEM_H
#define ENVIRONMENT_MEMORY_SYSTEM_H

#include "GameState.h"
#include <vector>
#include <string>

// Enum for environment markers that represent visual/environmental changes
// These are metadata only and do not affect gameplay
enum class EnvironmentMarker {
    WINDOW_FOGGY,           // Window view becomes obscured
    BOTTLES_WORN,          // Bottles show wear and tear
    LIGHTS_FLICKERING,     // Overhead lights flicker
    WALLS_PEELING,         // Wallpaper or walls show deterioration
    COUNTER_CLUTTERED,     // Bar counter accumulates debris
    MIRROR_DISTORTED,      // Mirror shows distortions
    FURNITURE_SHIFTED,     // Furniture becomes disheveled
    AMBIENT_CHANGED        // Background sounds change
};

class EnvironmentMemorySystem {
public:
    // Update environment markers based on current game state
    // This function does not modify the game state, only updates markers
    static void UpdateEnvironmentMarkers(GameState& state);
    
    // Query if a specific environment marker is active
    static bool IsMarkerActive(const GameState& state, EnvironmentMarker marker);
    
    // Get all active environment markers
    static std::vector<EnvironmentMarker> GetActiveMarkers(const GameState& state);
    
    // Get description of an environment marker
    static std::string GetMarkerDescription(EnvironmentMarker marker);

private:
    // Helper function to determine which markers should be active based on night and state
    static void DetermineActiveMarkers(const GameState& state, std::vector<EnvironmentMarker>& activeMarkers);
};

#endif // ENVIRONMENT_MEMORY_SYSTEM_H