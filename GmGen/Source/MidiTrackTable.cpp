/*
  ==============================================================================

    MidiTrackTable.cpp
    Created: 21 Nov 2026 11:34:22pm
    Author:  yaega

  ==============================================================================
*/

#include <JuceHeader.h>
#include "MidiTrackTable.h"
#include "Midi.h"

//==============================================================================
MidiTrackTable::MidiTrackTable()
{
    // In your constructor, you should add any child components, and
    // initialise any special settings that your component needs.

}

MidiTrackTable::~MidiTrackTable()
{
}

void MidiTrackTable::paint (juce::Graphics& g)
{
    /* This demo code just fills the component's background and
       draws some placeholder text to get you started.

       You should replace everything in this method with your own
       drawing code..
    */

    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));   // clear the background

}

void MidiTrackTable::resized()
{
    // This method is where you should set the bounds of any child
    // components that your component contains..

}

int MidiTrackTable::getNumRows()
{
    return 0;
}

void MidiTrackTable::paintRowBackground(juce::Graphics& g, int rowNumber, int width, int height, bool rowIsSelected)
{}

void MidiTrackTable::paintCell(juce::Graphics & g, int rowNumber, int columnId, int width, int height, bool rowIsSelected)
{}
