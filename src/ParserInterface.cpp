#if 0
#include "ParserInterface.h"

ParserInterface::ParserInterface() : isInputActive(false) {
    // Initialize the parser interface
}

void ParserInterface::HandleInput(sf::Event& event) {
    if (!isInputActive) {
        return;
    }
    
    if (event.type == sf::Event::TextEntered) {
        // Handle character input
        if (event.text.unicode == '\b') { // Backspace
            if (!inputBuffer.empty()) {
                inputBuffer.pop_back();
            }
        } else if (event.text.unicode == '\r' || event.text.unicode == '\n') { // Enter
            ProcessInput();
        } else if (event.text.unicode < 128) { // Only process ASCII characters
            inputBuffer += static_cast<char>(event.text.unicode);
        }
    }
}

void ParserInterface::ProcessInput() {
    if (!inputBuffer.empty()) {
        // Send input to existing parser
        currentText = Parser::ProcessInput(inputBuffer);
        
        // Clear the input buffer after processing
        inputBuffer.clear();
    }
}

std::string ParserInterface::GetDisplayText() const {
    return currentText;
}

bool ParserInterface::IsInputActive() const {
    return isInputActive;
}

void ParserInterface::SetInputActive(bool active) {
    isInputActive = active;
}

void ParserInterface::ClearInput() {
    inputBuffer.clear();
}

char ParserInterface::KeyCodeToChar(sf::Keyboard::Key key) {
    // This is a helper that would convert key codes to characters
    // Implementation would depend on the specific keyboard mapping needed
    return 0; // Placeholder
}

// Define the Parser::ProcessInput method as a stub
// In a real implementation, this would connect to the actual parsing system
std::string Parser::ProcessInput(const std::string& input) {
    // This is a stub implementation
    // In a real system, this would connect to the actual parser
    // For now, it just returns the input as-is or a placeholder response
    return "Response to: " + input;
}
#endif