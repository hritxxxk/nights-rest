#include "UIFeedbackRenderer.h"
#include <cmath>

UIFeedbackRenderer::UIFeedbackRenderer() 
    : flashIntensity(0), flashDuration(0), currentFlashTime(0),
      shakeIntensity(0), shakeDuration(0), currentShakeTime(0),
      fadeAlpha(0), fadeDuration(0), currentFadeTime(0) {
    fadeOverlay.setSize(sf::Vector2f(800, 600)); // Assuming 800x600 window
    fadeOverlay.setPosition(0, 0);
    fadeOverlay.setFillColor(sf::Color(255, 255, 255, 0)); // Initially transparent
}

void UIFeedbackRenderer::Update(float deltaTime) {
    // Update flash effect
    if (currentFlashTime > 0) {
        currentFlashTime -= deltaTime;
        if (currentFlashTime <= 0) {
            flashIntensity = 0;
        }
    }
    
    // Update shake effect
    if (currentShakeTime > 0) {
        currentShakeTime -= deltaTime;
        if (currentShakeTime <= 0) {
            shakeIntensity = 0;
            shakeOffset = sf::Vector2f(0, 0);
        } else {
            // Random shake offset
            float randX = (static_cast<float>(rand() % 100) / 100.0f - 0.5f) * shakeIntensity;
            float randY = (static_cast<float>(rand() % 100) / 100.0f - 0.5f) * shakeIntensity;
            shakeOffset = sf::Vector2f(randX, randY);
        }
    }
    
    // Update fade effect
    if (currentFadeTime > 0) {
        currentFadeTime -= deltaTime;
        if (currentFadeTime <= 0) {
            fadeAlpha = 0;
        } else {
            // Fade out over time
            fadeAlpha = (currentFadeTime / fadeDuration) * 100;
        }
    }
    
    fadeOverlay.setFillColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(fadeAlpha)));
}

void UIFeedbackRenderer::Render(sf::RenderWindow& window) {
    // Apply shake offset to the view if active
    sf::View originalView = window.getView();
    if (shakeIntensity > 0) {
        sf::View shakeView = originalView;
        shakeView.move(shakeOffset);
        window.setView(shakeView);
    }
    
    // Render fade overlay if active
    if (fadeAlpha > 0) {
        window.draw(fadeOverlay);
    }
    
    // Restore original view
    window.setView(originalView);
}

void UIFeedbackRenderer::ProcessFeedbackEvents(const std::vector<FeedbackEvent>& events) {
    for (const auto& event : events) {
        TriggerVisualEffect(event.type, event.severity);
    }
}

void UIFeedbackRenderer::TriggerVisualEffect(FeedbackEventType eventType, FeedbackEventSeverity severity) {
    switch (severity) {
        case FeedbackEventSeverity::LOW:
            // Minor effect for low severity
            break;
        case FeedbackEventSeverity::MEDIUM:
            // Medium effect for medium severity
            flashIntensity = 0.2f;
            flashDuration = 0.2f;
            currentFlashTime = flashDuration;
            break;
        case FeedbackEventSeverity::HIGH:
            // Stronger effect for high severity
            flashIntensity = 0.4f;
            flashDuration = 0.3f;
            currentFlashTime = flashDuration;
            shakeIntensity = 5.0f;
            shakeDuration = 0.5f;
            currentShakeTime = shakeDuration;
            break;
        case FeedbackEventSeverity::CRITICAL:
            // Most intense effect for critical severity
            flashIntensity = 0.8f;
            flashDuration = 0.5f;
            currentFlashTime = flashDuration;
            shakeIntensity = 10.0f;
            shakeDuration = 0.8f;
            currentShakeTime = shakeDuration;
            fadeAlpha = 100;
            fadeDuration = 1.0f;
            currentFadeTime = fadeDuration;
            break;
    }
}