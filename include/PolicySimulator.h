#ifndef POLICY_SIMULATOR_H
#define POLICY_SIMULATOR_H

#include "CozyNookGame.h"
#include "GameViewModel.h"
#include <vector>
#include <string>
#include <map>

// Policy types
enum class PolicyType {
    SafetySeeking,
    RiskSeeking,
    TruthSeeking,
    MixedAdaptive
};

// Policy parameters structure
struct PolicyParams {
    float sedativeWeight;      // Preference for sedative drinks
    float stimulantWeight;     // Preference for stimulant drinks
    float clarifierWeight;     // Preference for clarifier drinks
    float deflectWeight;       // Preference for deflect tone
    float probeWeight;         // Preference for probe tone
    float comfortWeight;       // Preference for comfort tone
    float stabilityThreshold;  // Threshold for using comfort when stability is low
    float insightThreshold;    // Threshold for risk-taking based on insight
};

// Structure to hold snapshot data for a single night
struct NightSnapshot {
    int nightNumber;
    std::string narrativeStateLabel;
    std::vector<std::string> unlockedFlags;
    std::string estimatedEndingTrajectory;
};

// Structure to hold run results
struct PolicyRunResult {
    PolicyType policyType;
    PolicyParams params;
    std::vector<NightSnapshot> snapshots;
    Ending ending;
    int nightsSurvived;
};

class PolicySimulator {
public:
    PolicySimulator();
    
    // Run simulation with a specific policy
    PolicyRunResult RunPolicySimulation(const PolicyParams& params);
    
    // Generate policy parameters based on grid sampling
    std::vector<PolicyParams> GeneratePolicyGrid();
    
    // Run multiple simulations across policy grid
    std::vector<PolicyRunResult> RunPolicyGridSimulation();
    
    // Generate aggregated outputs
    void GenerateAggregatedOutputs(const std::vector<PolicyRunResult>& results);
    
    // Export results to CSV format
    void ExportResultsToCSV(const std::vector<PolicyRunResult>& results, const std::string& filename);

private:
    // Determine drink choice based on policy
    DrinkType SelectDrink(const GameViewModel& viewModel, const PolicyParams& params);
    
    // Determine tone choice based on policy
    DialogueTone SelectTone(const GameViewModel& viewModel, const PolicyParams& params);
    
    // Generate narrative state label based on game state
    std::string GenerateNarrativeStateLabel(const GameViewModel& viewModel);
    
    // Estimate ending trajectory based on current state
    std::string EstimateEndingTrajectory(const GameViewModel& viewModel);
    
    // Get unlocked flags as strings
    std::vector<std::string> GetUnlockedFlags(const GameViewModel& viewModel);
};

#endif // POLICY_SIMULATOR_H