/*
  ==============================================================================

    MidiTrackTable.h
    Created: 21 Nov 2026 11:34:22pm
    Author:  yaega

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/*
*/
class MidiTrackTable  : public juce::Component
    , public juce::TableListBoxModel
{
public:
    MidiTrackTable();
    ~MidiTrackTable() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    int getNumRows() override;

    void paintRowBackground(juce::Graphics& g,
        int rowNumber,
        int width, int height,
        bool rowIsSelected);

    void paintCell(juce::Graphics& g,
        int rowNumber,
        int columnId,
        int width, int height,
        bool rowIsSelected);

    void setMidi(class Midi* midi) { m_midi = midi; }
private:
    class Midi* m_midi;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiTrackTable)
};
