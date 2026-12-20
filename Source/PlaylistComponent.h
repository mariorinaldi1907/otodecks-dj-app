#pragma once
#include <JuceHeader.h>
#include <vector>
#include <functional>
#include <memory>

class TrackButton : public juce::TextButton
{
public:
    TrackButton(const juce::String& buttonText, int row, int column)
        : juce::TextButton(buttonText), rowNumber(row), columnId(column) {}

    int rowNumber;
    int columnId;
};

class PlaylistComponent : public juce::Component, public juce::Button::Listener, public juce::TableListBoxModel
{
public:
    PlaylistComponent();
    ~PlaylistComponent() override;

    void paint(juce::Graphics&) override;
    void resized() override;
    int getNumRows() override;
    void paintRowBackground(juce::Graphics& g, int rowNumber, int width, int height, bool rowIsSelected) override;
    void paintCell(juce::Graphics& g, int rowNumber, int columnId, int width, int height, bool rowIsSelected) override;
    juce::Component* refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected, Component* existingComponentToUpdate) override;
    void buttonClicked(juce::Button* button) override;

    // Called when the user presses "Load 1" / "Load 2" (deckNumber is 1 or 2)
    std::function<void(int deckNumber, const juce::File& file)> onLoadToDeck;

private:
    juce::TableListBox table;
    juce::TextButton importButton{"Import Track"};
    struct Track {
        juce::String title;
        double length; 
        juce::File file;
    };
    std::vector<Track> tracks;
    // Must outlive the async dialog, so it is a member rather than a local
    std::unique_ptr<juce::FileChooser> chooser;
    void importTrack();
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlaylistComponent)
};
