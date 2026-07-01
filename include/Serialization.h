#if 0
#ifndef SERIALIZATION_H
#define SERIALIZATION_H

#include <string>
#include "GameState.h"

class Serialization {
public:
    // Serialize game state to JSON string
    static std::string SaveState(const GameState& state);
    
    // Deserialize game state from JSON string
    static GameState LoadState(const std::string& jsonStr);
    
    // Save to file
    static void SaveToFile(const GameState& state, const std::string& filename);
    
    // Load from file
    static GameState LoadFromFile(const std::string& filename);
};

#endif // SERIALIZATION_H
#endif