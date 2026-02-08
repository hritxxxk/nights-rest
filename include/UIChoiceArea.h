#ifndef UI_CHOICE_AREA_H
#define UI_CHOICE_AREA_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class UIChoiceArea {
public:
    UIChoiceArea(float x, float y, float width, float height);
    
    void Update(float deltaTime);
    void Render(sf::RenderWindow& window);
    
    void SetDrinkOptions(const std::vector<std::string>& options);
    void SetToneOptions(const std::vector<std::string>& options);
    void SetSelectedDrink(int index);
    void SetSelectedTone(int index);
    int GetSelectedDrink() const { return selectedDrink; }
    int GetSelectedTone() const { return selectedTone; }
    sf::FloatRect GetDrinkButtonBounds(int index) const;
    sf::FloatRect GetToneButtonBounds(int index) const;

private:
    sf::RectangleShape background;
    std::vector<sf::RectangleShape> drinkButtons;
    std::vector<sf::RectangleShape> toneButtons;
    std::vector<sf::Text> drinkLabels;
    std::vector<sf::Text> toneLabels;
    sf::Font font;  // Will use default if not loaded

    int selectedDrink;
    int selectedTone;
};

#endif // UI_CHOICE_AREA_H