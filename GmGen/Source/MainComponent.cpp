#include "MainComponent.h"
#include "Midi.h"
#include "MidiTrackTable.h"

//==============================================================================
MainComponent::MainComponent()
    :midi(nullptr)
    ,table(new MidiTrackTable(midi))
{
    setSize (800, 600);

    addAndMakeVisible(menuBar);

    addAndMakeVisible(table);
}

MainComponent::~MainComponent()
{
    delete table;

    delete midi;
}

//==============================================================================
void MainComponent::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
}

void MainComponent::resized()
{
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
        menu.addItem(open, "Open MIDI");
        midi ? menu.addItem(save, "Save", true) : menu.addItem(save, "Save", false);
        break;

    case 1:
        midi ? menu.addItem(deleteTrack, "Delete Selected Track", true) :  
            menu.addItem(deleteTrack, "Delete Selected Track", false);
        break;
    }

    return menu;
}

void MainComponent::menuItemSelected(int menuItemID, int topLevelMenuIndex)
{
    switch (menuItemID)
    {
    case open:
        openMidi();
        break;
    case save:
        saveMidi();
        break;
    case deleteTrack:
        onClickDeleteTrack();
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

            midi->loadFromBuffer(data);

            table->getTableListBox().updateContent();
        });
}

void MainComponent::saveMidi()
{
    chooser = std::make_unique<juce::FileChooser>("Select Directory To Save MIDI", juce::File{}, "*.mid");
    chooser->launchAsync(juce::FileBrowserComponent::saveMode,
        [this] (const juce::FileChooser& fc) 
        {
            juce::File file = fc.getResult();
            file.replaceWithData(nullptr, 0);

            juce::FileOutputStream fostream(file);
            if (fostream.failedToOpen())
            {
                juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon, "Error", "Failed to open file for writing.");
                return;
            }

            // Create Edited MIDI Buffer
            std::vector<uint8_t>& buffer = midi->exportDataToWriteFile();

            fostream.write(buffer.data(), buffer.size());
        }
    );
}

void MainComponent::onClickDeleteTrack()
{
    table->deleteSelectedTrack();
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
