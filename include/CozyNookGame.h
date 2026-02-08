#ifndef COZYNOOKGAME_H
#define COZYNOOKGAME_H

#include "GameState.h"
#include "Game.h"
#include "GameViewModel.h"

#ifdef SFML_SYSTEM
#include <SFML/Graphics.hpp>
#endif

enum class GameStateMode {
    DIALOGUE,
    MIXING
};

class CozyNookGame {
private:
    GameState state;
    bool gameActive;
    int selectedDrink;  // 0=Sedative, 1=Stimulant, 2=Clarifier
    int selectedTone;   // 0=Deflect, 1=Probe, 2=Comfort
    bool actionPending;

#ifdef SFML_SYSTEM
    sf::Font font;
    sf::Text displayText;
#endif

    // Dialogue system integration
    GameStateMode currentMode;
    bool dialogueInitialized;

public:
    CozyNookGame();

    void Run();  // Keep for console mode if needed

#ifdef SFML_SYSTEM
    void Update(float deltaTime);
    void Render(sf::RenderWindow& window);
    void HandleInput(sf::Event& event);
#endif

    // Accessors for UI rendering
    const GameState& GetState() const { return state; }
    GameState& GetStateRef() { return state; }  // For dialogue system access
    bool IsGameActive() const { return gameActive; }
    int GetCurrentNight() const { return state.night; }
    bool IsGameOver() const { return state.gameOver; }

    // ViewModel for UI - provides safe, read-only access to presentation data
    GameViewModel GetViewModel() const;

    // Process player action (for UI to trigger game logic)
    void ProcessPlayerAction(DrinkType drink, DialogueTone tone);

    // Dialogue system methods
    GameStateMode GetCurrentMode() const { return currentMode; }
    void SetCurrentMode(GameStateMode mode) { currentMode = mode; }
};

#endif // COZYNOOKGAME_H