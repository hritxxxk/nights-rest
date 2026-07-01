#if 0
#ifndef ENDINGSCENEPLAYER_H
#define ENDINGSCENEPLAYER_H

#include <SFML/Graphics.hpp>
#include "GameState.h"  // For Ending enum

class EndingScenePlayer {
private:
    sf::RenderWindow* window;
    sf::Font font;  // For text display in ending scenes
    sf::Clock sceneTimer;
    
    // Visual elements for different ending scenes
    sf::Text endingTitle;
    sf::Text endingDescription;
    sf::RectangleShape background;
    
    // Current ending being displayed
    Ending currentEnding;
    bool isPlaying;
    
public:
    EndingScenePlayer(sf::RenderWindow& renderWindow);
    
    // Receive an ending enum and play the corresponding scene
    void PlayEnding(Ending ending);
    
    // Update the scene (for animations, timing, etc.)
    void Update();
    
    // Render the current ending scene
    void Render();
    
    // Check if a scene is currently playing
    bool IsPlaying() const;
    
    // Stop the current scene
    void Stop();
    
private:
    void SetupLoopScene();
    void SetupSacrificeScene();
    void SetupUsurpationScene();
    void SetupGoldenHourScene();
    void SetupLimboScene();
    void SetupEmptyShellScene();
};

#endif // ENDINGSCENEPLAYER_H
#endif