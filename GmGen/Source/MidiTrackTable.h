#pragma once

#include <JuceHeader.h>

//==============================================================================
/*
*/
class MidiTrackTable  : public juce::Component
    , public juce::TableListBoxModel
{
public:
    MidiTrackTable(class Midi*& midi);

    ~MidiTrackTable();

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

    juce::Component* refreshComponentForCell(int rowNumber, int columnId, bool /*isRowSelected*/,
        juce::Component* existingComponentToUpdate) override;

    juce::String getText(const int columnNumber, const int rowNumber) const;

    void setText(const int columnNumber, const int rowNumber, const juce::String& newText);

    juce::TableListBox& getTableListBox() { return _table; }

    void deleteSelectedTrack();
private:
    class EditableTextCustomComponent : public juce::Label
    {
    public:
        EditableTextCustomComponent(MidiTrackTable& td)
            : owner(td)
        {
            setEditable(false, true, false);
        }

        void mouseDown(const juce::MouseEvent& event) override
        {
            owner._table.selectRowsBasedOnModifierKeys(row, event.mods, false);

            Label::mouseDown(event);
        }

        void textWasEdited() override
        {
            owner.setText(columnId - 1, row, getText());
        }

        void setRowAndColumn(const int newRow, const int newColumn)
        {
            row = newRow;
            columnId = newColumn;
            setText(owner.getText(columnId - 1, row), juce::dontSendNotification);
        }

    private:
        MidiTrackTable& owner;
        int row, columnId;
        juce::Colour textColour;
    };

    class CustomComboBox : public juce::ComboBox
    {
    public:
        CustomComboBox(MidiTrackTable& td);

        void mouseDown(const juce::MouseEvent& event) override
        {
            owner._table.selectRowsBasedOnModifierKeys(row, event.mods, false);

            juce::ComboBox::mouseDown(event);
        }

        void setRowAndColumn(const int newRow, const int newColumn)
        {
            row = newRow;
            columnId = newColumn;
            setText(owner.getText(columnId - 1, row), juce::dontSendNotification);
        }

    private:
        MidiTrackTable& owner;
        int row, columnId;
        juce::Colour textColour;
    };

    class Midi*& _midi;
    juce::TableListBox _table{ {}, this };
    juce::Font _font{ 14.0f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiTrackTable)
};
