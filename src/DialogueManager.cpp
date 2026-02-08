#include "DialogueManager.h"
#include <fstream>
#include <iostream>

DialogueManager::DialogueManager()
    : currentNodeId("root"), waitingForDrink(false), dialogueComplete(false), currentJitterIntensity(0.0f) {
}

bool DialogueManager::LoadDialogue(const std::string& filename) {
    try {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Could not open dialogue file: " << filename << std::endl;
            return false;
        }
        
        file >> dialogueData;
        file.close();
        
        currentNodeId = "root";
        dialogueComplete = false;
        waitingForDrink = false;
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error loading dialogue: " << e.what() << std::endl;
        return false;
    }
}

bool DialogueManager::EvaluateCondition(const nlohmann::json& condition, const GameState& state) {
    std::string stat = condition["stat"];
    std::string op = condition["op"];
    float val = condition["val"];
    
    float currentVal = 0.0f;
    if (stat == "veil") currentVal = state.veil;
    else if (stat == "stability") currentVal = state.stability;
    else if (stat == "dependency") currentVal = state.dependency;
    else if (stat == "insight") currentVal = state.insight;
    
    if (op == "<") return currentVal < val;
    else if (op == ">") return currentVal > val;
    else if (op == "<=") return currentVal <= val;
    else if (op == ">=") return currentVal >= val;
    else if (op == "==") return currentVal == val;
    else if (op == "!=") return currentVal != val;
    
    return false;
}

void DialogueManager::PlayNode(const std::string& nodeId, GameState& state) {
    if (dialogueData["nodes"].find(nodeId) == dialogueData["nodes"].end()) {
        std::cerr << "Error: Node not found: " << nodeId << std::endl;
        dialogueComplete = true;
        return;
    }
    
    nlohmann::json node = dialogueData["nodes"][nodeId];
    currentNodeId = nodeId;

    // 1. Check Logic Branches first
    if (node.contains("type") && node["type"] == "branch") {
        for (auto& cond : node["conditions"]) {
            if (EvaluateCondition(cond, state)) {
                PlayNode(cond["next"], state);
                return;
            }
        }
        PlayNode(node["fallback"], state);
        return;
    }

    // 2. Apply Visuals (The "Diegetic UI")
    float jitter = node.value("jitter_intensity", 0.0f);
    currentJitterIntensity = jitter;  // Store the current jitter intensity
    // In a real implementation, this would interface with the renderer
    // textRenderer.SetJitter(jitter);

    if (node.contains("sfx")) {
        std::string sfx = node["sfx"];
        // In a real implementation, this would interface with the audio system
        // audioManager.PlayOneShot(sfx);
    }

    // 3. Render Text
    std::string speaker = node.value("speaker", "Unknown");
    std::string text = node.value("text", "");
    // In a real implementation, this would interface with the UI system
    // ui.ShowDialogue(speaker, text);
    std::cout << "[" << speaker << "] " << text << std::endl;

    // 4. Handle Interaction
    if (node.value("type", "linear") == "wait_for_drink") {
        waitingForDrink = true;
        currentReactionMap = node["reactions"];
    } 
    else if (node.contains("next")) {
        nextNodeId = node["next"];
        waitingForDrink = false;
    }
    else {
        dialogueComplete = true;
    }
}

void DialogueManager::ProcessDrinkResponse(const std::string& drinkType, GameState& state) {
    if (!waitingForDrink) {
        return;
    }

    if (currentReactionMap.contains(drinkType)) {
        std::string reactionNodeId = currentReactionMap[drinkType];
        waitingForDrink = false;
        PlayNode(reactionNodeId, state);
    }
}

void DialogueManager::Advance(GameState& state) {
    if (!waitingForDrink && !nextNodeId.empty() && !dialogueComplete) {
        PlayNode(nextNodeId, state);
    }
}