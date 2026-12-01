#pragma once

#include <JuceHeader.h>
#include <vector>

class MainComponent  : public juce::Component
    , public juce::MenuBarModel
{
public:
    //==============================================================================
    MainComponent();
    ~MainComponent() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

    // MenuBarModel Overrides
    juce::StringArray getMenuBarNames() override;
    juce::PopupMenu getMenuForIndex(int menuIndex, const juce::String& menuName) override;
    void menuItemSelected(int menuItemID, int topLevelMenuIndex) override;

    //==============================================================================

    void openMidi();

    void saveMidi();

	void onClickDeleteTrack();

    std::vector<uint8_t>& readFile(juce::File& file);

private:
    enum MenuItemId
    {
        open = 1,
        save,
        deleteTrack
    };

    juce::MenuBarComponent menuBar{ this };

    std::unique_ptr<juce::FileChooser> chooser;

    class Midi* midi;

    class MidiTrackTable* table;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
