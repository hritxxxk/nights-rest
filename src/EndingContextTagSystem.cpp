#include "EndingContextTagSystem.h"
#include <string>

EndingContextTag EndingContextTagSystem::GetTagForEnding(Ending ending) {
    return MapEndingToTag(ending);
}

EndingContextTag EndingContextTagSystem::GetCurrentEndingTag(const GameState& state) {
    Ending currentEnding = EndingResolver::ResolveEnding(state);
    return MapEndingToTag(currentEnding);
}

std::string EndingContextTagSystem::GetTagDescription(EndingContextTag tag) {
    switch (tag) {
        case EndingContextTag::CYCLICAL:
            return "Eternal recurrence, trapped in a loop";
        case EndingContextTag::SACRIFICIAL:
            return "Self-sacrifice for a greater purpose";
        case EndingContextTag::TRANSFORMATIVE:
            return "Fundamental transformation or change";
        case EndingContextTag::REVELATORY:
            return "Revelation of truth or understanding";
        case EndingContextTag::DESCENT:
            return "Falling into uncertainty or limbo";
        case EndingContextTag::TERMINAL:
            return "Complete breakdown or termination";
        default:
            return "Unknown ending context tag";
    }
}

EndingContextTag EndingContextTagSystem::MapEndingToTag(Ending ending) {
    switch (ending) {
        case Ending::Loop:
            return EndingContextTag::CYCLICAL;
        case Ending::Sacrifice:
            return EndingContextTag::SACRIFICIAL;
        case Ending::Usurpation:
            return EndingContextTag::TRANSFORMATIVE;
        case Ending::GoldenHour:
            return EndingContextTag::REVELATORY;
        case Ending::Limbo:
            return EndingContextTag::DESCENT;
        case Ending::EmptyShell:
            return EndingContextTag::TERMINAL;
        default:
            return EndingContextTag::CYCLICAL; // Default fallback
    }
}