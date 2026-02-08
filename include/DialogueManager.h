#pragma once

#include <string>
#include <unordered_map>
#include "GameState.h"
#include "json/json.hpp"

class DialogueManager {
public:
    DialogueManager();
    ~DialogueManager() = default;

    // Load dialogue data from JSON file
    bool LoadDialogue(const std::string& filename);

    // Play a specific dialogue node
    void PlayNode(const std::string& nodeId, GameState& state);

    // Get the current node ID
    std::string GetCurrentNodeId() const { return currentNodeId; }

    // Check if we're waiting for a drink response
    bool IsWaitingForDrink() const { return waitingForDrink; }

    // Process drink response
    void ProcessDrinkResponse(const std::string& drinkType, GameState& state);

    // Advance to next node after user interaction
    void Advance(GameState& state);

    // Check if dialogue is complete
    bool IsDialogueComplete() const { return dialogueComplete; }

    // Get current jitter intensity
    float GetCurrentJitterIntensity() const { return currentJitterIntensity; }

private:
    nlohmann::json dialogueData;
    std::string currentNodeId;
    std::string nextNodeId;
    bool waitingForDrink;
    bool dialogueComplete;
    nlohmann::json currentReactionMap;
    float currentJitterIntensity;

    // Helper function to evaluate conditions
    bool EvaluateCondition(const nlohmann::json& condition, const GameState& state);
};