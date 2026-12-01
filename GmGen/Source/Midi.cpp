#include "Midi.h"

void makeBigEndian(int n, uint8_t* arr, size_t size);
int bigEndianToInt(uint8_t* arr, size_t size);
std::vector<uint8_t>& snipVariableLength(BufferReader<uint8_t>& br);
int variableLengthToInt(uint8_t* arr, size_t size);
int readVariableLength(BufferReader<uint8_t>& br);
std::vector<uint8_t>& makeVariableLength(int n);

Midi::Midi()
    :_header(new Header())
{}

Midi::~Midi()
{
    delete _header;

    for (const auto& track : _tracks)
    {
        delete track;
    }
}

bool Midi::loadFromBuffer(std::vector<uint8_t>& data)
{
    if (data.size() <= 0) return false;

    BufferReader<uint8_t> br(data.data(), data.size());

    br.read(_header->MThd, sizeof(_header->MThd));
    br.read(_header->dataSize, sizeof(_header->dataSize));
    br.read(_header->format, sizeof(_header->format));
    br.read(_header->numTrack, sizeof(_header->numTrack));
    br.read(_header->timeUnit, sizeof(_header->timeUnit));

    for (int trackNumber = 0; trackNumber < bigEndianToInt(_header->numTrack, sizeof(_header->numTrack)); ++trackNumber)
    {
        Track* track = new Track();
        br.read(track->MTrk, sizeof(track->MTrk));
        br.read(track->dataSize, sizeof(track->dataSize));

        // If it is a conductor track, set flag
        if (trackNumber == 0) track->isInstrumentTrack = false;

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
            else if (firstByte == 0xFF) // Meta Data
            {
                uint8_t eventType;
                br.read(&eventType, 1);

                std::vector<uint8_t>& variableLengthArr = snipVariableLength(br);
                int dataLength = variableLengthToInt(variableLengthArr.data(), variableLengthArr.size());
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
                else if (eventType == 0x2F) break; // Track End
            }

        }
        
        _tracks.emplace_back(track);
    }

    return false;
}

std::vector<uint8_t>& Midi::exportDataToWriteFile()
{
    BufferCreater<uint8_t> bc;

    // Create Header Data
    rebuildHeaderInfo();
    auto& headerData = _header->exportDataToWriteFile();
    bc.addToBuffer(headerData.data(), headerData.size());

    // Set Channel for Track
    for (int i = 1, ch = 0; i < _tracks.size(); ++i, ++ch)
    {
        if (_tracks[i]->instrumentNumber == 128)
        {
            _tracks[i]->setChannel(9);
            if (ch != 9) --ch;
        }
        else
        {
            ch == 9 ? _tracks[i]->setChannel(++ch) : _tracks[i]->setChannel(ch);
        }
    }

    // Create Track Data
    for (auto& track : _tracks)
    {
        auto& trackData = track->exportDataToWriteFile();
        bc.addToBuffer(trackData.data(), trackData.size());
    }

    return bc.getBuffer();
}

void Midi::rebuildHeaderInfo()
{
	size_t trackNum = _tracks.size();
    makeBigEndian(trackNum, _header->numTrack, sizeof(_header->numTrack));
}

int bigEndianToInt(uint8_t* arr, size_t size)
{
    int sum = 0;
    for (int i = 0; i < size; ++i)
    {
        sum += arr[size - 1 - i] << (8 * i);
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
        sum += arr[size - 1 - i] << (7 * i);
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

    return variableLengthToInt(arr.data(), arr.size());
}

std::vector<uint8_t>& makeVariableLength(int n)
{
    int size = 1;
    while (0 < n >> (7 * size)) { ++size; }

    std::vector<uint8_t>* var = new std::vector<uint8_t>();
    var->resize(size);

    for (int i = 0; i < size; ++i)
    {
        uint8_t topBit = i == size - 1 ? 0 : 0b10000000;
        (*var)[i] = topBit + static_cast<uint8_t>(n >> (7 * (size - 1 - i)));
    }

    return *var;
}

void makeBigEndian(int n, uint8_t* arr, size_t size)
{
	for (int i = 0; i < size; ++i)
	{
		arr[i] = static_cast<uint8_t>(n >> (8 * (size - 1 - i)));
	}
}

void Track::embedNewInstrumentToData()
{
    // Delete Old Instrument
    for (auto d = data.begin(); d != data.end(); ++d)
    {
        if (((*d)->getFirstByte() & 0b11110000) == 0xC0)
        {
            d = data.erase(d);
        }
    }

    // Add New Instrument At First Of Data
	if (getChannel() == 9 || !isInstrumentTrack) return; // Drum Channel or Conductor Track

    auto* deltaTime = new std::vector<uint8_t>();
    deltaTime->emplace_back(0);

    auto* programChange = new MidiEvent(*deltaTime, 0xC0 + getChannel());
    programChange->setData(&instrumentNumber, 1);

    data.insert(data.begin(), programChange);
}

void Track::embedNewTrackNameToData()
{
    // Delete Old TrackName
    for (auto d = data.begin(); d != data.end(); ++d)
    {
        if ((*d)->getFirstByte() == 0xFF && static_cast<MetaEvent*>(*d)->getEventType() == 0x03)
        {
            d = data.erase(d);
        }
    }

    // Add New TrackName At First Of Data

    auto* deltaTime = new std::vector<uint8_t>();
    deltaTime->emplace_back(0);

    uint8_t* arr = reinterpret_cast<uint8_t*>(trackName.data());
    size_t dataSize = trackName.size();
    auto& variabledDataSize = makeVariableLength(dataSize);

    auto* event = new MetaEvent(*deltaTime, 0xFF);
    event->setEventType(0x03);
    event->setDataSize(variabledDataSize.data(), variabledDataSize.size());
    event->setData(arr, dataSize);

    data.insert(data.begin(), event);
}

uint8_t Track::getChannel()
{
    uint8_t ch = 0;
    for (const auto& trackData : data)
    {
        if (typeid(*trackData).name() == typeid(MidiEvent).name())
        {
            ch = trackData->getFirstByte() & 0b00001111;
            break;
        }
    }

    return ch;
}

void Track::setChannel(uint8_t newCh)
{
    for (auto& trackData : data)
    {
        if (typeid(*trackData).name() == typeid(MidiEvent).name())
        {
            uint8_t newFirstByte = (trackData->getFirstByte() & 0b11110000) + newCh;
            trackData->setFirstByte(newFirstByte);
        }
    }
}

void Track::updateDataSize()
{
    int totalSize = 0;
    for (auto& td : data)
    {
        totalSize += td->getTotalSize();
    }

    makeBigEndian(totalSize, dataSize, sizeof(dataSize));
}

std::vector<uint8_t>& Track::exportDataToWriteFile()
{
    BufferCreater<uint8_t>bc;
    bc.addToBuffer(MTrk, sizeof(MTrk));

    embedNewTrackNameToData();
    embedNewInstrumentToData();
    updateDataSize();
    bc.addToBuffer(dataSize, sizeof(dataSize));

    for (auto& d : data)
    {
        auto& exportedData = d->exportDataToWriteFile();
        bc.addToBuffer(exportedData.data(), exportedData.size());
    }

    return bc.getBuffer();
}

std::vector<uint8_t>& Header::exportDataToWriteFile()
{
    BufferCreater<uint8_t>bc;
    bc.addToBuffer(MThd, sizeof(MThd));
    bc.addToBuffer(dataSize, sizeof(dataSize));
    bc.addToBuffer(format, sizeof(format));
    bc.addToBuffer(numTrack, sizeof(numTrack));
    bc.addToBuffer(timeUnit, sizeof(timeUnit));

    return bc.getBuffer();
}
