#include "UIEnvironmentArea.h"
#include <iostream>

UIEnvironmentArea::UIEnvironmentArea(float x, float y, float width, float height) 
    : textYOffset(20) {
    background.setPosition(x, y);
    background.setSize(sf::Vector2f(width, height));
    background.setFillColor(sf::Color(40, 40, 40, 255)); // Dark gray
    background.setOutlineThickness(2);
    background.setOutlineColor(sf::Color(100, 100, 100, 255)); // Lighter gray outline
    
    // Try to load system font, but continue with default if not available
    if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
        if (!font.loadFromFile("assets/fonts/arial.ttf")) {
            // Font loading failed, but we continue with default font
            std::cout << "Warning: Could not load font, using default" << std::endl;
        }
    }
}

void UIEnvironmentArea::Update(float deltaTime) {
    // Update any animations or effects here
}

void UIEnvironmentArea::Render(sf::RenderWindow& window) {
    window.draw(background);
    
    // Draw environment markers
    for (size_t i = 0; i < environmentTexts.size(); i++) {
        window.draw(environmentTexts[i]);
    }
    
    // Draw perception flags
    for (size_t i = 0; i < perceptionTexts.size(); i++) {
        window.draw(perceptionTexts[i]);
    }
}

void UIEnvironmentArea::SetEnvironmentMarkers(const std::vector<std::string>& markers) {
    environmentTexts.clear();
    
    for (size_t i = 0; i < markers.size(); i++) {
        sf::Text text;
        text.setFont(font);
        text.setCharacterSize(14);
        text.setFillColor(sf::Color::Cyan);
        text.setPosition(background.getPosition().x + 10, 
                        background.getPosition().y + 10 + i * 20);
        text.setString(markers[i]);
        environmentTexts.push_back(text);
    }
}

void UIEnvironmentArea::SetPerceptionFlags(const std::vector<std::string>& flags) {
    perceptionTexts.clear();
    
    for (size_t i = 0; i < flags.size(); i++) {
        sf::Text text;
        text.setFont(font);
        text.setCharacterSize(14);
        text.setFillColor(sf::Color::Magenta);
        text.setPosition(background.getPosition().x + 150, 
                        background.getPosition().y + 10 + i * 20);
        text.setString(flags[i]);
        perceptionTexts.push_back(text);
    }
}

void UIEnvironmentArea::SetBackgroundColor(sf::Color color) {
    background.setFillColor(color);
}