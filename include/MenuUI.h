#if 0
#ifndef MENUUI_H
#define MENUUI_H

#include <SFML/Graphics.hpp>
#include "SaveManager.h"
#include "GameState.h"

class MenuUI {
private:
    sf::RenderWindow* window;
    sf::Font font;
    sf::Text titleText;
    sf::Text saveText;
    sf::Text loadText;
    sf::Text exitText;
    
    sf::RectangleShape menuBackground;
    
    bool isMenuActive;
    int selectedOption; // 0 = Save, 1 = Load, 2 = Exit
    
public:
    MenuUI(sf::RenderWindow& renderWindow);
    
    void ShowMenu();
    void HideMenu();
    bool IsMenuActive() const;
    
    void HandleInput(sf::Event& event);
    void Update();
    void Render();
    
    // Actions that call SaveManager
    void OnSaveGame();
    void OnLoadGame();
    
private:
    void UpdateSelection();
    void DrawMenu();
};

#endif // MENUUI_H
#endif