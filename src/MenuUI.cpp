#if 0
#include "MenuUI.h"

MenuUI::MenuUI(sf::RenderWindow& renderWindow) 
    : window(&renderWindow), isMenuActive(false), selectedOption(0) {
    // Initialize menu elements
    menuBackground.setSize(sf::Vector2f(400, 300));
    menuBackground.setPosition(200, 150);
    menuBackground.setFillColor(sf::Color(30, 30, 50, 220)); // Semi-transparent dark
    menuBackground.setOutlineThickness(2);
    menuBackground.setOutlineColor(sf::Color(100, 100, 200)); // Purple outline
    
    // Initialize text elements
    titleText.setString("Game Menu");
    titleText.setCharacterSize(24);
    titleText.setFillColor(sf::Color::White);
    titleText.setPosition(320, 170);
    
    saveText.setString("Save Game");
    saveText.setCharacterSize(20);
    saveText.setFillColor(sf::Color::White);
    saveText.setPosition(320, 220);
    
    loadText.setString("Load Game");
    loadText.setCharacterSize(20);
    loadText.setFillColor(sf::Color::White);
    loadText.setPosition(320, 260);
    
    exitText.setString("Exit");
    exitText.setCharacterSize(20);
    exitText.setFillColor(sf::Color::White);
    exitText.setPosition(320, 300);
}

void MenuUI::ShowMenu() {
    isMenuActive = true;
}

void MenuUI::HideMenu() {
    isMenuActive = false;
}

bool MenuUI::IsMenuActive() const {
    return isMenuActive;
}

void MenuUI::HandleInput(sf::Event& event) {
    if (!isMenuActive) {
        return;
    }
    
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Up) {
            selectedOption = (selectedOption - 1 + 3) % 3; // Cycle up
            UpdateSelection();
        } else if (event.key.code == sf::Keyboard::Down) {
            selectedOption = (selectedOption + 1) % 3; // Cycle down
            UpdateSelection();
        } else if (event.key.code == sf::Keyboard::Enter) {
            // Execute selected option
            switch (selectedOption) {
                case 0: // Save
                    OnSaveGame();
                    break;
                case 1: // Load
                    OnLoadGame();
                    break;
                case 2: // Exit
                    HideMenu();
                    break;
            }
        } else if (event.key.code == sf::Keyboard::Escape) {
            HideMenu();
        }
    }
}

void MenuUI::Update() {
    // Update menu animations or effects if needed
}

void MenuUI::Render() {
    if (!isMenuActive) {
        return;
    }
    
    // Draw menu elements
    window->draw(menuBackground);
    window->draw(titleText);
    window->draw(saveText);
    window->draw(loadText);
    window->draw(exitText);
}

void MenuUI::OnSaveGame() {
    // Create a dummy game state for testing - in real implementation,
    // this would be passed from the main game
    GameState dummyState;
    SaveManager::SaveGame(dummyState, "savegame.dat");
}

void MenuUI::OnLoadGame() {
    GameState loadedState = SaveManager::LoadGame("savegame.dat");
    // In a real implementation, this loaded state would be passed back to the main game
}

void MenuUI::UpdateSelection() {
    // Update text colors to show selection
    sf::Color normalColor = sf::Color::White;
    sf::Color selectedColor = sf::Color(255, 255, 100); // Yellow for selected
    
    saveText.setFillColor(selectedOption == 0 ? selectedColor : normalColor);
    loadText.setFillColor(selectedOption == 1 ? selectedColor : normalColor);
    exitText.setFillColor(selectedOption == 2 ? selectedColor : normalColor);
}
#endif