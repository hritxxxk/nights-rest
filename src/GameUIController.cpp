#include "GameUIController.h"
#include <iostream>

GameUIController::GameUIController(CozyNookGame& gameRef)
    : game(gameRef),
      dialogueArea(20, 20, 1160, 300),  // Increased width and height for better text readability
      choiceArea(20, 340, 760, 200),
      environmentArea(20, 560, 1160, 120),
      globalCues(800, 340, 380, 180),
      gameStarted(false), gameEnded(false),
      dialogueManager(nullptr),
      dialogueInitialized(false) {

    // Set initial options
    std::vector<std::string> drinkOptions = {"Sedative", "Stimulant", "Clarifier"};
    std::vector<std::string> toneOptions = {"Deflect", "Probe", "Comfort"};

    choiceArea.SetDrinkOptions(drinkOptions);
    choiceArea.SetToneOptions(toneOptions);

    // Set initial night from ViewModel
    GameViewModel vm = game.GetViewModel();
    globalCues.SetNight(vm.currentNight);
}

void GameUIController::Update(float deltaTime) {
    if (!gameEnded) {
        dialogueArea.Update(deltaTime);
        choiceArea.Update(deltaTime);
        environmentArea.Update(deltaTime);
        globalCues.Update(deltaTime);
        feedbackRenderer.Update(deltaTime);

        // Initialize dialogue system if not already done
        if (!dialogueManager && !dialogueInitialized) {
            dialogueManager = new DialogueManager();
            if (dialogueManager->LoadDialogue("../assets/dialogue/night_1.json")) {
                GameState& gameState = game.GetStateRef(); // Get reference to actual game state
                dialogueManager->PlayNode("root", gameState);
                dialogueInitialized = true;
            } else {
                std::cout << "Failed to load dialogue, using default narrative system" << std::endl;
            }
        }

        // Get ViewModel to update UI elements
        GameViewModel vm = game.GetViewModel();

        // Update dialogue area with narrative feedback
        dialogueArea.UpdateWithNarrative(vm);

        // Update jitter effect if dialogue manager is available
        if (dialogueManager) {
            dialogueArea.SetJitterIntensity(dialogueManager->GetCurrentJitterIntensity());
        }

        // Update global cues based on ViewModel
        globalCues.SetNight(vm.currentNight);
        globalCues.SetGameOver(vm.isGameOver);

        if (vm.isGameOver) {
            gameEnded = true;
            globalCues.SetGameState("Game Over");
        } else {
            globalCues.SetGameState("Active");
        }

        // Process feedback events from ViewModel
        feedbackRenderer.ProcessFeedbackEvents(vm.recentEvents);

        // Update environment markers from ViewModel
        std::vector<std::string> markers;
        for (const auto& marker : vm.activeEnvironmentMarkers) {
            switch (marker) {
                case EnvironmentMarker::WINDOW_FOGGY:
                    markers.push_back("Window Foggy");
                    break;
                case EnvironmentMarker::BOTTLES_WORN:
                    markers.push_back("Bottles Worn");
                    break;
                case EnvironmentMarker::LIGHTS_FLICKERING:
                    markers.push_back("Lights Flickering");
                    break;
                case EnvironmentMarker::WALLS_PEELING:
                    markers.push_back("Walls Peeling");
                    break;
                case EnvironmentMarker::COUNTER_CLUTTERED:
                    markers.push_back("Counter Cluttered");
                    break;
                case EnvironmentMarker::MIRROR_DISTORTED:
                    markers.push_back("Mirror Distorted");
                    break;
                case EnvironmentMarker::FURNITURE_SHIFTED:
                    markers.push_back("Furniture Shifted");
                    break;
                case EnvironmentMarker::AMBIENT_CHANGED:
                    markers.push_back("Ambient Changed");
                    break;
            }
        }
        environmentArea.SetEnvironmentMarkers(markers);

        // Update perception flags from ViewModel
        std::vector<std::string> flags;
        for (const auto& flag : vm.activePerceptionFlags) {
            switch (flag) {
                case PerceptionFlag::REALITY_FRAGMENTS:
                    flags.push_back("Reality Fragments");
                    break;
                case PerceptionFlag::SYSTEM_ANOMALIES:
                    flags.push_back("System Anomalies");
                    break;
                case PerceptionFlag::PATTERN_RECOGNITION:
                    flags.push_back("Pattern Recognition");
                    break;
                case PerceptionFlag::TEMPORAL_DISPLACEMENT:
                    flags.push_back("Temporal Displacement");
                    break;
                case PerceptionFlag::LAYERED_DECEPTION:
                    flags.push_back("Layered Deception");
                    break;
                case PerceptionFlag::CORE_TRUTH_ACCESS:
                    flags.push_back("Core Truth Access");
                    break;
            }
        }
        environmentArea.SetPerceptionFlags(flags);
    }

    // Check if dialogue is finished
    if (dialogueManager && dialogueManager->IsDialogueComplete() && !gameEnded) {

        // 1. Check for Game Over Conditions (v1.4 Rules)
        GameState& state = game.GetStateRef();

        if (state.dependency >= 100) {
            // Trigger "Empty Shell" Ending
            std::cout << "GAME OVER: Empty Shell" << std::endl;
            gameEnded = true;
            globalCues.SetGameState("Game Over");
            globalCues.SetGameOver(true);
            return;
        }

        // 2. Advance to Next Night
        int nextNight = state.night + 1;

        if (nextNight > 7) {
            // Trigger Final Endings (Golden Hour, Usurpation, etc.)
            std::cout << "GAME COMPLETED. Checking Endings..." << std::endl;

            // 1. Calculate which ending was earned
            std::string endingFile = DetermineEnding(state);
            std::string fullPath = "../assets/dialogue/" + endingFile;

            // 2. Load the Ending JSON
            if (dialogueManager->LoadDialogue(fullPath)) {
                std::cout << "TRIGGERED ENDING: " << endingFile << std::endl;
                dialogueManager->PlayNode("root", state);

                // Optional: Set a flag to stop the night counter or change UI layout
                state.night = 999; // Hack to prevent further night progression
            } else {
                std::cout << "CRITICAL: Could not load ending file " << fullPath << std::endl;
                gameEnded = true;
            }
        }
        else {
            // Load Next Night
            std::string nextFile = "../assets/dialogue/night_" + std::to_string(nextNight) + ".json";

            if (dialogueManager->LoadDialogue(nextFile)) {
                state.night = nextNight;
                state.drinksServedThisNight = 0; // Reset counter
                dialogueManager->PlayNode("root", state);
                std::cout << "Starting Night " << nextNight << std::endl;

                // Update global cues with new night
                globalCues.SetNight(state.night);
            } else {
                std::cout << "Error: Could not load " << nextFile << std::endl;
                gameEnded = true; // End the game if we can't load the next night
            }
        }
    }
}

void GameUIController::Render(sf::RenderWindow& window) {
    dialogueArea.Render(window);
    choiceArea.Render(window);
    environmentArea.Render(window);
    globalCues.Render(window);
    feedbackRenderer.Render(window);
}

void GameUIController::HandleInput(sf::RenderWindow& window) {
    if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        sf::Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

        // Check if click is in dialogue area (advance dialogue)
        sf::FloatRect dialogueBounds = sf::FloatRect(20, 20, 1160, 300);
        if (dialogueBounds.contains(mousePosF) && dialogueManager && !gameEnded) {
            // Check if dialogue is waiting for a drink response
            if (dialogueManager->IsWaitingForDrink()) {
                // If waiting for drink, don't advance dialogue - let drink selection happen
            } else {
                // Advance the dialogue
                GameState& gameState = game.GetStateRef();
                dialogueManager->Advance(gameState);
            }
        }
        // Check if click is on drink buttons
        else if (!gameEnded) {
            for (size_t i = 0; i < 3; i++) {
                sf::FloatRect buttonBounds;
                if (i < 3) {  // We know there are 3 drink buttons
                    // Calculate bounds based on the NEW UIChoiceArea layout (20, 340, 760, 200)
                    float x = 20 + 20;  // UIChoiceArea x + button x offset
                    float y = 340 + 30 + i * 50;  // UIChoiceArea y + button y offset
                    buttonBounds = sf::FloatRect(x, y, 100, 40);
                }

                if (buttonBounds.contains(mousePosF)) {
                    choiceArea.SetSelectedDrink(static_cast<int>(i));

                    // If both drink and tone are selected, process the action
                    if (choiceArea.GetSelectedTone() != -1) {
                        // Process the player action using the game instance
                        DrinkType drink;
                        switch (choiceArea.GetSelectedDrink()) {
                            case 0: drink = DrinkType::Sedative; break;
                            case 1: drink = DrinkType::Stimulant; break;
                            case 2: drink = DrinkType::Clarifier; break;
                            default: drink = DrinkType::Sedative; break;
                        }

                        DialogueTone tone;
                        switch (choiceArea.GetSelectedTone()) {
                            case 0: tone = DialogueTone::Deflect; break;
                            case 1: tone = DialogueTone::Probe; break;
                            case 2: tone = DialogueTone::Comfort; break;
                            default: tone = DialogueTone::Deflect; break;
                        }

                        // Process the action through the game
                        game.ProcessPlayerAction(drink, tone);

                        // Reset selections for next turn
                        choiceArea.SetSelectedDrink(-1);
                        choiceArea.SetSelectedTone(-1);
                    }
                }
            }

            // Check if click is on tone buttons (offset from drink buttons)
            for (size_t i = 0; i < 3; i++) {
                sf::FloatRect buttonBounds;
                if (i < 3) {  // We know there are 3 tone buttons
                    // Calculate bounds based on the NEW UIChoiceArea layout (20, 340, 760, 200)
                    float x = 20 + 150;  // UIChoiceArea x + tone button x offset
                    float y = 340 + 30 + i * 50;  // UIChoiceArea y + button y offset
                    buttonBounds = sf::FloatRect(x, y, 100, 40);
                }

                if (buttonBounds.contains(mousePosF)) {
                    choiceArea.SetSelectedTone(static_cast<int>(i));
                }
            }
        }
    }
}

std::string GameUIController::DetermineEnding(const GameState& state) {
    // 1. Check Flags for Golden Hour (The True Ending)
    // Condition: All 4 Flags + Stability > 55 + Dependency < 80
    int flags = (state.knowsLoop?1:0) + (state.knowsOutside?1:0) +
                (state.knowsSelf?1:0) + (state.knowsPurpose?1:0);

    if (flags == 4 && state.stability > 55 && state.dependency < 80) {
        return "ending_golden_hour.json";
    }

    // 2. Check Usurpation (The Berserk Ending)
    // Condition: Veil < 20 (Truth) + Stability > 80 (Strength)
    if (state.veil < 20 && state.stability > 80) {
        return "ending_usurpation.json";
    }

    // 3. Check Sacrifice (The Tragedy)
    // Condition: Veil < 20 (Truth) + Stability < 20 (Broken)
    if (state.veil < 20 && state.stability < 20) {
        return "ending_sacrifice.json";
    }

    // 4. Check Loop (The Bad Ending)
    // Condition: Veil > 50 (Ignorance) + Stability > 50 (Complacency)
    if (state.veil > 50 && state.stability > 50) {
        return "ending_loop.json";
    }

    // 5. Default Fallback
    return "ending_limbo.json";
}

GameUIController::~GameUIController() {
    if (dialogueManager) {
        delete dialogueManager;
        dialogueManager = nullptr;
    }
}