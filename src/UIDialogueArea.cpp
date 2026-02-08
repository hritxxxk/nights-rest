#include "UIDialogueArea.h"
#include <iostream>
#include <sstream>
#include <vector>
#include <cmath>
#include "../include/NarrativeFeedbackSystem.h"

UIDialogueArea::UIDialogueArea(float x, float y, float width, float height) {
    background.setPosition(x, y);
    background.setSize(sf::Vector2f(width, height));
    background.setFillColor(sf::Color(50, 50, 50, 255)); // Dark gray
    background.setOutlineThickness(2);
    background.setOutlineColor(sf::Color(100, 100, 100, 255)); // Lighter gray outline

    // Try to load system font, but continue with default if not available
    if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
        if (!font.loadFromFile("assets/fonts/arial.ttf")) {
            // Font loading failed, but we continue with default font
            std::cout << "Warning: Could not load font, using default" << std::endl;
        }
    }

    dialogueText.setFont(font);
    dialogueText.setCharacterSize(14); // Smaller size to fit more text
    dialogueText.setFillColor(sf::Color::White);
    dialogueText.setPosition(x + 10, y + 10);
    dialogueText.setString("Welcome to Cozy Nook: The Anchor\n\nThe cafe feels familiar, yet something is different tonight...");

    jitterIntensity = 0.0f;
    timeOffset = 0.0f;
}

// Helper function to wrap text to fit within the dialogue area
std::string wrapText(const std::string& text, float maxWidth, const sf::Font& font, unsigned int characterSize) {
    std::vector<std::string> lines;
    std::istringstream iss(text);
    std::string word;
    std::string currentLine = "";

    // Create a temporary text object to measure text width
    sf::Text tempText;
    tempText.setFont(font);
    tempText.setCharacterSize(characterSize);

    while (iss >> word) {
        std::string testLine = currentLine.empty() ? word : currentLine + " " + word;
        tempText.setString(testLine);

        if (tempText.getLocalBounds().width <= maxWidth) {
            currentLine = testLine;
        } else {
            if (!currentLine.empty()) {
                lines.push_back(currentLine);
                currentLine = word;
            } else {
                // Word is too long for a single line, we'll add it anyway
                lines.push_back(word);
                currentLine = "";
            }
        }
    }

    if (!currentLine.empty()) {
        lines.push_back(currentLine);
    }

    std::string wrappedText;
    for (size_t i = 0; i < lines.size(); ++i) {
        wrappedText += lines[i];
        if (i < lines.size() - 1) {
            wrappedText += "\n";
        }
    }

    return wrappedText;
}

void UIDialogueArea::Update(float deltaTime) {
    // Update time offset for animation timing
    timeOffset += deltaTime;
}

void UIDialogueArea::SetJitterIntensity(float intensity) {
    jitterIntensity = intensity;
}

void UIDialogueArea::Render(sf::RenderWindow& window) {
    // Apply jitter effect if intensity > 0
    if (jitterIntensity > 0.0f) {
        // Calculate jitter offset based on time and intensity
        float jitterX = sin(timeOffset * 20.0f) * jitterIntensity * 3.0f; // Horizontal jitter
        float jitterY = cos(timeOffset * 15.0f + 1.5f) * jitterIntensity * 2.0f; // Vertical jitter

        // Apply the jitter to the text position
        sf::Vector2f originalPos = dialogueText.getPosition();
        dialogueText.setPosition(originalPos.x + jitterX, originalPos.y + jitterY);

        // Draw the text with jitter
        window.draw(dialogueText);

        // Restore original position
        dialogueText.setPosition(originalPos);
    } else {
        // No jitter, draw normally
        window.draw(dialogueText);
    }

    // Draw the background
    window.draw(background);
}

void UIDialogueArea::SetDialogueText(const std::string& text) {
    dialogueText.setString(text);
}

void UIDialogueArea::SetBackgroundColor(sf::Color color) {
    background.setFillColor(color);
}

void UIDialogueArea::UpdateWithNarrative(const GameViewModel& viewModel) {
    std::string narrative = NarrativeFeedbackSystem::GenerateNarrativeDescription(viewModel);

    // Calculate the available width for text (accounting for padding)
    float textWidth = background.getSize().x - 20; // 10px padding on each side

    // Wrap the text to fit within the dialogue area
    std::string wrappedNarrative = wrapText(narrative, textWidth, font, 14);

    dialogueText.setString(wrappedNarrative);
}