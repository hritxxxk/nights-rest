#ifndef UI_DIALOGUE_AREA_H
#define UI_DIALOGUE_AREA_H

#include <SFML/Graphics.hpp>
#include "../include/GameViewModel.h"

class UIDialogueArea {
public:
    UIDialogueArea(float x, float y, float width, float height);

    void Update(float deltaTime);
    void Render(sf::RenderWindow& window);

    void SetDialogueText(const std::string& text);
    void SetBackgroundColor(sf::Color color);
    void SetJitterIntensity(float intensity);
    void UpdateWithNarrative(const GameViewModel& viewModel);

private:
    sf::RectangleShape background;
    sf::Text dialogueText;
    sf::Font font;  // Will use default if not loaded
    float jitterIntensity;
    float timeOffset; // For animation timing
};

#endif // UI_DIALOGUE_AREA_H