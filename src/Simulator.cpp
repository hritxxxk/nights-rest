#include <iostream>
#include <random>
#include <vector>
#include <map>
#include "../include/GameState.h"
#include "../include/Game.h"

class SimulationHarness {
private:
    std::random_device rd;
    std::mt19937 gen;
    
public:
    SimulationHarness() : gen(rd()) {}
    
    // Run a single random game simulation
    GameState RunRandomGame() {
        GameState state;
        
        // Random distributions for actions
        std::uniform_int_distribution<> drinkDist(0, 2); // 0=Sedative, 1=Stimulant, 2=Clarifier
        std::uniform_int_distribution<> toneDist(0, 2);  // 0=Deflect, 1=Probe, 2=Comfort
        
        // Run until game over
        while (!state.gameOver && state.night <= 7) {
            // Choose random action
            DrinkType drink = static_cast<DrinkType>(drinkDist(gen));
            DialogueTone tone = static_cast<DialogueTone>(toneDist(gen));
            
            // Process the action
            Game::ProcessPlayerAction(state, drink, tone);
        }
        
        return state;
    }
    
    // Run multiple simulations and collect statistics
    void RunSimulations(int numSimulations) {
        std::cout << "Running " << numSimulations << " simulations..." << std::endl;
        
        std::map<Ending, int> endingCounts;
        std::vector<int> nightsSurvived;
        std::vector<float> dependencyAtEnd;
        std::vector<float> insightAtEnd;
        
        for (int i = 0; i < numSimulations; i++) {
            GameState finalState = RunRandomGame();
            
            // Count endings
            endingCounts[finalState.currentEnding]++;
            
            // Track nights survived
            nightsSurvived.push_back(finalState.night);
            
            // Track dependency and insight at end
            dependencyAtEnd.push_back(finalState.dependency);
            insightAtEnd.push_back(finalState.insight);
            
            if ((i + 1) % (numSimulations / 10) == 0) {
                std::cout << "Completed " << (i + 1) << " / " << numSimulations << " simulations" << std::endl;
            }
        }
        
        // Calculate and display statistics
        DisplayStatistics(endingCounts, nightsSurvived, dependencyAtEnd, insightAtEnd, numSimulations);
    }
    
private:
    void DisplayStatistics(
        const std::map<Ending, int>& endingCounts,
        const std::vector<int>& nightsSurvived,
        const std::vector<float>& dependencyAtEnd,
        const std::vector<float>& insightAtEnd,
        int totalSimulations
    ) {
        std::cout << "\n=== SIMULATION RESULTS ===" << std::endl;
        std::cout << "Total simulations: " << totalSimulations << std::endl;
        
        // Ending distribution
        std::cout << "\nEnding Distribution:" << std::endl;
        int loopCount = endingCounts.count(Ending::Loop) ? endingCounts.at(Ending::Loop) : 0;
        int sacrificeCount = endingCounts.count(Ending::Sacrifice) ? endingCounts.at(Ending::Sacrifice) : 0;
        int usurpationCount = endingCounts.count(Ending::Usurpation) ? endingCounts.at(Ending::Usurpation) : 0;
        int goldenHourCount = endingCounts.count(Ending::GoldenHour) ? endingCounts.at(Ending::GoldenHour) : 0;
        int limboCount = endingCounts.count(Ending::Limbo) ? endingCounts.at(Ending::Limbo) : 0;
        int emptyShellCount = endingCounts.count(Ending::EmptyShell) ? endingCounts.at(Ending::EmptyShell) : 0;

        std::cout << "Loop (Eternal Recurrence): " << loopCount
                  << " (" << (loopCount * 100.0 / totalSimulations) << "%)" << std::endl;
        std::cout << "Sacrifice: " << sacrificeCount
                  << " (" << (sacrificeCount * 100.0 / totalSimulations) << "%)" << std::endl;
        std::cout << "Usurpation: " << usurpationCount
                  << " (" << (usurpationCount * 100.0 / totalSimulations) << "%)" << std::endl;
        std::cout << "Golden Hour: " << goldenHourCount
                  << " (" << (goldenHourCount * 100.0 / totalSimulations) << "%)" << std::endl;
        std::cout << "Limbo: " << limboCount
                  << " (" << (limboCount * 100.0 / totalSimulations) << "%)" << std::endl;
        std::cout << "Empty Shell: " << emptyShellCount
                  << " (" << (emptyShellCount * 100.0 / totalSimulations) << "%)" << std::endl;
        
        // Nights survived
        float avgNights = 0;
        for (int nights : nightsSurvived) {
            avgNights += nights;
        }
        avgNights /= nightsSurvived.size();
        std::cout << "\nAverage nights survived: " << avgNights << std::endl;
        
        // Dependency death rate
        int dependencyDeaths = 0;
        for (float dep : dependencyAtEnd) {
            if (dep >= 100.0f) {
                dependencyDeaths++;
            }
        }
        std::cout << "Dependency death rate: " << (dependencyDeaths * 100.0 / totalSimulations) << "%" << std::endl;
        
        // Average final dependency and insight
        float avgDependency = 0, avgInsight = 0;
        for (float dep : dependencyAtEnd) avgDependency += dep;
        for (float ins : insightAtEnd) avgInsight += ins;
        avgDependency /= dependencyAtEnd.size();
        avgInsight /= insightAtEnd.size();
        
        std::cout << "Average final dependency: " << avgDependency << std::endl;
        std::cout << "Average final insight: " << avgInsight << std::endl;
        
        std::cout << "\nSimulation complete!" << std::endl;
    }
};

int main() {
    std::cout << "Cozy Nook: The Anchor - Headless Simulator" << std::endl;
    
    SimulationHarness harness;
    
    // Run 1000 simulations (can be increased for more data)
    harness.RunSimulations(1000);
    
    return 0;
}