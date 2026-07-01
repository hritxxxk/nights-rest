#if 0
#ifndef DIALOGUEBOX_H
#define DIALOGUEBOX_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class DialogueBox {
private:
    sf::RectangleShape background;
    sf::Text text;
    sf::Font font;
    std::vector<sf::Text> glitchTexts; // For glitch effect rendering
    
    float glitchIntensity; // 0.0 to 1.0, controls glitch effect strength
    bool isGlitching;
    
public:
    DialogueBox();
    
    void SetText(const std::string& textStr);
    void SetGlitchEffect(float intensity);
    void SetPosition(float x, float y);
    void SetSize(float width, float height);
    void SetTextColor(sf::Color color);
    void SetBackgroundColor(sf::Color color);
    
    void Render(sf::RenderWindow& window);
    
private:
    void ApplyGlitchEffect();
    void UpdateGlitchText();
};

#endif // DIALOGUEBOX_H
#endif