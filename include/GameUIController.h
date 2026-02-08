#ifndef GAME_UI_CONTROLLER_H
#define GAME_UI_CONTROLLER_H

#include <SFML/Graphics.hpp>
#include "../include/CozyNookGame.h"
#include "../include/UIDialogueArea.h"
#include "../include/UIChoiceArea.h"
#include "../include/UIEnvironmentArea.h"
#include "../include/UIGlobalCues.h"
#include "../include/UIFeedbackRenderer.h"
#include "../include/DialogueManager.h"

class GameUIController {
public:
    GameUIController(CozyNookGame& game);
    
    void Update(float deltaTime);
    void Render(sf::RenderWindow& window);
    
    void HandleInput(sf::RenderWindow& window);

    // Destructor
    ~GameUIController();

private:
    CozyNookGame& game;
    UIDialogueArea dialogueArea;
    UIChoiceArea choiceArea;
    UIEnvironmentArea environmentArea;
    UIGlobalCues globalCues;
    UIFeedbackRenderer feedbackRenderer;

    bool gameStarted;
    bool gameEnded;

    // Dialogue system integration
    class DialogueManager* dialogueManager;
    bool dialogueInitialized;
    std::string currentDialogueText;
    std::string currentSpeaker;

    // Helper method to determine ending
    std::string DetermineEnding(const GameState& state);
};

#endif // GAME_UI_CONTROLLER_H