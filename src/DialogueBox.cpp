#if 0
#include "DialogueBox.h"
#include <random>
#include <sstream>

DialogueBox::DialogueBox() 
    : glitchIntensity(0.0f), isGlitching(false) {
    // Initialize the background rectangle
    background.setSize(sf::Vector2f(600, 150));
    background.setPosition(100, 450);
    background.setFillColor(sf::Color(0, 0, 0, 200)); // Semi-transparent black
    background.setOutlineThickness(2);
    background.setOutlineColor(sf::Color(255, 255, 255, 100)); // Subtle white outline
    
    // Initialize text properties
    // Note: In a real implementation, you would load a font file
    // For this implementation, we'll assume the font is set elsewhere or use default
    
    text.setCharacterSize(16);
    text.setFillColor(sf::Color::White);
    text.setPosition(120, 470);
    
    // Set up glitch text vector
    glitchTexts.resize(3); // Create 3 glitch text layers
    for (auto& glitchText : glitchTexts) {
        glitchText.setCharacterSize(16);
        glitchText.setPosition(120, 470);
    }
}

void DialogueBox::SetText(const std::string& textStr) {
    text.setString(textStr);
    
    // Update glitch text as well
    UpdateGlitchText();
}

void DialogueBox::SetGlitchEffect(float intensity) {
    glitchIntensity = std::max(0.0f, std::min(1.0f, intensity)); // Clamp between 0 and 1
    isGlitching = (glitchIntensity > 0.0f);
    
    UpdateGlitchText();
}

void DialogueBox::SetPosition(float x, float y) {
    background.setPosition(x, y);
    text.setPosition(x + 20, y + 20);
    
    // Update glitch text positions
    for (auto& glitchText : glitchTexts) {
        glitchText.setPosition(x + 20, y + 20);
    }
}

void DialogueBox::SetSize(float width, float height) {
    background.setSize(sf::Vector2f(width, height));
}

void DialogueBox::SetTextColor(sf::Color color) {
    text.setFillColor(color);
}

void DialogueBox::SetBackgroundColor(sf::Color color) {
    background.setFillColor(color);
}

void DialogueBox::Render(sf::RenderWindow& window) {
    // Draw background
    window.draw(background);
    
    // Draw glitch effects if enabled
    if (isGlitching) {
        for (auto& glitchText : glitchTexts) {
            window.draw(glitchText);
        }
    }
    
    // Draw main text on top
    window.draw(text);
}

void DialogueBox::UpdateGlitchText() {
    if (!isGlitching) {
        return;
    }
    
    std::string originalText = text.getString();
    
    // Create glitched versions of the text
    for (size_t i = 0; i < glitchTexts.size(); ++i) {
        std::string glitchedText = originalText;
        
        // Apply glitch effect based on intensity
        if (glitchIntensity > 0.0f) {
            // Randomly replace some characters based on intensity
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_real_distribution<> dis(0.0, 1.0);
            std::uniform_int_distribution<> charDis(32, 126); // Printable ASCII range
            
            for (size_t j = 0; j < glitchedText.length(); ++j) {
                if (dis(gen) < glitchIntensity * 0.3f) { // Higher intensity = more glitches
                    // Replace character with random ASCII
                    glitchedText[j] = static_cast<char>(charDis(gen));
                }
            }
        }
        
        // Set the glitched text
        glitchTexts[i].setString(glitchedText);
        
        // Apply different colors and positions for each glitch layer
        switch (i) {
            case 0:
                // Red offset
                glitchTexts[i].setFillColor(sf::Color(255, 50, 50, static_cast<sf::Uint8>(glitchIntensity * 100)));
                glitchTexts[i].setPosition(text.getPosition().x + glitchIntensity * 2, text.getPosition().y);
                break;
            case 1:
                // Blue offset
                glitchTexts[i].setFillColor(sf::Color(50, 50, 255, static_cast<sf::Uint8>(glitchIntensity * 100)));
                glitchTexts[i].setPosition(text.getPosition().x - glitchIntensity * 2, text.getPosition().y);
                break;
            case 2:
                // Green static
                glitchTexts[i].setFillColor(sf::Color(50, 255, 50, static_cast<sf::Uint8>(glitchIntensity * 50)));
                break;
        }
    }
}
#endif