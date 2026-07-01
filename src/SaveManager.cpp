#if 0
#include "SaveManager.h"

void SaveManager::SaveGame(const GameState& state, const std::string& filename) {
    Serialization::SaveToFile(state, filename);
}

GameState SaveManager::LoadGame(const std::string& filename) {
    return Serialization::LoadFromFile(filename);
}
#endif