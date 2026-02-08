#ifndef NARRATIVE_FEEDBACK_SYSTEM_H
#define NARRATIVE_FEEDBACK_SYSTEM_H

#include "GameViewModel.h"
#include <string>

class NarrativeFeedbackSystem {
public:
    // Generate narrative description based on the current game state
    static std::string GenerateNarrativeDescription(const GameViewModel& viewModel);
    
    // Generate narrative description for Silas's current state
    static std::string GenerateSilasStateDescription(const GameViewModel& viewModel);
    
    // Generate narrative description for the environment
    static std::string GenerateEnvironmentDescription(const GameViewModel& viewModel);
    
    // Generate narrative description for the current trajectory
    static std::string GenerateTrajectoryDescription(const GameViewModel& viewModel);
    
    // Generate ending-specific narrative description
    static std::string GenerateEndingDescription(const GameViewModel& viewModel);

private:
    // Helper functions for different narrative elements
    static std::string GetStabilityNarrative(float stability);
    static std::string GetVeilNarrative(float veil);
    static std::string GetDependencyNarrative(float dependency);
    static std::string GetInsightNarrative(float insight);
    static std::string GetEnvironmentMarkerNarrative(const std::vector<EnvironmentMarker>& markers);
    static std::string GetPerceptionFlagNarrative(const std::vector<PerceptionFlag>& flags);
};

#endif // NARRATIVE_FEEDBACK_SYSTEM_H