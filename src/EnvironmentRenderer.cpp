#if 0
#include "EnvironmentRenderer.h"

EnvironmentRenderer::EnvironmentRenderer(sf::RenderWindow& renderWindow) 
    : window(&renderWindow) {
    // Initialize visual elements
    sky.setSize(sf::Vector2f(800, 400));  // Top half of screen
    sky.setPosition(0, 0);
    
    ground.setSize(sf::Vector2f(800, 200));  // Bottom half
    ground.setPosition(0, 400);
    
    sun.setRadius(30);
    sun.setFillColor(sf::Color(255, 255, 200));  // Pale yellow
    
    moon.setRadius(30);
    moon.setFillColor(sf::Color(200, 200, 220));  // Pale blue-white
    
    cafeBuilding.setSize(sf::Vector2f(200, 150));
    cafeBuilding.setPosition(300, 350);
    cafeBuilding.setFillColor(sf::Color(139, 69, 19));  // Brown
    
    mountains.setSize(sf::Vector2f(800, 100));
    mountains.setPosition(0, 300);
    mountains.setFillColor(sf::Color(105, 105, 105));  // Dim gray
    
    trees.setSize(sf::Vector2f(50, 80));
    trees.setPosition(100, 370);
    trees.setFillColor(sf::Color(34, 139, 34));  // Forest green
    
    rainEffect.setSize(sf::Vector2f(800, 600));
    rainEffect.setFillColor(sf::Color(100, 100, 150, 100));  // Semi-transparent blue-gray
}

void EnvironmentRenderer::Render(const EnvironmentState& state) {
    RenderSky(state);
    RenderMountains(state);
    RenderTrees(state);
    RenderGround(state);
    RenderCafeBuilding(state);
    RenderWeather(state);
    RenderUIOverlay(state);
}

void EnvironmentRenderer::RenderSky(const EnvironmentState& state) {
    // Calculate sky color based on time of day
    sf::Color skyColor;
    if (state.timeOfDay < 0.25f) { // Night
        skyColor = sf::Color(25, 25, 50);  // Dark blue
        // Draw moon
        moon.setPosition(700, 80);
        window->draw(moon);
    } else if (state.timeOfDay < 0.5f) { // Dawn
        skyColor = sf::Color(255, 100, 50);  // Orange-red
        // Draw sun
        sun.setPosition(100, 80);
        window->draw(sun);
    } else if (state.timeOfDay < 0.75f) { // Day
        skyColor = sf::Color(135, 206, 235);  // Sky blue
        // Draw sun
        sun.setPosition(500, 80);
        window->draw(sun);
    } else { // Dusk
        skyColor = sf::Color(255, 140, 0);  // Orange
        // Draw sun
        sun.setPosition(700, 80);
        window->draw(sun);
    }
    
    sky.setFillColor(skyColor);
    window->draw(sky);
}

void EnvironmentRenderer::RenderGround(const EnvironmentState& state) {
    // Ground color might vary slightly based on night number for visual interest
    sf::Color groundColor(34, 139, 34);  // Forest green
    ground.setFillColor(groundColor);
    window->draw(ground);
}

void EnvironmentRenderer::RenderWeather(const EnvironmentState& state) {
    if (state.isRaining) {
        // Draw rain effect
        rainEffect.setFillColor(sf::Color(100, 100, 150, static_cast<sf::Uint8>(state.weatherIntensity * 100)));
        window->draw(rainEffect);
    }
}

void EnvironmentRenderer::RenderCafeBuilding(const EnvironmentState& state) {
    // Adjust building color based on stability (for visual feedback)
    sf::Color buildingColor = cafeBuilding.getFillColor();
    // Modify color based on stability for visual feedback
    float stabilityFactor = state.stability / 100.0f;
    buildingColor.r = static_cast<sf::Uint8>(139 * stabilityFactor);
    buildingColor.g = static_cast<sf::Uint8>(69 * stabilityFactor);
    buildingColor.b = static_cast<sf::Uint8>(19 * stabilityFactor);
    cafeBuilding.setFillColor(buildingColor);
    window->draw(cafeBuilding);
}

void EnvironmentRenderer::RenderMountains(const EnvironmentState& state) {
    // Mountains might change appearance based on knowledge flags
    sf::Color mountainColor = mountains.getFillColor();
    
    // If player knows more, mountains might appear more detailed or clearer
    if (state.knowsOutside) {
        mountainColor = sf::Color(120, 120, 120);  // Slightly lighter
    }
    
    mountains.setFillColor(mountainColor);
    window->draw(mountains);
}

void EnvironmentRenderer::RenderTrees(const EnvironmentState& state) {
    // Trees might change based on veil value
    sf::Color treeColor = trees.getFillColor();
    float veilFactor = state.veil / 100.0f;
    treeColor.g = static_cast<sf::Uint8>(34 + 105 * veilFactor);  // More green when veil is high
    trees.setFillColor(treeColor);
    window->draw(trees);
}

void EnvironmentRenderer::RenderUIOverlay(const EnvironmentState& state) {
    // Render UI elements showing current state
    // This would typically involve text rendering which would require sf::Font and sf::Text
    // For this implementation, we'll just note where UI would go
}
#endif