#include "UIGlobalCues.h"
#include <iostream>

UIGlobalCues::UIGlobalCues(float x, float y, float width, float height) 
    : isGameOver(false) {
    background.setPosition(x, y);
    background.setSize(sf::Vector2f(width, height));
    background.setFillColor(sf::Color(60, 60, 60, 255)); // Medium-dark gray
    background.setOutlineThickness(2);
    background.setOutlineColor(sf::Color(100, 100, 100, 255)); // Lighter gray outline
    
    // Try to load system font, but continue with default if not available
    if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
        if (!font.loadFromFile("assets/fonts/arial.ttf")) {
            // Font loading failed, but we continue with default font
            std::cout << "Warning: Could not load font, using default" << std::endl;
        }
    }
    
    nightText.setFont(font);
    nightText.setCharacterSize(18);
    nightText.setFillColor(sf::Color::Yellow);
    nightText.setPosition(x + 10, y + 10);
    nightText.setString("Night: 1");
    
    gameStateText.setFont(font);
    gameStateText.setCharacterSize(16);
    gameStateText.setFillColor(sf::Color::White);
    gameStateText.setPosition(x + 10, y + 40);
    gameStateText.setString("State: Active");
    
    gameOverText.setFont(font);
    gameOverText.setCharacterSize(24);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(x + 10, y + 70);
    gameOverText.setString("");
}

void UIGlobalCues::Update(float deltaTime) {
    // Update any animations or effects here
    if (isGameOver) {
        // Make game over text flash
        static float flashTimer = 0;
        flashTimer += deltaTime;
        if (static_cast<int>(flashTimer * 3) % 2 == 0) {
            gameOverText.setFillColor(sf::Color::Red);
        } else {
            gameOverText.setFillColor(sf::Color(128, 0, 0, 128)); // Semi-transparent red
        }
    }
}

void UIGlobalCues::Render(sf::RenderWindow& window) {
    window.draw(background);
    window.draw(nightText);
    window.draw(gameStateText);
    if (isGameOver) {
        window.draw(gameOverText);
    }
}

void UIGlobalCues::SetNight(int night) {
    nightText.setString("Night: " + std::to_string(night));
}

void UIGlobalCues::SetGameOver(bool gameOver) {
    isGameOver = gameOver;
    if (gameOver) {
        gameOverText.setString("GAME OVER");
    } else {
        gameOverText.setString("");
    }
}

void UIGlobalCues::SetGameState(const std::string& state) {
    gameStateText.setString("State: " + state);
}

void UIGlobalCues::SetBackgroundColor(sf::Color color) {
    background.setFillColor(color);
}