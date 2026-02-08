#ifndef UI_ENVIRONMENT_AREA_H
#define UI_ENVIRONMENT_AREA_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class UIEnvironmentArea {
public:
    UIEnvironmentArea(float x, float y, float width, float height);
    
    void Update(float deltaTime);
    void Render(sf::RenderWindow& window);
    
    void SetEnvironmentMarkers(const std::vector<std::string>& markers);
    void SetPerceptionFlags(const std::vector<std::string>& flags);
    void SetBackgroundColor(sf::Color color);
    
private:
    sf::RectangleShape background;
    std::vector<sf::Text> environmentTexts;
    std::vector<sf::Text> perceptionTexts;
    sf::Font font;  // Will use default if not loaded
    float textYOffset;
};

#endif // UI_ENVIRONMENT_AREA_H