cmake_minimum_required(VERSION 3.10)
project(CozyNookAnchor)

set(CMAKE_CXX_STANDARD 17)

# Include directories
include_directories(include)

# Core system source files (for tests and simulator - no graphics)
set(CORE_SOURCES
    src/DrinkSystem.cpp
    src/DialogueToneSystem.cpp
    src/NightManager.cpp
    src/KnowledgeSystem.cpp
    src/EndingResolver.cpp
    src/EntropySystem.cpp
    src/Game.cpp
#    src/Serialization.cpp  # COMMENTED: dead code
    src/CozyNookGame.cpp
#    src/DrinkInterface.cpp  # COMMENTED: dead code
#    src/SaveManager.cpp  # COMMENTED: dead code
    src/EnvironmentMemorySystem.cpp
    src/ReactionMetadataSystem.cpp
    src/FeedbackEventSystem.cpp
    src/EndingContextTagSystem.cpp
    src/PerceptionFlagSystem.cpp
    src/NarrativeFeedbackSystem.cpp
    src/DialogueManager.cpp
)

# Graphics source files (for main executable only)
set(GRAPHICS_SOURCES
#    src/DialogueBox.cpp  # COMMENTED: dead code
#    src/ParserInterface.cpp  # COMMENTED: dead code
#    src/EndingScenePlayer.cpp  # COMMENTED: dead code
#    src/MenuUI.cpp  # COMMENTED: dead code
    src/UIDialogueArea.cpp
    src/UIChoiceArea.cpp
    src/UIEnvironmentArea.cpp
    src/UIGlobalCues.cpp
    src/UIFeedbackRenderer.cpp
    src/GameUIController.cpp
)

# All source files (for main executable)
set(ALL_SOURCES
    ${CORE_SOURCES}
    ${GRAPHICS_SOURCES}
#    src/EnvironmentRenderer.cpp  # COMMENTED: dead code
#    src/AudioAdapter.cpp  # COMMENTED: dead code
)

# Main executable
add_executable(cozy_nook
    src/main.cpp
    ${ALL_SOURCES}
)
target_compile_definitions(cozy_nook PRIVATE SFML_SYSTEM)

# Test executable
add_executable(tests
    tests/AllTests.cpp
    ${CORE_SOURCES}
)

# Simulator executable
add_executable(simulator
    src/Simulator.cpp
    ${CORE_SOURCES}
)

# Policy simulator executable
add_executable(policy_simulator
    src/policy_simulator_main.cpp
    src/PolicySimulator.cpp
    ${CORE_SOURCES}
)

# Ending test executable
add_executable(ending_test
    src/ending_test_main.cpp
    src/PolicySimulator.cpp
    ${CORE_SOURCES}
)

# ViewModel test executable
add_executable(viewmodel_tests
    tests/ViewModelTests.cpp
    ${CORE_SOURCES}
)

# Ending solver executable
add_executable(ending_solver
    src/tools/EndingSolver.cpp
    ${CORE_SOURCES}
)

# Link SFML libraries to executables that need them
target_link_libraries(cozy_nook sfml-graphics sfml-window sfml-system sfml-audio)
target_link_libraries(simulator sfml-graphics sfml-window sfml-system)

# Set output directories
set_target_properties(cozy_nook tests simulator viewmodel_tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Logic Verifier Tool
add_executable(logic_verifier src/tools/LogicVerifier.cpp ${CORE_SOURCES})