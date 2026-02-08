#include "NarrativeFeedbackSystem.h"
#include <sstream>
#include <string>

std::string NarrativeFeedbackSystem::GenerateNarrativeDescription(const GameViewModel& viewModel) {
    std::stringstream narrative;
    
    // Add night header
    narrative << "Night " << viewModel.currentNight << "\n\n";
    
    // Add Silas's state description
    narrative << GenerateSilasStateDescription(viewModel) << "\n\n";
    
    // Add environment description
    narrative << GenerateEnvironmentDescription(viewModel) << "\n\n";
    
    // Add trajectory description if not game over
    if (!viewModel.isGameOver) {
        narrative << GenerateTrajectoryDescription(viewModel) << "\n\n";
    } else {
        narrative << GenerateEndingDescription(viewModel) << "\n\n";
    }
    
    return narrative.str();
}

std::string NarrativeFeedbackSystem::GenerateSilasStateDescription(const GameViewModel& viewModel) {
    std::stringstream description;
    
    // Combine stability and dependency narratives
    description << GetStabilityNarrative(viewModel.currentNight) << " ";
    description << GetDependencyNarrative(viewModel.currentNight) << " ";
    
    // Add insight narrative if applicable
    if (viewModel.activePerceptionFlags.size() > 0) {
        description << GetInsightNarrative(viewModel.currentNight) << " ";
    }
    
    return description.str();
}

std::string NarrativeFeedbackSystem::GenerateEnvironmentDescription(const GameViewModel& viewModel) {
    std::stringstream description;
    
    // Add environment marker narrative
    std::string envNarrative = GetEnvironmentMarkerNarrative(viewModel.activeEnvironmentMarkers);
    if (!envNarrative.empty()) {
        description << envNarrative << " ";
    }
    
    // Add perception flag narrative
    std::string perceptionNarrative = GetPerceptionFlagNarrative(viewModel.activePerceptionFlags);
    if (!perceptionNarrative.empty()) {
        description << perceptionNarrative << " ";
    }
    
    return description.str();
}

std::string NarrativeFeedbackSystem::GenerateTrajectoryDescription(const GameViewModel& viewModel) {
    std::stringstream description;
    
    // Describe the current trajectory based on state
    if (viewModel.currentNight >= 5) {
        description << "The pattern grows more apparent with each passing hour. The familiar rhythms of the cafe feel like a distant memory, replaced by something more insistent.";
    } else if (viewModel.currentNight >= 3) {
        description << "Subtle changes accumulate like sediment. The space feels different now, charged with an energy that wasn't there before.";
    } else {
        description << "The early signs are easy to dismiss. A slight shift in the quality of light, a barely perceptible change in the air.";
    }
    
    return description.str();
}

std::string NarrativeFeedbackSystem::GenerateEndingDescription(const GameViewModel& viewModel) {
    std::stringstream description;
    
    switch (viewModel.currentEnding) {
        case Ending::Loop:
            description << "The recognition comes slowly, then all at once. The same conversations, the same drinks, the same careful maintenance of a reality that has worn thin. The cafe extends infinitely in all directions, and you are both prisoner and warden.";
            break;
        case Ending::Sacrifice:
            description << "The last of the protective illusions crumbles. You see the truth of what you've become: a hollow vessel in a place that was never real. The cafe dissolves around you, but there is no escape from what remains.";
            break;
        case Ending::Usurpation:
            description << "The transformation is complete. What was once Silas now occupies the space between reality and fabrication. The cafe has found its true keeper, one who understands the weight of maintaining the illusion.";
            break;
        case Ending::GoldenHour:
            description << "For a moment, clarity cuts through the fog. You see the mechanism for what it is, understand your role in its maintenance. The cafe shimmers on the edge of dissolution, but you stand at its center, finally awake.";
            break;
        case Ending::Limbo:
            description << "The space between spaces. Neither fully trapped nor truly free, you exist in the pause between one heartbeat and the next. The cafe continues its eternal service to customers who may not exist.";
            break;
        case Ending::EmptyShell:
            description << "The final submission. The last thread of self dissolves into the chemical haze that has become your only reality. The cafe has claimed another soul, and the ritual continues.";
            break;
    }
    
    return description.str();
}

std::string NarrativeFeedbackSystem::GetStabilityNarrative(float stability) {
    if (stability > 80) {
        return "Silas maintains a careful composure, though the effort shows in the rigid set of his shoulders.";
    } else if (stability > 60) {
        return "The facade of normalcy holds, but there are moments when the mask slips.";
    } else if (stability > 40) {
        return "Uncertainty creeps in at the edges of his thoughts, making familiar things feel slightly off.";
    } else if (stability > 20) {
        return "The ground beneath his understanding shifts constantly now, making balance difficult.";
    } else {
        return "Fractures run through his perception, and the solid world becomes unreliable.";
    }
}

std::string NarrativeFeedbackSystem::GetVeilNarrative(float veil) {
    if (veil > 80) {
        return "The comfortable illusion remains intact, a warm blanket against uncomfortable truths.";
    } else if (veil > 60) {
        return "Small inconsistencies appear, quickly dismissed but persistent.";
    } else if (veil > 40) {
        return "The edges of reality blur, and the familiar space feels less secure.";
    } else if (veil > 20) {
        return "The protective facade shows clear signs of wear, threatening to unravel.";
    } else {
        return "The last threads of the comfortable lie strain under the weight of truth.";
    }
}

std::string NarrativeFeedbackSystem::GetDependencyNarrative(float dependency) {
    if (dependency > 80) {
        return "Chemical comfort has become the only constant, a necessary foundation for existence.";
    } else if (dependency > 60) {
        return "The need grows stronger, a familiar craving that shapes each decision.";
    } else if (dependency > 40) {
        return "The reliance deepens, each dose another link in an invisible chain.";
    } else if (dependency > 20) {
        return "The pattern of dependence establishes itself with growing certainty.";
    } else {
        return "The possibility of chemical refuge whispers from the periphery.";
    }
}

std::string NarrativeFeedbackSystem::GetInsightNarrative(float insight) {
    if (insight > 80) {
        return "Truth cuts through the fog with crystalline clarity, revealing the architecture of deception.";
    } else if (insight > 60) {
        return "Understanding accumulates like light through a prism, revealing hidden spectrums.";
    } else if (insight > 40) {
        return "Pieces of a larger puzzle begin to form recognizable patterns.";
    } else if (insight > 20) {
        return "Glimpses of deeper structures flicker at the edge of perception.";
    } else {
        return "The first hints of something beyond the surface begin to emerge.";
    }
}

std::string NarrativeFeedbackSystem::GetEnvironmentMarkerNarrative(const std::vector<EnvironmentMarker>& markers) {
    std::stringstream narrative;
    
    for (const auto& marker : markers) {
        switch (marker) {
            case EnvironmentMarker::WINDOW_FOGGY:
                narrative << "The window's glass has grown opaque, hiding whatever lies beyond. ";
                break;
            case EnvironmentMarker::BOTTLES_WORN:
                narrative << "The bottles behind the counter show signs of age and wear, their labels faded. ";
                break;
            case EnvironmentMarker::LIGHTS_FLICKERING:
                narrative << "The overhead lights pulse with irregular rhythms, casting shifting shadows. ";
                break;
            case EnvironmentMarker::WALLS_PEELING:
                narrative << "The walls reveal their age through peeling surfaces and discoloration. ";
                break;
            case EnvironmentMarker::COUNTER_CLUTTERED:
                narrative << "The bar counter accumulates debris of unknown origin. ";
                break;
            case EnvironmentMarker::MIRROR_DISTORTED:
                narrative << "The mirror reflects something that doesn't quite match what stands before it. ";
                break;
            case EnvironmentMarker::FURNITURE_SHIFTED:
                narrative << "Furniture sits at odd angles, as if moved during the night. ";
                break;
            case EnvironmentMarker::AMBIENT_CHANGED:
                narrative << "Background sounds shift subtly, creating an unfamiliar atmosphere. ";
                break;
        }
    }
    
    return narrative.str();
}

std::string NarrativeFeedbackSystem::GetPerceptionFlagNarrative(const std::vector<PerceptionFlag>& flags) {
    std::stringstream narrative;
    
    for (const auto& flag : flags) {
        switch (flag) {
            case PerceptionFlag::REALITY_FRAGMENTS:
                narrative << "Fragments of a different reality intrude on the familiar. ";
                break;
            case PerceptionFlag::SYSTEM_ANOMALIES:
                narrative << "Inconsistencies in the environment become impossible to ignore. ";
                break;
            case PerceptionFlag::PATTERN_RECOGNITION:
                narrative << "Underlying patterns reveal themselves, connecting disparate elements. ";
                break;
            case PerceptionFlag::TEMPORAL_DISPLACEMENT:
                narrative << "Time moves strangely here, with moments stretching and compressing. ";
                break;
            case PerceptionFlag::LAYERED_DECEPTION:
                narrative << "Multiple levels of fabrication become visible, each one nested within another. ";
                break;
            case PerceptionFlag::CORE_TRUTH_ACCESS:
                narrative << "Access to fundamental truths reveals the architecture of the entire construct. ";
                break;
        }
    }
    
    return narrative.str();
}