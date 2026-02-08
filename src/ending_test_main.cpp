#include "PolicySimulator.h"
#include <iostream>
#include <filesystem>

int main() {
    std::cout << "Cozy Nook: The Anchor - Ending Verification Test" << std::endl;
    
    PolicySimulator simulator;
    
    // Create a minimal test to see if all endings are possible
    std::map<Ending, int> endingCounts;
    
    // Test with extreme policies to try to achieve all endings
    std::vector<PolicyParams> testPolicies;
    
    // Pure sedative/comfort policy (should lead to Loop or Empty Shell)
    PolicyParams pureSedative;
    pureSedative.sedativeWeight = 1.0f;
    pureSedative.stimulantWeight = 0.0f;
    pureSedative.clarifierWeight = 0.0f;
    pureSedative.deflectWeight = 0.8f;
    pureSedative.probeWeight = 0.1f;
    pureSedative.comfortWeight = 0.1f;
    pureSedative.stabilityThreshold = 0.7f;
    pureSedative.insightThreshold = 0.1f;
    testPolicies.push_back(pureSedative);
    
    // Pure stimulant/probe policy (should lead to Sacrifice)
    PolicyParams pureStimulant;
    pureStimulant.sedativeWeight = 0.0f;
    pureStimulant.stimulantWeight = 1.0f;
    pureStimulant.clarifierWeight = 0.0f;
    pureStimulant.deflectWeight = 0.1f;
    pureStimulant.probeWeight = 0.8f;
    pureStimulant.comfortWeight = 0.1f;
    pureStimulant.stabilityThreshold = 0.1f;
    pureStimulant.insightThreshold = 0.8f;
    testPolicies.push_back(pureStimulant);
    
    // Run each policy multiple times to see if rare endings appear
    for (int run = 0; run < 10; run++) {
        for (const auto& params : testPolicies) {
            PolicyRunResult result = simulator.RunPolicySimulation(params);
            endingCounts[result.ending]++;
        }
    }
    
    std::cout << "Ending counts from extreme policies:" << std::endl;
    for (int endingInt = static_cast<int>(Ending::Loop); endingInt <= static_cast<int>(Ending::EmptyShell); endingInt++) {
        Ending ending = static_cast<Ending>(endingInt);
        std::cout << "  " << endingInt << ": " << endingCounts[ending] << std::endl;
    }
    
    // Run the comprehensive simulation anyway
    std::cout << "\nRunning comprehensive policy simulation..." << std::endl;
    
    // Run multiple rounds of policy grid simulation
    std::vector<PolicyRunResult> allResults;
    int round = 1;
    const int maxRounds = 5;  // Limit rounds for this test
    
    for (round = 1; round <= maxRounds; round++) {
        std::cout << "\n--- Round " << round << " ---" << std::endl;
        
        // Run the policy grid simulation for this round
        std::vector<PolicyRunResult> roundResults = simulator.RunPolicyGridSimulation();
        allResults.insert(allResults.end(), roundResults.begin(), roundResults.end());
    }
    
    // Generate aggregated outputs
    simulator.GenerateAggregatedOutputs(allResults);
    
    // Create archives directory if it doesn't exist
    std::filesystem::create_directories("archives");
    
    // Export results to CSV
    simulator.ExportResultsToCSV(allResults, "archives/policy_simulation_results.csv");
    
    std::cout << "Policy simulation complete!" << std::endl;
    std::cout << "Total runs: " << allResults.size() << std::endl;
    std::cout << "Results saved to archives/policy_simulation_results.csv" << std::endl;
    
    return 0;
}