#include "EnvironmentMemorySystem.h"

void EnvironmentMemorySystem::UpdateEnvironmentMarkers(GameState& state) {
    // This function updates environment markers based on the current state
    // but does NOT modify any gameplay-affecting values in the GameState
    // The markers are purely metadata for potential UI/rendering systems
    
    // In a headless system, we're just maintaining these markers as part of the state
    // They don't affect gameplay outcomes but can be queried by UI systems
    
    // The markers are determined based on the current night and other state values
    // but they don't modify any gameplay stats
}

bool EnvironmentMemorySystem::IsMarkerActive(const GameState& state, EnvironmentMarker marker) {
    std::vector<EnvironmentMarker> activeMarkers;
    DetermineActiveMarkers(state, activeMarkers);
    
    for (const auto& activeMarker : activeMarkers) {
        if (activeMarker == marker) {
            return true;
        }
    }
    return false;
}

std::vector<EnvironmentMarker> EnvironmentMemorySystem::GetActiveMarkers(const GameState& state) {
    std::vector<EnvironmentMarker> activeMarkers;
    DetermineActiveMarkers(state, activeMarkers);
    return activeMarkers;
}

std::string EnvironmentMemorySystem::GetMarkerDescription(EnvironmentMarker marker) {
    switch (marker) {
        case EnvironmentMarker::WINDOW_FOGGY:
            return "Window view becomes obscured";
        case EnvironmentMarker::BOTTLES_WORN:
            return "Bottles show wear and tear";
        case EnvironmentMarker::LIGHTS_FLICKERING:
            return "Overhead lights flicker";
        case EnvironmentMarker::WALLS_PEELING:
            return "Wallpaper or walls show deterioration";
        case EnvironmentMarker::COUNTER_CLUTTERED:
            return "Bar counter accumulates debris";
        case EnvironmentMarker::MIRROR_DISTORTED:
            return "Mirror shows distortions";
        case EnvironmentMarker::FURNITURE_SHIFTED:
            return "Furniture becomes disheveled";
        case EnvironmentMarker::AMBIENT_CHANGED:
            return "Background sounds change";
        default:
            return "Unknown environment marker";
    }
}

void EnvironmentMemorySystem::DetermineActiveMarkers(const GameState& state, std::vector<EnvironmentMarker>& activeMarkers) {
    activeMarkers.clear();
    
    // Determine which markers should be active based on the current night
    // These are deterministic based on the game state but don't affect gameplay
    
    // Window fogging starts on night 3
    if (state.night >= 3) {
        activeMarkers.push_back(EnvironmentMarker::WINDOW_FOGGY);
    }
    
    // Bottles show wear starting on night 2
    if (state.night >= 2) {
        activeMarkers.push_back(EnvironmentMarker::BOTTLES_WORN);
    }
    
    // Lights start flickering on night 4
    if (state.night >= 4) {
        activeMarkers.push_back(EnvironmentMarker::LIGHTS_FLICKERING);
    }
    
    // Walls start peeling on night 5
    if (state.night >= 5) {
        activeMarkers.push_back(EnvironmentMarker::WALLS_PEELING);
    }
    
    // Counter becomes cluttered on night 2
    if (state.night >= 2) {
        activeMarkers.push_back(EnvironmentMarker::COUNTER_CLUTTERED);
    }
    
    // Mirror distortion starts on night 6
    if (state.night >= 6) {
        activeMarkers.push_back(EnvironmentMarker::MIRROR_DISTORTED);
    }
    
    // Furniture shifts starting on night 3
    if (state.night >= 3) {
        activeMarkers.push_back(EnvironmentMarker::FURNITURE_SHIFTED);
    }
    
    // Ambient changes start on night 4
    if (state.night >= 4) {
        activeMarkers.push_back(EnvironmentMarker::AMBIENT_CHANGED);
    }
}