#ifndef UI_FEEDBACK_RENDERER_H
#define UI_FEEDBACK_RENDERER_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "../include/FeedbackEventSystem.h"  // Include the event system

class UIFeedbackRenderer {
public:
    UIFeedbackRenderer();
    
    void Update(float deltaTime);
    void Render(sf::RenderWindow& window);
    
    void ProcessFeedbackEvents(const std::vector<FeedbackEvent>& events);
    void TriggerVisualEffect(FeedbackEventType eventType, FeedbackEventSeverity severity);
    
private:
    // Visual effects based on event severity
    float flashIntensity;
    sf::Color flashColor;
    float flashDuration;
    float currentFlashTime;
    
    // Screen shake effect
    float shakeIntensity;
    float shakeDuration;
    float currentShakeTime;
    sf::Vector2f shakeOffset;
    
    // Fade effect
    float fadeAlpha;
    float fadeDuration;
    float currentFadeTime;
    sf::RectangleShape fadeOverlay;
};

#endif // UI_FEEDBACK_RENDERER_H