#include "PolicySimulator.h"
#include <iostream>
#include <filesystem>
#include <map>

int main() {
    std::cout << "Cozy Nook: The Anchor - Policy-Based State Space Explorer" << std::endl;
    std::cout << "Running comprehensive policy simulation to ensure all endings appear at least 5 times..." << std::endl;

    PolicySimulator simulator;

    // Run multiple rounds of policy grid simulation until we have at least 5 of each ending
    std::vector<PolicyRunResult> allResults;
    std::map<Ending, int> endingCounts;
    const int MIN_ENDINGS_REQUIRED = 5;

    int round = 1;
    while (true) {
        std::cout << "\n--- Round " << round << " ---" << std::endl;

        // Run the policy grid simulation for this round
        std::vector<PolicyRunResult> roundResults = simulator.RunPolicyGridSimulation();
        allResults.insert(allResults.end(), roundResults.begin(), roundResults.end());

        // Update ending counts
        for (const auto& result : roundResults) {
            endingCounts[result.ending]++;
        }

        // Check if we have at least 5 of each ending
        bool allEndingsMet = true;
        for (int endingInt = static_cast<int>(Ending::Loop); endingInt <= static_cast<int>(Ending::EmptyShell); endingInt++) {
            Ending ending = static_cast<Ending>(endingInt);
            if (endingCounts[ending] < MIN_ENDINGS_REQUIRED) {
                allEndingsMet = false;
                break;
            }
        }

        // Print current counts
        std::cout << "Current ending counts:" << std::endl;
        for (int endingInt = static_cast<int>(Ending::Loop); endingInt <= static_cast<int>(Ending::EmptyShell); endingInt++) {
            Ending ending = static_cast<Ending>(endingInt);
            std::cout << "  " << endingInt << ": " << endingCounts[ending] << std::endl;
        }

        if (allEndingsMet) {
            std::cout << "\nAll endings have at least " << MIN_ENDINGS_REQUIRED << " occurrences!" << std::endl;
            break;
        }

        round++;

        // Safety check to prevent infinite loops
        if (round > 20) {
            std::cout << "\nReached maximum rounds (20). Stopping to prevent infinite loop." << std::endl;
            break;
        }
    }

    // Generate aggregated outputs
    simulator.GenerateAggregatedOutputs(allResults);

    // Create archives directory if it doesn't exist
    std::filesystem::create_directories("archives");

    // Export results to CSV
    simulator.ExportResultsToCSV(allResults, "archives/policy_simulation_results.csv");

    std::cout << "Comprehensive policy simulation complete!" << std::endl;
    std::cout << "Total runs: " << allResults.size() << std::endl;
    std::cout << "Results saved to archives/policy_simulation_results.csv" << std::endl;

    return 0;
}