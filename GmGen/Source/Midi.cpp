#include "Midi.h"

int arrToInt(uint8_t* arr, size_t size);
std::vector<uint8_t>& snipVariableLength(BufferReader<uint8_t>& br);
int variableLengthToInt(uint8_t* arr, size_t size);
int readVariableLength(BufferReader<uint8_t>& br);

Midi::Midi()
    :_header(new Header())
{}

bool Midi::load(std::vector<uint8_t>& data)
{
    if (data.size() <= 0) return false;

    BufferReader<uint8_t> br(data.data(), data.size());

    br.read(_header->MThd, sizeof(_header->MThd));
    br.read(_header->dataSize, sizeof(_header->dataSize));
    br.read(_header->format, sizeof(_header->format));
    br.read(_header->numTrack, sizeof(_header->numTrack));
    br.read(_header->timeUnit, sizeof(_header->timeUnit));

    for (int trackNumber = 0; trackNumber < arrToInt(_header->numTrack, sizeof(_header->numTrack)); ++trackNumber)
    {
        Track* track = new Track();
        br.read(track->MTrk, sizeof(track->MTrk));
        br.read(track->dataSize, sizeof(track->dataSize));

        while (true)
        {
            std::vector<uint8_t>& deltaTimeArr = snipVariableLength(br);

            uint8_t firstByte;
            br.read(&firstByte, 1);

            auto readMidiEvent = [&](size_t size) {
                MidiEvent* event = new MidiEvent(deltaTimeArr, firstByte);
                uint8_t* command = new uint8_t[size];
                br.read(command, size);
                event->setData(command, size);

                return event;
                };

            if ((firstByte & 0b11110000) == 0x80)
            {
                MidiEvent* event = readMidiEvent(2);
                track->data.emplace_back(event);
            }
            else if ((firstByte & 0b11110000) == 0x90)
            {
                MidiEvent* event = readMidiEvent(2);
                track->data.emplace_back(event);
            }
            else if ((firstByte & 0b11110000) == 0xA0)
            {
                MidiEvent* event = readMidiEvent(2);
                track->data.emplace_back(event);
            }
            else if ((firstByte & 0b11110000) == 0xB0)
            {
                MidiEvent* event = readMidiEvent(2);
                track->data.emplace_back(event);
            }
            else if ((firstByte & 0b11110000) == 0xC0)
            {
                MidiEvent* event = readMidiEvent(1);
                char instrument = event->getData()[0];
                track->instrumentNumber = instrument;
                track->data.emplace_back(event);
            }
            else if ((firstByte & 0b11110000) == 0xD0)
            {
                MidiEvent* event = readMidiEvent(1);
                track->data.emplace_back(event);
            }
            else if ((firstByte & 0b11110000) == 0xE0)
            {
                MidiEvent* event = readMidiEvent(2);
                track->data.emplace_back(event);
            }
            else if (firstByte == 0xF0) // System Exclusive Message
            {
                std::vector<uint8_t>& variableLengthData = snipVariableLength(br);
                int dataLength = variableLengthToInt(variableLengthData.data(), variableLengthData.size());

                SysExMessage* message = new SysExMessage(deltaTimeArr, firstByte);
                uint8_t* data = new uint8_t[dataLength];
                br.read(data, dataLength);
                message->setDataSize(variableLengthData.data(), variableLengthData.size());
                message->setData(data, dataLength);

                track->data.emplace_back(message);
            }
            else if (firstByte == 0xFF)
            {
                uint8_t eventType;
                br.read(&eventType, 1);

                std::vector<uint8_t>& variableLengthArr = snipVariableLength(br);
                int dataLength = variableLengthToInt(variableLengthArr.data(), variableLengthArr.size());

                if (eventType == 0x2F) break; // Track End

                uint8_t* data = new uint8_t[dataLength];
                br.read(data, dataLength);

                MetaEvent* event = new MetaEvent(deltaTimeArr, firstByte);
                event->setEventType(eventType);
                event->setDataSize(variableLengthArr.data(), variableLengthArr.size());
                event->setData(data, dataLength);

                track->data.emplace_back(event);
                
                if (eventType == 0x03) // Track Name
                {
                    track->trackName = std::string(reinterpret_cast<const char*>(data), dataLength);
                }
            }

        }
        
        _tracks.emplace_back(track);
    }

    return false;
}

int arrToInt(uint8_t* arr, size_t size)
{
    int sum = 0;
    for (int i = 0; i < size; ++i)
    {
        sum += arr[size - 1 - i] * pow(256, i);
    }

    return sum;
}

std::vector<uint8_t>& snipVariableLength(BufferReader<uint8_t>& br)
{
    std::vector<uint8_t>* arr = new std::vector<uint8_t>();
    uint8_t readData = 0;
    while ((readData = br.read(1)[0]) & 0b10000000)
    {
        arr->emplace_back(readData);
    }

    arr->emplace_back(readData);

    return *arr;
}

int variableLengthToInt(uint8_t* arr, size_t size)
{
    int sum = 0;
    for (int i = 0; i < size; ++i)
    {
        sum += arr[size - 1 - i] * pow(pow(2, 7), i);
    }

    return sum;
}

int readVariableLength(BufferReader<uint8_t>& br)
{
    std::vector<uint8_t> arr;
    uint8_t readData = 0;
    while ((readData = br.read(1)[0]) & 0b10000000)
    {
        arr.emplace_back(readData & 0b01111111);
    }
    arr.emplace_back(readData);

    int sum = 0;
    for (int i = 0; i < arr.size(); ++i)
    {
        sum += arr[arr.size() - 1 - i] * pow(pow(2, 7), i);
    }

    return sum;
}
