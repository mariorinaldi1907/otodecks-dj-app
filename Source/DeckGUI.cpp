#include <JuceHeader.h>
#include "DeckGUI.h"

DeckGUI::DeckGUI(DJAudioPlayer* _player, 
                AudioFormatManager & formatManagerToUse,
                AudioThumbnailCache & cacheToUse)
    : player(_player), 
      waveformDisplay(formatManagerToUse, cacheToUse)
{
    // Adding buttons and sliders to the interface
    addAndMakeVisible(playButton);
    addAndMakeVisible(stopButton);
    addAndMakeVisible(loadButton);
    addAndMakeVisible(loopButton);

    addAndMakeVisible(volSlider);
    addAndMakeVisible(speedSlider);
    addAndMakeVisible(posSlider);

    addAndMakeVisible(waveformDisplay);

    // Set button colors
    playButton.setColour(juce::TextButton::buttonColourId, juce::Colours::green);
    stopButton.setColour(juce::TextButton::buttonColourId, juce::Colours::red);
    loadButton.setColour(juce::TextButton::buttonColourId, juce::Colours::orange);

    // Attach button listeners
    playButton.addListener(this);
    stopButton.addListener(this);
    loadButton.addListener(this);
    loopButton.addListener(this);

    // Attach slider listeners
    volSlider.addListener(this);
    speedSlider.addListener(this);
    posSlider.addListener(this);

    // Set slider color properties
    volSlider.setColour(juce::Slider::trackColourId, juce::Colours::green);
    volSlider.setColour(juce::Slider::thumbColourId, juce::Colours::purple);
    speedSlider.setColour(juce::Slider::trackColourId, juce::Colours::black);
    speedSlider.setColour(juce::Slider::thumbColourId, juce::Colours::green);
    posSlider.setColour(juce::Slider::trackColourId, juce::Colours::purple);
    posSlider.setColour(juce::Slider::thumbColourId, juce::Colours::blue);

    // Set slider ranges
    loopButton.setClickingTogglesState(true);
    loopButton.setColour(juce::TextButton::buttonOnColourId, juce::Colours::orange);

    volSlider.setRange(0.0, 1.0);
    volSlider.setValue(1.0);    // match the player's default gain

    // 0.25x to 4x playback speed, with 1x in the middle of the slider
    speedSlider.setRange(0.25, 4.0);
    speedSlider.setSkewFactorFromMidPoint(1.0);
    speedSlider.setValue(1.0);

    posSlider.setRange(0.0, 1.0);

    // Set up slider labels
    addAndMakeVisible(volLabel);
    volLabel.setText("Vol", juce::dontSendNotification);
    volLabel.setFont(15.0f);
    volLabel.setJustificationType(juce::Justification::centred);

    addAndMakeVisible(speedLabel);
    speedLabel.setText("Spd", juce::dontSendNotification);
    speedLabel.setFont(15.0f);
    speedLabel.setJustificationType(juce::Justification::centred);

    addAndMakeVisible(posLabel);
    posLabel.setText("Pos", juce::dontSendNotification);
    posLabel.setFont(15.0f);
    posLabel.setJustificationType(juce::Justification::centred);

    // Set up restart button
    addAndMakeVisible(restartButton);
    restartButton.setButtonText("Res");
    restartButton.setColour(juce::TextButton::buttonColourId, juce::Colours::yellow);
    restartButton.setColour(juce::TextButton::textColourOnId, juce::Colours::black);
    restartButton.setColour(juce::TextButton::textColourOffId, juce::Colours::black);
    restartButton.addListener(this);

    // Set up mute button
    addAndMakeVisible(muteButton);
    muteButton.setButtonText("Mute");
    muteButton.setColour(juce::TextButton::buttonColourId, juce::Colours::grey);
    muteButton.setColour(juce::TextButton::textColourOnId, juce::Colours::white);
    muteButton.setColour(juce::TextButton::textColourOffId, juce::Colours::black);
    muteButton.addListener(this);

    startTimer(50); // 20 updates a second for a smooth playhead
}

DeckGUI::~DeckGUI()
{
    stopTimer();
}

void DeckGUI::paint (Graphics& g)
{
    // Draw a gradient background from purple to green, with blue in the middle
    juce::ColourGradient gradient(juce::Colours::purple, 0, 0, juce::Colours::green, getWidth(), getHeight(), false);
    gradient.addColour(0.5, juce::Colours::blue);

    g.setGradientFill(gradient);
    g.fillAll();

    // Draw the scrubber disc
    paintScrubberDisc(g);
}

void DeckGUI::paintScrubberDisc(Graphics& g)
{
    // Calculate the size and position of the scrubber disc
    int scrubberSize = getWidth() / 3;
    int scrubberX = getWidth() * 0.08;
    int scrubberY = getHeight() * 0.28;

    juce::Rectangle<int> scrubberBounds(scrubberX, scrubberY, scrubberSize, scrubberSize);

    // Draw outer and inner rings of the scrubber disc
    g.setColour(juce::Colours::black);
    g.fillEllipse(scrubberBounds.toFloat());

    g.setColour(juce::Colours::orange);
    g.fillEllipse(scrubberBounds.reduced(10).toFloat());

    g.setColour(juce::Colours::black);
    g.fillEllipse(scrubberBounds.reduced(20).toFloat());

    // Draw concentric rings
    g.setColour(juce::Colours::grey);
    for (int i = 5; i <= scrubberSize / 2; i += 10)
    {
        g.drawEllipse(scrubberBounds.getX() + i, scrubberBounds.getY() + i, scrubberBounds.getWidth() - 2 * i, scrubberBounds.getHeight() - 2 * i, 2.0f);
    }

    // Draw a needle-like marker based on the scrub position
    g.setColour(juce::Colours::red);
    double angle = scrubPosition * juce::MathConstants<double>::twoPi - juce::MathConstants<double>::halfPi;
    int xEnd = scrubberBounds.getCentreX() + (scrubberSize / 2) * std::cos(angle);
    int yEnd = scrubberBounds.getCentreY() + (scrubberSize / 2) * std::sin(angle);
    g.drawLine(scrubberBounds.getCentreX(), scrubberBounds.getCentreY(), xEnd, yEnd, 2.0f);
}

void DeckGUI::resized()
{
    // Calculate layout dimensions
    double rowH = getHeight() / 8;
    double controlSectionHeight = getHeight() / 2;
    double sliderWidth = getWidth() / 8;
    double sliderHeight = controlSectionHeight * 0.8;
    int rightOffset = getWidth() - 3 * sliderWidth;
    int scrubberSize = getWidth() / 3;

    // Set the waveform display at the top (take up 2 rows)
    waveformDisplay.setBounds(0, 0, getWidth(), rowH * 2);

    // Arrange sliders close together on the right
    volSlider.setBounds(rightOffset, rowH * 2, sliderWidth, sliderHeight);
    speedSlider.setBounds(rightOffset + sliderWidth, rowH * 2, sliderWidth, sliderHeight);
    posSlider.setBounds(rightOffset + 2 * sliderWidth, rowH * 2, sliderWidth, sliderHeight);

    // Position restart and mute buttons
    int restartButtonSize = scrubberSize / 3;
    int restartButtonX = scrubberSize + (scrubberSize / 2);
    int restartButtonY = rowH * 2 + (sliderHeight - restartButtonSize) / 2;
    restartButton.setBounds(restartButtonX, restartButtonY, restartButtonSize, restartButtonSize);

    int muteButtonSize = scrubberSize / 3;
    int muteButtonX = restartButtonX;
    int muteButtonY = restartButton.getBottom() + 10;
    muteButton.setBounds(muteButtonX, muteButtonY, muteButtonSize, muteButtonSize);

    // Position play and stop buttons side by side
    double buttonWidth = getWidth() / 2;
    playButton.setBounds(0, rowH * 6, buttonWidth, rowH);
    stopButton.setBounds(buttonWidth, rowH * 6, buttonWidth, rowH);

    // Position load and loop buttons at the bottom
    loadButton.setBounds(0, rowH * 7, buttonWidth, rowH);
    loopButton.setBounds(buttonWidth, rowH * 7, buttonWidth, rowH);

    // Position labels directly below sliders
    volLabel.setBounds(volSlider.getX(), volSlider.getBottom(), sliderWidth, 20);
    speedLabel.setBounds(speedSlider.getX(), speedSlider.getBottom(), sliderWidth, 20);
    posLabel.setBounds(posSlider.getX(), posSlider.getBottom(), sliderWidth, 20);

    // Set slider styles
    volSlider.setSliderStyle(juce::Slider::LinearVertical);
    speedSlider.setSliderStyle(juce::Slider::LinearVertical);
    posSlider.setSliderStyle(juce::Slider::LinearVertical);

    // Ensure the number box (value display) is shown above the slider
    volSlider.setTextBoxStyle(juce::Slider::TextBoxAbove, false, 50, 20);
    speedSlider.setTextBoxStyle(juce::Slider::TextBoxAbove, false, 50, 20);
    posSlider.setTextBoxStyle(juce::Slider::TextBoxAbove, false, 50, 20);
}

void DeckGUI::mouseDrag(const juce::MouseEvent& event)
{
    handleScrubberInteraction(event);
}

void DeckGUI::handleScrubberInteraction(const juce::MouseEvent& event)
{
    // Handle scrubber interaction for adjusting track position
    int scrubberSize = getWidth() / 3;
    int scrubberX = getWidth() * 0.08;
    int scrubberY = getHeight() * 0.28;

    juce::Rectangle<int> scrubberBounds(scrubberX, scrubberY, scrubberSize, scrubberSize);

    if (scrubberBounds.contains(event.position.toInt()))
    {
        int centerX = scrubberBounds.getCentreX();
        int centerY = scrubberBounds.getCentreY();
        double dx = event.position.x - centerX;
        double dy = event.position.y - centerY;
        double angle = std::atan2(dy, dx) + juce::MathConstants<double>::halfPi;

        if (angle < 0)
            angle += juce::MathConstants<double>::twoPi;

        scrubPosition = angle / juce::MathConstants<double>::twoPi;

        if (player != nullptr)
        {
            player->setPositionRelative(scrubPosition);
        }

        repaint();
    }
}

void DeckGUI::buttonClicked(Button* button)
{
    if (button == &playButton)
    {
        player->start();
    }
    else if (button == &stopButton)
    {
        player->stop();
    }
    else if (button == &loadButton)
    {
        auto fileChooserFlags = FileBrowserComponent::canSelectFiles;
        fChooser.launchAsync(fileChooserFlags, [this](const FileChooser& chooser)
        {
            loadFile(chooser.getResult());
        });
    }
    else if (button == &loopButton)
    {
        // LOOP is a toggle: press once to loop the track, press again to stop looping
        isLooping = loopButton.getToggleState();
    }
    else if (button == &restartButton)
    {
        player->setPosition(0.0);  // Restart the track from the beginning
    }
    else if (button == &muteButton)
    {
        if (!isMuted)
        {
            previousVolume = volSlider.getValue();  // Save the current volume
            volSlider.setValue(0.0);  // Set volume to 0 (mute)
            isMuted = true;
            muteButton.setButtonText("Unmute");
        }
        else
        {
            volSlider.setValue(previousVolume);  // Restoring the previous volume
            isMuted = false;
            muteButton.setButtonText("Mute");
        }
    }
}

void DeckGUI::buttonStateChanged(Button*)
{
}

void DeckGUI::sliderValueChanged(Slider *slider)
{
    if (slider == &volSlider)
    {
        player->setGain(slider->getValue());
    }

    if (slider == &speedSlider)
    {
        player->setSpeed(slider->getValue());
    }
    
    if (slider == &posSlider)
    {
        player->setPositionRelative(slider->getValue());
    }
}

bool DeckGUI::isInterestedInFileDrag(const StringArray &files)
{
    return true; 
}

void DeckGUI::filesDropped(const StringArray &files, int x, int y)
{
    if (files.size() == 1)
    {
        loadFile(File{files[0]});
    }
}

void DeckGUI::loadFile(const juce::File& file)
{
    if (! file.existsAsFile())
        return; // dialog cancelled or file missing

    player->loadURL(URL{file});
    waveformDisplay.loadURL(URL{file});
}

void DeckGUI::timerCallback()
{
    // Update waveform position and handle looping
    waveformDisplay.setPositionRelative(player->getPositionRelative());

    if (isLooping && player->getPositionRelative() >= 0.95)
    {
        player->setPositionRelative(0.0);  // Loop back to the start
    }
}
