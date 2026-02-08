#ifndef ENDING_CONTEXT_TAG_SYSTEM_H
#define ENDING_CONTEXT_TAG_SYSTEM_H

#include "GameState.h"
#include "EndingResolver.h"

// Enum for ending context tags that provide metadata for future presentation
// These are metadata only and do not affect gameplay
enum class EndingContextTag {
    CYCLICAL,      // For Loop ending - represents eternal recurrence
    SACRIFICIAL,   // For Sacrifice ending - represents self-sacrifice
    TRANSFORMATIVE,// For Usurpation ending - represents transformation
    REVELATORY,    // For Golden Hour ending - represents revelation/understanding
    DESCENT,       // For Limbo ending - represents falling into uncertainty
    TERMINAL       // For Empty Shell ending - represents complete breakdown
};

class EndingContextTagSystem {
public:
    // Get the context tag for a specific ending
    static EndingContextTag GetTagForEnding(Ending ending);
    
    // Get the context tag for the current game state's ending
    static EndingContextTag GetCurrentEndingTag(const GameState& state);
    
    // Get description of an ending context tag
    static std::string GetTagDescription(EndingContextTag tag);

private:
    // Helper function to map ending to context tag
    static EndingContextTag MapEndingToTag(Ending ending);
};

#endif // ENDING_CONTEXT_TAG_SYSTEM_H