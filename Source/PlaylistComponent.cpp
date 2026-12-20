#include <JuceHeader.h>
#include "PlaylistComponent.h"

PlaylistComponent::PlaylistComponent()
{
    addAndMakeVisible(importButton);
    importButton.addListener(this);

    addAndMakeVisible(table);

    table.getHeader().addColumn("Track Title", 1, 200);
    table.getHeader().addColumn("Length", 2, 100);
    table.getHeader().addColumn("Load to Deck 1", 3, 100);
    table.getHeader().addColumn("Load to Deck 2", 4, 100);
    table.getHeader().addColumn("Delete", 5, 100);

    table.setRowHeight(30);
    table.setModel(this);

    table.updateContent();
}

PlaylistComponent::~PlaylistComponent() {}

void PlaylistComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::darkviolet);
}

void PlaylistComponent::resized()
{
    auto area = getLocalBounds();
    importButton.setBounds(area.removeFromBottom(30));

    auto totalWidth = area.getWidth();
    table.getHeader().setColumnWidth(1, totalWidth * 0.4);
    table.getHeader().setColumnWidth(2, totalWidth * 0.2);
    table.getHeader().setColumnWidth(3, totalWidth * 0.13);
    table.getHeader().setColumnWidth(4, totalWidth * 0.13);
    table.getHeader().setColumnWidth(5, totalWidth * 0.14);

    table.setBounds(area);
}

void PlaylistComponent::buttonClicked(juce::Button* button)
{
    if (button == &importButton)
    {
        importTrack();
        return;
    }

    auto* trackButton = dynamic_cast<TrackButton*>(button);
    if (trackButton == nullptr || trackButton->rowNumber >= (int) tracks.size())
        return;

    const int row = trackButton->rowNumber;
    if (trackButton->columnId == 3 || trackButton->columnId == 4)
    {
        if (onLoadToDeck)
            onLoadToDeck(trackButton->columnId == 3 ? 1 : 2, tracks[(size_t) row].file);
    }
    else if (trackButton->columnId == 5)
    {
        tracks.erase(tracks.begin() + row);
        table.updateContent();
        table.repaint();
    }
}

void PlaylistComponent::importTrack()
{
    chooser = std::make_unique<juce::FileChooser>("Select a track to load...", juce::File{}, "*.wav;*.mp3;*.aiff;*.flac");

    chooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
        [this](const juce::FileChooser& fc)
        {
            juce::File file = fc.getResult();
            if (file != juce::File{})
            {
                juce::AudioFormatManager formatManager;
                formatManager.registerBasicFormats();

                std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(file));

                if (reader)
                {
                    Track newTrack{
                        file.getFileNameWithoutExtension(),
                        reader->lengthInSamples / reader->sampleRate,
                        file
                    };

                    tracks.push_back(newTrack);
                    table.updateContent();
                }
            }
        });
}

int PlaylistComponent::getNumRows()
{
    return (int) tracks.size();
}

void PlaylistComponent::paintRowBackground(juce::Graphics& g, int rowNumber, int width, int height, bool rowIsSelected)
{
    g.fillAll(rowIsSelected ? juce::Colours::limegreen : juce::Colours::darkviolet);
}

void PlaylistComponent::paintCell(juce::Graphics& g, int rowNumber, int columnId, int width, int height, bool rowIsSelected)
{
    g.setColour(juce::Colours::white);

    if (rowNumber < (int) tracks.size())
    {
        const auto& track = tracks[rowNumber];

        if (columnId == 1)
            g.drawText(track.title, 2, 0, width - 4, height, juce::Justification::centredLeft, true);
        else if (columnId == 2)
            g.drawText(juce::String(track.length, 2) + " s", 2, 0, width - 4, height, juce::Justification::centredLeft, true);
    }
}

juce::Component* PlaylistComponent::refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected, Component* existingComponentToUpdate)
{
    if (columnId == 3 || columnId == 4)
    {
        if (!existingComponentToUpdate)
        {
            TrackButton* btn = new TrackButton(columnId == 3 ? "Load 1" : "Load 2", rowNumber, columnId);
            btn->setColour(juce::TextButton::buttonColourId, juce::Colours::dodgerblue);
            btn->addListener(this);
            existingComponentToUpdate = btn;
        }
    }
    else if (columnId == 5)
    {
        if (!existingComponentToUpdate)
        {
            TrackButton* btn = new TrackButton("Delete", rowNumber, columnId);
            btn->setColour(juce::TextButton::buttonColourId, juce::Colours::red);
            btn->addListener(this);
            existingComponentToUpdate = btn;
        }
    }

    if (auto* trackButton = dynamic_cast<TrackButton*>(existingComponentToUpdate))
    {
        trackButton->rowNumber = rowNumber;
    }

    return existingComponentToUpdate;
}
