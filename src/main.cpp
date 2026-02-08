#include <SFML/Graphics.hpp>
#include "../include/CozyNookGame.h"
#include "../include/GameUIController.h"
#include "../include/DialogueManager.h"

int main() {
    sf::RenderWindow window(sf::VideoMode(1200, 800), "Cozy Nook: The Anchor"); // Increased window size
    window.setFramerateLimit(60);

    // Instantiate the game
    CozyNookGame game;

    // Create UI controller
    GameUIController uiController(game);

    // Create a clock for measuring deltaTime
    sf::Clock clock;

    while (window.isOpen()) {
        // Calculate deltaTime
        float deltaTime = clock.restart().asSeconds();

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            // Forward input events to UI controller
            uiController.HandleInput(window);
        }

        // Update game state and UI
        game.Update(deltaTime);
        uiController.Update(deltaTime);

        window.clear();

        // Render UI components
        uiController.Render(window);

        window.display();
    }

    return 0;
}