cmake_minimum_required(VERSION 3.22)
project(OtoDecks VERSION 1.0.0)

# Point JUCE_DIR at a local JUCE checkout, e.g.
#   cmake -B build -DJUCE_DIR=/Applications/JUCE
# If it is not set, JUCE 8 is downloaded automatically.
set(JUCE_DIR "" CACHE PATH "Path to a local JUCE source folder")
if(JUCE_DIR)
    add_subdirectory(${JUCE_DIR} JUCE)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.1
        GIT_SHALLOW ON)
    FetchContent_MakeAvailable(JUCE)
endif()

juce_add_gui_app(OtoDecks
    PRODUCT_NAME "OtoDecks"
    COMPANY_NAME "N Mario Rinaldi")

juce_generate_juce_header(OtoDecks)

target_sources(OtoDecks PRIVATE
    Source/Main.cpp
    Source/MainComponent.cpp
    Source/DJAudioPlayer.cpp
    Source/DeckGUI.cpp
    Source/WaveformDisplay.cpp
    Source/PlaylistComponent.cpp)

target_compile_definitions(OtoDecks PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_APPLICATION_NAME_STRING="$<TARGET_PROPERTY:OtoDecks,JUCE_PRODUCT_NAME>"
    JUCE_APPLICATION_VERSION_STRING="$<TARGET_PROPERTY:OtoDecks,JUCE_VERSION>"
    JUCE_DISPLAY_SPLASH_SCREEN=0)

target_link_libraries(OtoDecks
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags)
