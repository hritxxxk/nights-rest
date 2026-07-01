#if 0
#ifndef SAVEMANAGER_H
#define SAVEMANAGER_H

#include "GameState.h"
#include "Serialization.h"
#include <string>

class SaveManager {
public:
    // Save the current game state to a file
    static void SaveGame(const GameState& state, const std::string& filename);
    
    // Load a game state from a file
    static GameState LoadGame(const std::string& filename);
};

#endif // SAVEMANAGER_H
#endif