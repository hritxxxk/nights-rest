#include "UIChoiceArea.h"
#include <iostream>

UIChoiceArea::UIChoiceArea(float x, float y, float width, float height) 
    : selectedDrink(-1), selectedTone(-1) {
    background.setPosition(x, y);
    background.setSize(sf::Vector2f(width, height));
    background.setFillColor(sf::Color(70, 70, 70, 255)); // Medium gray
    background.setOutlineThickness(2);
    background.setOutlineColor(sf::Color(100, 100, 100, 255)); // Lighter gray outline
    
    // Try to load system font, but continue with default if not available
    if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
        if (!font.loadFromFile("assets/fonts/arial.ttf")) {
            // Font loading failed, but we continue with default font
            std::cout << "Warning: Could not load font, using default" << std::endl;
        }
    }
    
    // Initialize drink buttons
    for (int i = 0; i < 3; i++) {
        sf::RectangleShape button;
        button.setSize(sf::Vector2f(100, 40));
        button.setPosition(x + 20, y + 30 + i * 50);
        button.setFillColor(sf::Color(100, 100, 100, 255)); // Gray
        button.setOutlineThickness(1);
        button.setOutlineColor(sf::Color(150, 150, 150, 255));
        drinkButtons.push_back(button);
        
        sf::Text label;
        label.setFont(font);
        label.setCharacterSize(14);
        label.setFillColor(sf::Color::White);
        label.setPosition(x + 30, y + 40 + i * 50);
        label.setString("Drink " + std::to_string(i));
        drinkLabels.push_back(label);
    }
    
    // Initialize tone buttons
    for (int i = 0; i < 3; i++) {
        sf::RectangleShape button;
        button.setSize(sf::Vector2f(100, 40));
        button.setPosition(x + 150, y + 30 + i * 50);
        button.setFillColor(sf::Color(100, 100, 100, 255)); // Gray
        button.setOutlineThickness(1);
        button.setOutlineColor(sf::Color(150, 150, 150, 255));
        toneButtons.push_back(button);
        
        sf::Text label;
        label.setFont(font);
        label.setCharacterSize(14);
        label.setFillColor(sf::Color::White);
        label.setPosition(x + 160, y + 40 + i * 50);
        label.setString("Tone " + std::to_string(i));
        toneLabels.push_back(label);
    }
}

void UIChoiceArea::Update(float deltaTime) {
    // Update any animations or effects here
    // Highlight selected buttons
    for (int i = 0; i < drinkButtons.size(); i++) {
        if (i == selectedDrink) {
            drinkButtons[i].setFillColor(sf::Color(150, 150, 100, 255)); // Yellowish for selected
        } else {
            drinkButtons[i].setFillColor(sf::Color(100, 100, 100, 255)); // Gray
        }
    }
    
    for (int i = 0; i < toneButtons.size(); i++) {
        if (i == selectedTone) {
            toneButtons[i].setFillColor(sf::Color(150, 150, 100, 255)); // Yellowish for selected
        } else {
            toneButtons[i].setFillColor(sf::Color(100, 100, 100, 255)); // Gray
        }
    }
}

void UIChoiceArea::Render(sf::RenderWindow& window) {
    window.draw(background);
    
    for (size_t i = 0; i < drinkButtons.size(); i++) {
        window.draw(drinkButtons[i]);
        window.draw(drinkLabels[i]);
    }
    
    for (size_t i = 0; i < toneButtons.size(); i++) {
        window.draw(toneButtons[i]);
        window.draw(toneLabels[i]);
    }
}

void UIChoiceArea::SetDrinkOptions(const std::vector<std::string>& options) {
    for (size_t i = 0; i < options.size() && i < drinkLabels.size(); i++) {
        drinkLabels[i].setString(options[i]);
    }
}

void UIChoiceArea::SetToneOptions(const std::vector<std::string>& options) {
    for (size_t i = 0; i < options.size() && i < toneLabels.size(); i++) {
        toneLabels[i].setString(options[i]);
    }
}

void UIChoiceArea::SetSelectedDrink(int index) {
    selectedDrink = index;
}

void UIChoiceArea::SetSelectedTone(int index) {
    selectedTone = index;
}

sf::FloatRect UIChoiceArea::GetDrinkButtonBounds(int index) const {
    if (index >= 0 && static_cast<size_t>(index) < drinkButtons.size()) {
        return drinkButtons[index].getGlobalBounds();
    }
    return sf::FloatRect(0, 0, 0, 0); // Return empty rectangle if index is out of bounds
}

sf::FloatRect UIChoiceArea::GetToneButtonBounds(int index) const {
    if (index >= 0 && static_cast<size_t>(index) < toneButtons.size()) {
        return toneButtons[index].getGlobalBounds();
    }
    return sf::FloatRect(0, 0, 0, 0); // Return empty rectangle if index is out of bounds
}