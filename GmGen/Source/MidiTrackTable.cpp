#include <JuceHeader.h>
#include "MidiTrackTable.h"
#include "Midi.h"
#include "GmInstruments.h"

//==============================================================================
MidiTrackTable::MidiTrackTable(Midi*& midi)
    :_midi(midi)
{
    addAndMakeVisible(_table);

    int width = 100;
    _table.getHeader().addColumn("No", 1, width);
    _table.getHeader().addColumn("Track Name", 2, width);
    _table.getHeader().addColumn("Instrument", 3, width);

    _table.setColour(juce::ListBox::outlineColourId, juce::Colours::grey);
    //_table.setOutlineThickness(1);
    //_table.getHeader().setSortColumnId(1, true);
    _table.setMultipleSelectionEnabled(true);
    
}

MidiTrackTable::~MidiTrackTable()
{
    _table.setModel(nullptr);
}

void MidiTrackTable::resized()
{
    _table.setBoundsInset(juce::BorderSize<int>(8));
    auto area = _table.getBounds();
    int width = area.removeFromLeft(30).getWidth();
    _table.getHeader().setColumnWidth(1, width);
    _table.getHeader().setColumnWidth(2, area.removeFromLeft(area.getWidth() / 2).getWidth());
    _table.getHeader().setColumnWidth(3, area.getWidth());
}

int MidiTrackTable::getNumRows()
{
    return _midi != nullptr ? _midi->getTracks().size() - 1 : 0;
}

void MidiTrackTable::paintRowBackground(juce::Graphics& g, int rowNumber, int width, int height, bool rowIsSelected)
{
    auto alternateColour = getLookAndFeel().findColour(juce::ListBox::backgroundColourId)
        .interpolatedWith(getLookAndFeel().findColour(juce::ListBox::textColourId), 0.03f);
    if (rowIsSelected)
        g.fillAll(juce::Colours::lightblue);
    else if (rowNumber % 2)
        g.fillAll(alternateColour);
}

void MidiTrackTable::paintCell(juce::Graphics & g, int rowNumber, int columnId, int width, int height, bool rowIsSelected)
{
    g.setColour(rowIsSelected ? juce::Colours::darkblue : getLookAndFeel().findColour(juce::ListBox::textColourId));  // [5]
    g.setFont(_font);

    const auto& track = _midi->getTracks()[rowNumber + 1];
    juce::String elements[] = { juce::String(rowNumber + 1), juce::String(track->trackName.c_str()), juce::String(track->instrumentNumber) };
    juce::String& text = elements[columnId  - 1];

    g.drawText(text, 2, 0, width - 4, height, juce::Justification::centredLeft, true);
    g.setColour(getLookAndFeel().findColour(juce::ListBox::backgroundColourId));
    g.fillRect(width - 1, 0, 1, height);
}

juce::Component* MidiTrackTable::refreshComponentForCell(int rowNumber, int columnId, bool , juce::Component* existingComponentToUpdate)
{

    if (columnId == 2)
    {
        auto* textLabel = static_cast<EditableTextCustomComponent*> (existingComponentToUpdate);

        if (textLabel == nullptr)
            textLabel = new EditableTextCustomComponent(*this);

        textLabel->setRowAndColumn(rowNumber, columnId);
        return textLabel;
    }
    else if (columnId == 3)
    {
        auto* comboBox = static_cast<CustomComboBox*> (existingComponentToUpdate);

        if (comboBox == nullptr) 
        {
            comboBox = new CustomComboBox(*this);

            juce::String text;
            if (_midi->getTracks()[rowNumber + 1]->getChannel() == 9)
            {
                uint8_t drumsNumber = 128;
                _midi->getTracks()[rowNumber + 1]->instrumentNumber = drumsNumber;
                text = gmInstruments[drumsNumber];
            }
            else
            {
                text = getText(columnId - 1, rowNumber);
            }
            
            comboBox->setText(text, juce::dontSendNotification);
        }
            

        comboBox->setRowAndColumn(rowNumber, columnId);
        return comboBox;
    }

    jassert(existingComponentToUpdate == nullptr);
    return nullptr;
}

juce::String MidiTrackTable::getText(const int columnNumber, const int rowNumber) const
{
    const auto& track = _midi->getTracks()[rowNumber + 1];
    juce::String elements[] = { juce::String(rowNumber + 1), juce::String(track->trackName.c_str()), juce::String(gmInstruments[track->instrumentNumber]) };
    juce::String text = elements[columnNumber];
    return text;
}

void MidiTrackTable::setText(const int columnNumber, const int rowNumber, const juce::String& newText)
{
    switch (columnNumber)
    {
    case 0:

        break;
    case 1:
        _midi->getTracks()[rowNumber + 1]->trackName = newText.toStdString();
        break;

    case 2:
        for (auto iter = gmInstruments.begin(); iter != gmInstruments.end(); ++iter)
        {
            if (juce::String(iter->second) == newText)
            {
                _midi->getTracks()[rowNumber + 1]->instrumentNumber = iter->first;
                break;
            }
        }
        break;
    }
}

void MidiTrackTable::deleteSelectedTrack()
{
    auto& selectedRows = _table.getSelectedRows();
    
    int i = 0;
	for (auto& track : _midi->getTracks())
	{
		if (selectedRows.contains(i - 1))
		{
			_midi->getTracks().erase(_midi->getTracks().begin() + i);
		}

        ++i;
	}

    _table.updateContent();
    _table.deselectAllRows();
}

MidiTrackTable::CustomComboBox::CustomComboBox(MidiTrackTable& td)
    :owner(td)
{
    for (int i = 0; i <= 128; ++i)
    {
        addItem(gmInstruments[i], i + 1);
    }

    onChange = [this] { owner.setText(columnId - 1, row, getText()); };
}
