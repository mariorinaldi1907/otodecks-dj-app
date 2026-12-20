#pragma once

#include <JuceHeader.h>
#include "DJAudioPlayer.h"
#include "WaveformDisplay.h"

class DeckGUI : public Component,
                public Button::Listener, 
                public Slider::Listener, 
                public FileDragAndDropTarget, 
                public Timer
{
public:
    DeckGUI(DJAudioPlayer* player, 
           AudioFormatManager & formatManagerToUse,
           AudioThumbnailCache & cacheToUse);
    ~DeckGUI() override;

    void paint(Graphics&) override;
    void resized() override;

    // Handle button clicks (play, stop, load, etc.)
    void buttonClicked(Button*) override;

    // Handle slider changes (volume, speed, position)
    void sliderValueChanged(Slider* slider) override;

    // Handle drag-and-drop file operations
    bool isInterestedInFileDrag(const StringArray &files) override;
    void filesDropped(const StringArray &files, int x, int y) override;

    // Called periodically for tasks like updating the UI
    void timerCallback() override;

    // Handle mouse drag for the scrubber disc
    void mouseDrag(const juce::MouseEvent& event) override;

    // Update loop button state when it's pressed or released
    void buttonStateChanged(juce::Button* button) override;

    // Load an audio file into this deck (player + waveform)
    void loadFile(const juce::File& file);

private:
    // UI components for playback control
    TextButton playButton { "PLAY" };
    TextButton stopButton { "STOP" };
    TextButton loadButton { "LOAD" };
    TextButton loopButton { "LOOP" }; 

    // Sliders for volume, speed, and track position
    Slider volSlider; 
    Slider speedSlider;
    Slider posSlider;

    // Labels for the sliders
    juce::Label volLabel;
    juce::Label speedLabel;
    juce::Label posLabel;

    // Restart and mute buttons
    juce::TextButton restartButton { "Restart" }; 
    juce::TextButton muteButton { "Mute" };
    bool isMuted = false;  // Tracks if mute is active
    float previousVolume = 1.0f;  // Stores the volume before muting

    // File chooser for loading audio tracks
    FileChooser fChooser { "Select a file..." };

    // Scrubber disc for track navigation
    double scrubPosition = 0.0; // Position of the scrubber (0.0 to 1.0)

    // Track whether looping is active
    bool isLooping = false;

    // Renders the scrubber disc on the UI
    void paintScrubberDisc(juce::Graphics& g);

    // Handles scrubber interaction when dragging with the mouse
    void handleScrubberInteraction(const juce::MouseEvent& event);

    // Displays the waveform of the currently loaded track
    WaveformDisplay waveformDisplay;

    // Audio player object for controlling playback
    DJAudioPlayer* player; 

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeckGUI)
};
