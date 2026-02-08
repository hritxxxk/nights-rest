#include "CozyNookGame.h"
#include "Game.h"
#include "EnvironmentMemorySystem.h"
#include "PerceptionFlagSystem.h"
#include "DialogueManager.h"
#include <iostream>
#include <string>

#ifdef SFML_SYSTEM
#include <SFML/Graphics.hpp>
#endif

CozyNookGame::CozyNookGame() {
    // Initialize the game state
    state = GameState();
    gameActive = true;
    selectedDrink = 0;  // Default to Sedative
    selectedTone = 0;   // Default to Deflect
    actionPending = false;
    currentMode = GameStateMode::DIALOGUE;  // Start in dialogue mode
    dialogueInitialized = false;

#ifdef SFML_SYSTEM
    // Initialize font and text (will be loaded properly in Render method)
    displayText.setCharacterSize(24);
    displayText.setFillColor(sf::Color::White);
    displayText.setPosition(10, 10);
#endif
}


void CozyNookGame::Run() {
    std::cout << "Cozy Nook: The Anchor - Console Edition" << std::endl;
    std::cout << "=========================================" << std::endl;

    while (!state.gameOver && state.night <= 7) {
        std::cout << "\n--- Night " << state.night << " ---" << std::endl;
        std::cout << "Stability: " << state.stability << std::endl;
        std::cout << "Veil: " << state.veil << std::endl;
        std::cout << "Dependency: " << state.dependency << std::endl;
        std::cout << "Insight: " << state.insight << std::endl;

        // Get player input for drink
        std::cout << "\nSelect drink (0=Sedative, 1=Stimulant, 2=Clarifier): ";
        int drinkChoice;
        std::cin >> drinkChoice;

        DrinkType drink;
        switch (drinkChoice) {
            case 0: drink = DrinkType::Sedative; break;
            case 1: drink = DrinkType::Stimulant; break;
            case 2: drink = DrinkType::Clarifier; break;
            default:
                std::cout << "Invalid choice, defaulting to Sedative" << std::endl;
                drink = DrinkType::Sedative;
                break;
        }

        // Get player input for tone
        std::cout << "Select tone (0=Deflect, 1=Probe, 2=Comfort): ";
        int toneChoice;
        std::cin >> toneChoice;

        DialogueTone tone;
        switch (toneChoice) {
            case 0: tone = DialogueTone::Deflect; break;
            case 1: tone = DialogueTone::Probe; break;
            case 2: tone = DialogueTone::Comfort; break;
            default:
                std::cout << "Invalid choice, defaulting to Deflect" << std::endl;
                tone = DialogueTone::Deflect;
                break;
        }

        // Process the player action
        Game::ProcessPlayerAction(state, drink, tone);

        // Check for game over conditions
        if (state.gameOver) {
            break;
        }

        // Check if night should advance (after 3 drinks)
        if (state.drinksServedThisNight >= 3) {
            // Night advancement is handled in ProcessPlayerAction
            std::cout << "\nAdvancing to next night..." << std::endl;
        }
    }

    // Display ending
    std::cout << "\n--- GAME OVER ---" << std::endl;
    std::cout << "Final Night: " << state.night << std::endl;
    std::cout << "Final Stats:" << std::endl;
    std::cout << "  Stability: " << state.stability << std::endl;
    std::cout << "  Veil: " << state.veil << std::endl;
    std::cout << "  Dependency: " << state.dependency << std::endl;
    std::cout << "  Insight: " << state.insight << std::endl;

    switch (state.currentEnding) {
        case Ending::Loop:
            std::cout << "Ending: The Eternal Recurrence" << std::endl;
            break;
        case Ending::Sacrifice:
            std::cout << "Ending: The Sacrifice" << std::endl;
            break;
        case Ending::Usurpation:
            std::cout << "Ending: The Usurpation" << std::endl;
            break;
        case Ending::GoldenHour:
            std::cout << "Ending: The Golden Hour" << std::endl;
            break;
        case Ending::Limbo:
            std::cout << "Ending: The Grey Drift" << std::endl;
            break;
        case Ending::EmptyShell:
            std::cout << "Ending: Terminal state (Dependency too high)" << std::endl;
            break;
    }
}

#ifdef SFML_SYSTEM
void CozyNookGame::Update(float deltaTime) {
    if (!gameActive || state.gameOver) {
        return;
    }


    // Process pending action if available
    if (actionPending) {
        DrinkType drink = static_cast<DrinkType>(selectedDrink);
        DialogueTone tone = static_cast<DialogueTone>(selectedTone);

        // Process the player action using the existing core system
        Game::ProcessPlayerAction(state, drink, tone);

        actionPending = false;
    }
}

void CozyNookGame::Render(sf::RenderWindow& window) {
    // Load font if not already loaded (defensive loading)
    static bool fontLoaded = false;
    if (!fontLoaded) {
        if (font.loadFromFile("assets/fonts/placeholder.ttf")) {
            fontLoaded = true;
        } else {
            // If we can't load the font, we'll still render but without text
            fontLoaded = false;
        }
    }

    // Get view model for rendering
    GameViewModel viewModel = GetViewModel();

    // Create display text showing current game state without revealing raw stats
    std::string displayStr = "Cozy Nook: The Anchor\n";
    displayStr += "Night: " + std::to_string(viewModel.currentNight) + "\n";

    if (viewModel.isGameOver) {
        displayStr += "\nGame Over\n";

        switch (viewModel.currentEnding) {
            case Ending::Loop:
                displayStr += "Ending: The Eternal Recurrence";
                break;
            case Ending::Sacrifice:
                displayStr += "Ending: The Sacrifice";
                break;
            case Ending::Usurpation:
                displayStr += "Ending: The Usurpation";
                break;
            case Ending::GoldenHour:
                displayStr += "Ending: The Golden Hour";
                break;
            case Ending::Limbo:
                displayStr += "Ending: The Grey Drift";
                break;
            case Ending::EmptyShell:
                displayStr += "Ending: Terminal state";
                break;
        }
    } else {
        displayStr += "\nSelect Drink: " + std::to_string(selectedDrink) +
                     " (0=Sedative, 1=Stimulant, 2=Clarifier)\n";
        displayStr += "Select Tone: " + std::to_string(selectedTone) +
                     " (0=Deflect, 1=Probe, 2=Comfort)\n";
        displayStr += "Press SPACE to serve drink\n";
        displayStr += "Drinks served this night: " + std::to_string(state.drinksServedThisNight) + "\n";
    }

    displayText.setString(displayStr);

    // Only draw text if font was successfully loaded
    if (fontLoaded) {
        window.draw(displayText);
    }
}

void CozyNookGame::HandleInput(sf::Event& event) {
    if (!gameActive || state.gameOver) {
        return;
    }

    if (event.type == sf::Event::KeyPressed) {
        // Handle drink selection (1, 2, 3 keys)
        if (event.key.code == sf::Keyboard::Num1 || event.key.code == sf::Keyboard::Numpad1) {
            selectedDrink = 0; // Sedative
        } else if (event.key.code == sf::Keyboard::Num2 || event.key.code == sf::Keyboard::Numpad2) {
            selectedDrink = 1; // Stimulant
        } else if (event.key.code == sf::Keyboard::Num3 || event.key.code == sf::Keyboard::Numpad3) {
            selectedDrink = 2; // Clarifier
        }

        // Handle tone selection (Q, W, E keys)
        else if (event.key.code == sf::Keyboard::Q) {
            selectedTone = 0; // Deflect
        } else if (event.key.code == sf::Keyboard::W) {
            selectedTone = 1; // Probe
        } else if (event.key.code == sf::Keyboard::E) {
            selectedTone = 2; // Comfort
        }

        // Handle action (space to serve drink)
        else if (event.key.code == sf::Keyboard::Space) {
            actionPending = true;
        }
    }
}
#endif

GameViewModel CozyNookGame::GetViewModel() const {
    GameViewModel viewModel;

    // Copy basic state information
    viewModel.currentNight = state.night;
    viewModel.isGameOver = state.gameOver;
    viewModel.currentEnding = state.currentEnding;

    // Copy core stats
    viewModel.stability = state.stability;
    viewModel.veil = state.veil;
    viewModel.dependency = state.dependency;
    viewModel.insight = state.insight;

    // Copy knowledge flags
    viewModel.knowsLoop = state.knowsLoop;
    viewModel.knowsOutside = state.knowsOutside;
    viewModel.knowsSelf = state.knowsSelf;
    viewModel.knowsPurpose = state.knowsPurpose;

    // Copy recent feedback events
    viewModel.recentEvents = state.eventLog;

    // Get environment markers based on current state
    viewModel.activeEnvironmentMarkers = EnvironmentMemorySystem::GetActiveMarkers(state);

    // Get perception flags based on current state
    viewModel.activePerceptionFlags = PerceptionFlagSystem::GetPerceptionFlags(state);

    return viewModel;
}

void CozyNookGame::ProcessPlayerAction(DrinkType drink, DialogueTone tone) {
    Game::ProcessPlayerAction(state, drink, tone);
}