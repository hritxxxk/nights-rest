#include "PolicySimulator.h"
#include <algorithm>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <iostream>

PolicySimulator::PolicySimulator() {
    // Constructor implementation
}

DrinkType PolicySimulator::SelectDrink(const GameViewModel& viewModel, const PolicyParams& params) {
    // Calculate weights based on policy and current state
    float sedativeScore = params.sedativeWeight;
    float stimulantScore = params.stimulantWeight;
    float clarifierScore = params.clarifierWeight;

    // Adjust scores based on current state for adaptive policies
    if (params.stabilityThreshold > 0 && viewModel.stability < params.stabilityThreshold * 100) {
        // If stability is low, increase sedative weight for safety-seeking policies
        sedativeScore *= 1.5f;
    }

    if (params.insightThreshold > 0 && viewModel.insight > params.insightThreshold * 100) {
        // If insight is high, adjust based on risk tolerance
        if (params.probeWeight > params.deflectWeight) {
            // Risk-seeking policy might use clarifier more when insight is high
            clarifierScore *= 1.2f;
        }
    }

    // Select the drink with the highest score
    if (sedativeScore >= stimulantScore && sedativeScore >= clarifierScore) {
        return DrinkType::Sedative;
    } else if (stimulantScore >= clarifierScore) {
        return DrinkType::Stimulant;
    } else {
        return DrinkType::Clarifier;
    }
}

DialogueTone PolicySimulator::SelectTone(const GameViewModel& viewModel, const PolicyParams& params) {
    // Calculate weights based on policy and current state
    float deflectScore = params.deflectWeight;
    float probeScore = params.probeWeight;
    float comfortScore = params.comfortWeight;

    // Adjust scores based on current state
    if (viewModel.stability < params.stabilityThreshold * 100) {
        // If stability is low, increase comfort weight
        comfortScore *= 1.5f;
    }

    if (viewModel.veil < 30.0f) {
        // If veil is low, increase probe weight for truth-seeking
        probeScore *= 1.3f;
    }

    // Select the tone with the highest score
    if (comfortScore >= deflectScore && comfortScore >= probeScore) {
        return DialogueTone::Comfort;
    } else if (deflectScore >= probeScore) {
        return DialogueTone::Deflect;
    } else {
        return DialogueTone::Probe;
    }
}

std::string PolicySimulator::GenerateNarrativeStateLabel(const GameViewModel& viewModel) {
    if (viewModel.stability > 70.0f && viewModel.veil > 70.0f) {
        return "Stable and Comfortable";
    } else if (viewModel.stability > 70.0f && viewModel.veil <= 70.0f && viewModel.veil > 30.0f) {
        return "Stable but Questioning";
    } else if (viewModel.stability <= 70.0f && viewModel.stability > 30.0f &&
               viewModel.veil > 70.0f) {
        return "Unstable but Protected";
    } else if (viewModel.stability <= 30.0f && viewModel.veil > 70.0f) {
        return "Fragile but Protected";
    } else if (viewModel.stability > 70.0f && viewModel.veil <= 30.0f) {
        return "Stable but Exposed";
    } else if (viewModel.stability <= 70.0f && viewModel.stability > 30.0f &&
               viewModel.veil <= 30.0f) {
        return "Questioning and Unstable";
    } else if (viewModel.stability <= 30.0f && viewModel.veil <= 30.0f) {
        return "Exposed and Fragile";
    } else if (viewModel.dependency > 80.0f) {
        return "Highly Dependent";
    } else if (viewModel.insight > 80.0f) {
        return "Highly Insightful";
    }

    return "Neutral State";
}

std::string PolicySimulator::EstimateEndingTrajectory(const GameViewModel& viewModel) {
    // Estimate based on current stats and knowledge flags
    if (viewModel.dependency >= 90.0f) {
        return "Empty Shell";
    }

    if (viewModel.veil > 60.0f && viewModel.stability > 60.0f) {
        return "Loop";
    }

    if (viewModel.veil < 20.0f && viewModel.stability < 20.0f) {
        return "Sacrifice";
    }

    if (viewModel.veil < 20.0f && viewModel.stability > 80.0f) {
        return "Usurpation";
    }

    if (viewModel.knowsLoop && viewModel.knowsOutside && viewModel.knowsSelf && viewModel.knowsPurpose &&
        viewModel.stability > 70.0f && viewModel.dependency < 50.0f) {
        return "Golden Hour";
    }

    // Default trajectory if not clearly heading toward a specific ending
    return "Limbo";
}

std::vector<std::string> PolicySimulator::GetUnlockedFlags(const GameViewModel& viewModel) {
    std::vector<std::string> flags;

    if (viewModel.knowsLoop) flags.push_back("Knows Loop");
    if (viewModel.knowsOutside) flags.push_back("Knows Outside");
    if (viewModel.knowsSelf) flags.push_back("Knows Self");
    if (viewModel.knowsPurpose) flags.push_back("Knows Purpose");

    return flags;
}

PolicyRunResult PolicySimulator::RunPolicySimulation(const PolicyParams& params) {
    CozyNookGame game;
    PolicyRunResult result;
    result.params = params;
    
    // Run the game until it ends
    while (!game.GetViewModel().isGameOver) {
        GameViewModel vm = game.GetViewModel();
        
        // Create snapshot for current night
        NightSnapshot snapshot;
        snapshot.nightNumber = vm.currentNight;
        snapshot.narrativeStateLabel = GenerateNarrativeStateLabel(vm);
        snapshot.unlockedFlags = GetUnlockedFlags(vm);
        snapshot.estimatedEndingTrajectory = EstimateEndingTrajectory(vm);
        
        result.snapshots.push_back(snapshot);
        
        // Select drink and tone based on policy
        DrinkType drink = SelectDrink(vm, params);
        DialogueTone tone = SelectTone(vm, params);
        
        // Process the action
        game.ProcessPlayerAction(drink, tone);
        
        // Update result
        result.nightsSurvived = vm.currentNight;
        result.ending = vm.currentEnding;
    }
    
    // Add final snapshot
    GameViewModel finalVm = game.GetViewModel();
    NightSnapshot finalSnapshot;
    finalSnapshot.nightNumber = finalVm.currentNight;
    finalSnapshot.narrativeStateLabel = GenerateNarrativeStateLabel(finalVm);
    finalSnapshot.unlockedFlags = GetUnlockedFlags(finalVm);
    finalSnapshot.estimatedEndingTrajectory = EstimateEndingTrajectory(finalVm);
    
    // Replace the last snapshot with the final state
    if (!result.snapshots.empty()) {
        result.snapshots.back() = finalSnapshot;
    } else {
        result.snapshots.push_back(finalSnapshot);
    }
    
    result.ending = finalVm.currentEnding;
    
    return result;
}

std::vector<PolicyParams> PolicySimulator::GeneratePolicyGrid() {
    std::vector<PolicyParams> policies;

    // Define parameter ranges for grid sampling
    std::vector<float> sedativeWeights = {0.1f, 0.3f, 0.5f, 0.7f, 0.9f};
    std::vector<float> stimulantWeights = {0.1f, 0.3f, 0.5f, 0.7f, 0.9f};
    std::vector<float> comfortWeights = {0.1f, 0.5f, 0.9f};
    std::vector<float> probeWeights = {0.1f, 0.5f, 0.9f};

    // Generate combinations
    for (float sedWeight : sedativeWeights) {
        for (float stimWeight : stimulantWeights) {
            // Calculate clarifier weight to ensure sum is approximately 1.0
            float clarWeight = 1.0f - sedWeight - stimWeight;
            if (clarWeight < 0) continue; // Skip invalid combinations

            for (float comfortWeight : comfortWeights) {
                for (float probeWeight : probeWeights) {
                    // Calculate deflect weight to ensure sum is approximately 1.0
                    float deflectWeight = 1.0f - comfortWeight - probeWeight;
                    if (deflectWeight < 0) continue; // Skip invalid combinations

                    PolicyParams params;
                    params.sedativeWeight = sedWeight;
                    params.stimulantWeight = stimWeight;
                    params.clarifierWeight = clarWeight;
                    params.deflectWeight = deflectWeight;
                    params.probeWeight = probeWeight;
                    params.comfortWeight = comfortWeight;
                    params.stabilityThreshold = 0.4f; // Default threshold
                    params.insightThreshold = 0.6f;   // Default threshold

                    policies.push_back(params);
                }
            }
        }
    }

    // Add targeted policies for specific endings
    // Loop ending: High sedative, high comfort, high deflect - maintain high veil and stability
    PolicyParams loopParams;
    loopParams.sedativeWeight = 0.8f;
    loopParams.stimulantWeight = 0.1f;
    loopParams.clarifierWeight = 0.1f;
    loopParams.deflectWeight = 0.7f;
    loopParams.probeWeight = 0.1f;
    loopParams.comfortWeight = 0.2f;
    loopParams.stabilityThreshold = 0.6f;
    loopParams.insightThreshold = 0.2f;
    policies.push_back(loopParams);

    // Sacrifice ending: High stimulant, high probe, low comfort - low veil and stability
    PolicyParams sacrificeParams;
    sacrificeParams.sedativeWeight = 0.1f;
    sacrificeParams.stimulantWeight = 0.8f;
    sacrificeParams.clarifierWeight = 0.1f;
    sacrificeParams.deflectWeight = 0.1f;
    sacrificeParams.probeWeight = 0.8f;
    sacrificeParams.comfortWeight = 0.1f;
    sacrificeParams.stabilityThreshold = 0.1f;  // Don't try to maintain stability
    sacrificeParams.insightThreshold = 0.7f;
    policies.push_back(sacrificeParams);

    // Usurpation ending: High stimulant for low veil, but maintain high stability
    PolicyParams usurpationParams;
    usurpationParams.sedativeWeight = 0.2f;
    usurpationParams.stimulantWeight = 0.7f;
    usurpationParams.clarifierWeight = 0.1f;
    usurpationParams.deflectWeight = 0.1f;
    usurpationParams.probeWeight = 0.7f;
    usurpationParams.comfortWeight = 0.2f;  // Use comfort to maintain stability
    usurpationParams.stabilityThreshold = 0.8f;  // High threshold to maintain stability
    usurpationParams.insightThreshold = 0.6f;
    policies.push_back(usurpationParams);

    // Golden Hour ending: Balance insight gain with stability maintenance
    PolicyParams goldenHourParams;
    goldenHourParams.sedativeWeight = 0.2f;
    goldenHourParams.stimulantWeight = 0.6f;
    goldenHourParams.clarifierWeight = 0.2f;
    goldenHourParams.deflectWeight = 0.2f;
    goldenHourParams.probeWeight = 0.6f;
    goldenHourParams.comfortWeight = 0.2f;
    goldenHourParams.stabilityThreshold = 0.7f;  // Maintain high stability
    goldenHourParams.insightThreshold = 0.6f;   // Moderate insight threshold
    policies.push_back(goldenHourParams);

    // Empty Shell ending: Very high sedative, very high comfort
    PolicyParams emptyShellParams;
    emptyShellParams.sedativeWeight = 0.95f;
    emptyShellParams.stimulantWeight = 0.025f;
    emptyShellParams.clarifierWeight = 0.025f;
    emptyShellParams.deflectWeight = 0.9f;
    emptyShellParams.probeWeight = 0.05f;
    emptyShellParams.comfortWeight = 0.05f;
    emptyShellParams.stabilityThreshold = 0.1f;
    emptyShellParams.insightThreshold = 0.1f;
    policies.push_back(emptyShellParams);

    // Additional targeted policies for missing endings
    // More aggressive Loop policy: Even higher sedative/comfort focus
    PolicyParams loopParams2;
    loopParams2.sedativeWeight = 0.9f;
    loopParams2.stimulantWeight = 0.05f;
    loopParams2.clarifierWeight = 0.05f;
    loopParams2.deflectWeight = 0.8f;
    loopParams2.probeWeight = 0.05f;
    loopParams2.comfortWeight = 0.15f;
    loopParams2.stabilityThreshold = 0.7f;
    loopParams2.insightThreshold = 0.1f;
    policies.push_back(loopParams2);

    // More aggressive Sacrifice policy: Pure stimulant/probe
    PolicyParams sacrificeParams2;
    sacrificeParams2.sedativeWeight = 0.05f;
    sacrificeParams2.stimulantWeight = 0.9f;
    sacrificeParams2.clarifierWeight = 0.05f;
    sacrificeParams2.deflectWeight = 0.05f;
    sacrificeParams2.probeWeight = 0.9f;
    sacrificeParams2.comfortWeight = 0.05f;
    sacrificeParams2.stabilityThreshold = 0.05f;
    sacrificeParams2.insightThreshold = 0.8f;
    policies.push_back(sacrificeParams2);

    // More targeted Usurpation policy: High stimulant but with comfort for stability
    PolicyParams usurpationParams2;
    usurpationParams2.sedativeWeight = 0.1f;
    usurpationParams2.stimulantWeight = 0.8f;
    usurpationParams2.clarifierWeight = 0.1f;
    usurpationParams2.deflectWeight = 0.05f;
    usurpationParams2.probeWeight = 0.8f;
    usurpationParams2.comfortWeight = 0.15f;  // Higher comfort to maintain stability
    usurpationParams2.stabilityThreshold = 0.9f;  // Very high threshold
    usurpationParams2.insightThreshold = 0.7f;
    policies.push_back(usurpationParams2);

    return policies;
}

std::vector<PolicyRunResult> PolicySimulator::RunPolicyGridSimulation() {
    std::vector<PolicyRunResult> allResults;
    std::vector<PolicyParams> policies = GeneratePolicyGrid();
    
    for (size_t i = 0; i < policies.size(); ++i) {
        std::cout << "Running policy " << (i + 1) << " of " << policies.size() << std::endl;
        PolicyRunResult result = RunPolicySimulation(policies[i]);
        allResults.push_back(result);
    }
    
    return allResults;
}

void PolicySimulator::GenerateAggregatedOutputs(const std::vector<PolicyRunResult>& results) {
    // Calculate ending distribution per policy
    std::map<Ending, int> endingCounts;
    int totalRuns = results.size();
    
    for (const auto& result : results) {
        endingCounts[result.ending]++;
    }
    
    std::cout << "\n=== AGGREGATED SIMULATION RESULTS ===" << std::endl;
    std::cout << "Total policy runs: " << totalRuns << std::endl;
    std::cout << "\nEnding Distribution:" << std::endl;
    
    for (const auto& pair : endingCounts) {
        float percentage = (static_cast<float>(pair.second) / totalRuns) * 100.0f;
        std::cout << "  " << static_cast<int>(pair.first) << ": " << pair.second 
                  << " (" << std::fixed << std::setprecision(1) << percentage << "%)" << std::endl;
    }
    
    // Calculate average nights survived
    float totalNights = 0;
    for (const auto& result : results) {
        totalNights += result.nightsSurvived;
    }
    float avgNights = totalNights / totalRuns;
    std::cout << "\nAverage nights survived: " << std::fixed << std::setprecision(2) << avgNights << std::endl;
    
    // Flag unlock timing histograms would go here
    std::cout << "\nFlag unlock timing analysis would be displayed here." << std::endl;
}

void PolicySimulator::ExportResultsToCSV(const std::vector<PolicyRunResult>& results, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << " for writing." << std::endl;
        return;
    }
    
    // Write CSV header
    file << "PolicyID,SedativeWeight,StimulantWeight,ClarifierWeight,DeflectWeight,ProbeWeight,ComfortWeight,StabilityThreshold,InsightThreshold,NightsSurvived,Ending,NarrativeEvolution\n";
    
    // Write each result
    for (size_t i = 0; i < results.size(); ++i) {
        const auto& result = results[i];
        
        // Create narrative evolution string
        std::string narrativeEvolution = "";
        for (size_t j = 0; j < result.snapshots.size(); ++j) {
            narrativeEvolution += "N" + std::to_string(result.snapshots[j].nightNumber) + 
                                ":" + result.snapshots[j].narrativeStateLabel;
            if (j < result.snapshots.size() - 1) {
                narrativeEvolution += ";";
            }
        }
        
        file << i << ","
             << result.params.sedativeWeight << ","
             << result.params.stimulantWeight << ","
             << result.params.clarifierWeight << ","
             << result.params.deflectWeight << ","
             << result.params.probeWeight << ","
             << result.params.comfortWeight << ","
             << result.params.stabilityThreshold << ","
             << result.params.insightThreshold << ","
             << result.nightsSurvived << ","
             << static_cast<int>(result.ending) << ","
             << "\"" << narrativeEvolution << "\"\n";
    }
    
    file.close();
    std::cout << "Results exported to " << filename << std::endl;
}