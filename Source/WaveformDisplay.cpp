#include <JuceHeader.h>
#include "WaveformDisplay.h"

WaveformDisplay::WaveformDisplay(AudioFormatManager & 	formatManagerToUse,
                                 AudioThumbnailCache & 	cacheToUse) :
                                 audioThumb(1000, formatManagerToUse, cacheToUse), 
                                 fileLoaded(false), 
                                 position(0)
                          
{
  audioThumb.addChangeListener(this);
}

WaveformDisplay::~WaveformDisplay()
{
}

void WaveformDisplay::paint (Graphics& g)
{
    // Set a gradient background from black (top) to light blue (bottom)
    juce::ColourGradient gradient(juce::Colours::black, 0, 0, juce::Colours::lightblue, 0, getHeight(), false);
    g.setGradientFill(gradient);
    g.fillAll();  // Fill the background with the gradient

    // Draw an outline around the component
    g.setColour(Colours::darkgrey);
    g.drawRect(getLocalBounds(), 2);  // Thicker border for better visibility

    if (fileLoaded)
    {
        // Drawing  the waveform if a file is being loaded
        g.setColour(Colours::orange);
        audioThumb.drawChannel(g, getLocalBounds(), 0, audioThumb.getTotalLength(), 0, 1.0f);

        // Draw a position marker
        g.setColour(Colours::lightgreen);
        g.drawRect(position * getWidth(), 0, getWidth() / 20, getHeight());
    }
    else
    {
        // Set new font style and color for the "File not loaded" message
        g.setFont(juce::Font("Arial", 22.0f, juce::Font::bold));
        g.setColour(juce::Colours::white);

        // Draw the text in the center of the component
        g.drawText("No file has been loaded yet", getLocalBounds().withSizeKeepingCentre(300, 100), juce::Justification::centred, true);
    }
}


void WaveformDisplay::resized()
{

}

void WaveformDisplay::loadURL(URL audioURL)
{
  audioThumb.clear();
  fileLoaded  = audioThumb.setSource(new URLInputSource(audioURL));
  if (fileLoaded)
  {
    std::cout << "wfd: loaded! " << std::endl;
    repaint();
  }
  else {
    std::cout << "wfd: not loaded! " << std::endl;
  }

}

void WaveformDisplay::changeListenerCallback (ChangeBroadcaster *source)
{
    std::cout << "wfd: change received! " << std::endl;

    repaint();

}

void WaveformDisplay::setPositionRelative(double pos)
{
  if (pos != position)
  {
    position = pos;
    repaint();
  }

  
}




