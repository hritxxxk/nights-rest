// src/tools/LogicVerifier.cpp
#include <iostream>
#include <string>
#include <limits>
#include "../include/GameState.h"
#include "../include/DialogueManager.h"
#include "../include/DrinkSystem.h"

enum class GameStateMode {
    DIALOGUE,
    MIXING
};

int main() {
    GameState state; 
    DialogueManager dialogueMgr;
    
    std::cout << "--- LOGIC VERIFIER: v1.4 ENGINE TEST ---\n";

    // 1. Load the Script
    if (!dialogueMgr.LoadDialogue("../assets/dialogue/night_1.json")) {
        std::cerr << "CRITICAL ERROR: Failed to load JSON.\n";
        return 1;
    }

    GameStateMode mode = GameStateMode::DIALOGUE;
    dialogueMgr.PlayNode("root", state);

    // 2. The Loop
    while (!dialogueMgr.IsDialogueComplete()) {
        
        if (dialogueMgr.IsWaitingForDrink()) {
            mode = GameStateMode::MIXING;
        } else {
            mode = GameStateMode::DIALOGUE;
        }

        if (mode == GameStateMode::DIALOGUE) {
            std::cout << "\n[Press ENTER] ";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
            dialogueMgr.Advance(state); 
        } 
        else if (mode == GameStateMode::MIXING) {
            std::cout << "\n[SILAS IS WAITING] (Stab: " << state.stability << ")\n";
            std::cout << "Enter: Sedative, Stimulant, Clarifier\n> ";
            
            std::string input;
            std::cin >> input; 

            DrinkType type;
            bool valid = true;
            if (input == "Sedative") type = DrinkType::Sedative;
            else if (input == "Stimulant") type = DrinkType::Stimulant;
            else if (input == "Clarifier") type = DrinkType::Clarifier;
            else { valid = false; }

            if (valid) {
                float dS=0, dV=0, dD=0, dI=0;
                DrinkSystem::GetBaseDrinkEffects(type, dS, dV, dD, dI);
                
                // Simulate Comfort Tone (+6 Stab)
                dS += 6.0f; 
                
                state.stability += dS;
                state.veil += dV;
                state.insight += dI;
                
                std::cout << ">>> Served " << input << ". New Stability: " << state.stability << "\n";
                dialogueMgr.ProcessDrinkResponse(input, state);
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
    }
    return 0;
}