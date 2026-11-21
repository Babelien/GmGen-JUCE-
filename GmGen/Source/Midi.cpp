#include "Midi.h"

int charArrToInt(char* arr, size_t size);
int readVarNum(BufferReader& br);

Midi::Midi()
{}

bool Midi::load(std::vector<char>& data)
{
    if (data.size() <= 0) return false;

    BufferReader br(data.data(), data.size());

    br.read(header.MThd, sizeof(header.MThd));
    br.read(header.dataSize, sizeof(header.dataSize));
    br.read(header.format, sizeof(header.format));
    br.read(header.numTrack, sizeof(header.numTrack));
    br.read(header.timeUnit, sizeof(header.timeUnit));

    for (int trackNumber = 0; trackNumber < charArrToInt(header.numTrack, sizeof(header.numTrack)); ++trackNumber)
    {
        Track* track = new Track();
        br.read(track->MTrk, sizeof(track->MTrk));
        br.read(track->dataSize, sizeof(track->dataSize));

        while (true)
        {
            int deltaTime = readVarNum(br);
        }
        

    }

    return false;
}

int charArrToInt(char* arr, size_t size)
{
    int sum = 0;
    for (int i = 0; i < size; ++i)
    {
        sum += static_cast<int>(arr[size - 1 - i]) * pow(256, i);
    }

    return sum;
}

int readVarNum(BufferReader& br)
{
    std::vector<uint8_t> arr;
    uint8_t readData = 0;
    while ((readData = static_cast<uint8_t>(br.read(1)[0])) & 0b10000000)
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
