#include "MainComponent.h"
#include "Midi.h"
#include "MidiTrackTable.h"

//==============================================================================
MainComponent::MainComponent()
    :midi(nullptr)
    ,table(new MidiTrackTable())
{
    setSize (800, 600);

    addAndMakeVisible(menuBar);

    addAndMakeVisible(table);
}

MainComponent::~MainComponent()
{
    delete table;
}

//==============================================================================
void MainComponent::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
}

void MainComponent::resized()
{
    // This is called when the MainComponent is resized.
    // If you add any child components, this is where you should
    // update their positions.

    auto area = getLocalBounds();

    int menuBarHeight = 24;
    menuBar.setBounds(area.removeFromTop(menuBarHeight));

    table->setBounds(area);
}

juce::StringArray MainComponent::getMenuBarNames()
{
    return {"File", "Edit"};
}

juce::PopupMenu MainComponent::getMenuForIndex(int menuIndex, const juce::String& menuName)
{
    juce::PopupMenu menu;

    switch (menuIndex)
    {
    case 0:
        menu.addItem(openMIDI, "Open MIDI");
        menu.addItem(saveGm, "Save");
        break;

    case 1:
        menu.addItem(deleteTrack, "Delete Selected Track");
        break;
    }

    return menu;
}

void MainComponent::menuItemSelected(int menuItemID, int topLevelMenuIndex)
{
    switch (menuItemID)
    {
    case openMIDI:
        openMidi();
        break;
    case saveGm:
        break;
    case deleteTrack:
        break;
    }
}

void MainComponent::openMidi()
{
    chooser = std::make_unique<juce::FileChooser>("Choose directory to save sound set", juce::File{}, "*.midi;*.mid");
    chooser->launchAsync(juce::FileBrowserComponent::openMode, 
        [this](const juce::FileChooser& fc) 
        {
            juce::File file = fc.getResult();
            std::vector<uint8_t>& data = static_cast<std::vector<uint8_t>>(readFile(file));

            if (midi) delete midi;
            midi = new Midi();

            midi->load(data);
        });
}

std::vector<uint8_t>& MainComponent::readFile(juce::File& file)
{
    juce::FileInputStream fistream(file);

    if (!file.existsAsFile()) throw std::runtime_error("File does not exist");

    juce::MemoryBlock memoryBlock;

    if (!file.loadFileAsData(memoryBlock)) throw std::runtime_error("Failed to load file as data");


    auto size = memoryBlock.getSize();
    std::vector<uint8_t>* fileData =
        new std::vector<uint8_t>(static_cast<uint8_t*>(memoryBlock.getData()), static_cast<uint8_t*>(memoryBlock.getData()) + size);

    return *fileData;
}
