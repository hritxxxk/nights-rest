#ifndef UI_GLOBAL_CUES_H
#define UI_GLOBAL_CUES_H

#include <SFML/Graphics.hpp>
#include <string>

class UIGlobalCues {
public:
    UIGlobalCues(float x, float y, float width, float height);
    
    void Update(float deltaTime);
    void Render(sf::RenderWindow& window);
    
    void SetNight(int night);
    void SetGameOver(bool isGameOver);
    void SetGameState(const std::string& state);
    void SetBackgroundColor(sf::Color color);
    
private:
    sf::RectangleShape background;
    sf::Text nightText;
    sf::Text gameStateText;
    sf::Text gameOverText;
    sf::Font font;  // Will use default if not loaded
    bool isGameOver;
};

#endif // UI_GLOBAL_CUES_H