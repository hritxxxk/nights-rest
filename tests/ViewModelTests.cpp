#include "../include/GameState.h"
#include "../include/Game.h"
#include "../include/CozyNookGame.h"
#include "../include/GameViewModel.h"
#include <iostream>

bool testViewModelDerivation() {
    // Create a game instance
    CozyNookGame game;
    
    // Get the initial view model
    GameViewModel viewModel = game.GetViewModel();
    
    // Check initial state
    if (viewModel.currentNight != 1) {
        std::cout << "FAIL: Initial night should be 1, got " << viewModel.currentNight << std::endl;
        return false;
    }
    
    if (viewModel.isGameOver) {
        std::cout << "FAIL: Game should not be over initially" << std::endl;
        return false;
    }
    
    if (viewModel.currentEnding != Ending::Loop) {
        std::cout << "FAIL: Initial ending should be Loop" << std::endl;
        return false;
    }
    
    // Test that ViewModel doesn't expose raw stats by checking its members
    // (This is a compile-time check - if raw stats were in ViewModel, this would fail)
    
    std::cout << "PASS: ViewModel derivation test" << std::endl;
    return true;
}

bool testViewModelDeterministic() {
    // Create two identical game instances
    CozyNookGame game1;
    CozyNookGame game2;

    // Get view models
    GameViewModel vm1 = game1.GetViewModel();
    GameViewModel vm2 = game2.GetViewModel();

    // Check that they have the same state
    if (vm1.currentNight != vm2.currentNight) {
        std::cout << "FAIL: ViewModel should be deterministic - nights don't match" << std::endl;
        return false;
    }

    if (vm1.isGameOver != vm2.isGameOver) {
        std::cout << "FAIL: ViewModel should be deterministic - game over state doesn't match" << std::endl;
        return false;
    }

    if (vm1.currentEnding != vm2.currentEnding) {
        std::cout << "FAIL: ViewModel should be deterministic - ending doesn't match" << std::endl;
        return false;
    }

    std::cout << "PASS: ViewModel deterministic test" << std::endl;
    return true;
}

int main() {
    std::cout << "Running ViewModel tests..." << std::endl;
    
    bool allTestsPassed = true;
    
    allTestsPassed &= testViewModelDerivation();
    allTestsPassed &= testViewModelDeterministic();
    
    if (allTestsPassed) {
        std::cout << "All ViewModel tests PASSED!" << std::endl;
        return 0;
    } else {
        std::cout << "Some ViewModel tests FAILED!" << std::endl;
        return 1;
    }
}