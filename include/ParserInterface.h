#if 0
#ifndef PARSERINTERFACE_H
#define PARSERINTERFACE_H

#include <SFML/Graphics.hpp>
#include <string>

// Forward declaration of Parser class
// This would be implemented separately if needed
class Parser {
public:
    // This method would process input and return a response
    // The actual implementation would be in the core systems
    static std::string ProcessInput(const std::string& input);
};

class ParserInterface {
private:
    std::string inputBuffer;
    std::string currentText;
    bool isInputActive;
    
public:
    ParserInterface();
    
    // Capture keyboard input
    void HandleInput(sf::Event& event);
    
    // Process the input using the existing parser
    void ProcessInput();
    
    // Get the text to display
    std::string GetDisplayText() const;
    
    // Check if input is active
    bool IsInputActive() const;
    
    // Activate/deactivate input
    void SetInputActive(bool active);
    
    // Clear the input buffer
    void ClearInput();
    
private:
    // Helper to convert SFML key codes to characters
    char KeyCodeToChar(sf::Keyboard::Key key);
};

#endif // PARSERINTERFACE_H
#endif