#pragma once

#include <vector>
#include <string>

class TrackData;
class MidiEvent;
class MetaEvent;
class SysExMessage;
struct Header;
struct Track;

struct Header
{
	uint8_t MThd[4];       // 4 Byte
	uint8_t dataSize[4];   // 4 Byte
	uint8_t format[2];     // 2 Byte
	uint8_t numTrack[2];   // 2 Byte
	uint8_t timeUnit[2];   // 2 Byte
};

struct Track
{
	uint8_t MTrk[4];       // 4 Byte
	uint8_t dataSize[4];   // 4 Byte
	uint8_t instrumentNumber;
	std::string trackName;
	std::vector<TrackData*> data;
};

class Midi
{
public:
	Midi();
    ~Midi() {}

    bool load(std::vector<uint8_t>& data);
	std::vector<Track*>& getTracks() { return tracks; }
private:
	Header* header;
	std::vector<Track*> tracks;
};

template<typename T>
class BufferReader
{
public:
	BufferReader(T* data, size_t size)
		:data(data)
		,size(size)
	{

	}

	T* read(size_t numByte)
	{
		T* dst = new T[numByte];
		memcpy(dst, data + pos, numByte);
		pos += numByte;

		return dst;
	}

	void read(T* dst, size_t numByte)
	{
		memcpy(dst, data + pos, numByte);
		pos += numByte;
	}

private:
	size_t pos = 0;
	T* data;
	size_t size;
};


class TrackData
{
public:
	TrackData(std::vector<uint8_t>& deltaTimeArr, uint8_t firstByte) : deltaTimeArr(deltaTimeArr), firstByte(firstByte) {};

	virtual std::vector<uint8_t>& exportDataToWriteFile() = 0;

	uint8_t getFirstByte() const { return firstByte; }
	void setData(uint8_t* arr, size_t size)
	{
		data.resize(size);
		memcpy(data.data(), arr, size);
	}
	std::vector<uint8_t>& getData() { return data; }

protected:
	std::vector<uint8_t>& deltaTimeArr;
	uint8_t firstByte = 0;
	std::vector<uint8_t> data;
};

class MidiEvent : public TrackData
{
public:
	MidiEvent(std::vector<uint8_t>& deltaTimeArr, uint8_t firstByte) : TrackData(deltaTimeArr, firstByte) {};

	std::vector<uint8_t>& exportDataToWriteFile()
	{
		size_t size = deltaTimeArr.size() + sizeof(firstByte) + data.size();
		std::vector<uint8_t>* res = new std::vector<uint8_t>();
		res->reserve(size);
		res->insert(res->end(), deltaTimeArr.begin(), deltaTimeArr.end());
		res->emplace_back(firstByte);
		res->insert(res->end(), data.begin(), data.end());

		return *res;
	};
	
private:
};

class MetaEvent : public TrackData
{
public:
	MetaEvent(std::vector<uint8_t>& deltaTimeArr, uint8_t firstByte) : TrackData(deltaTimeArr, firstByte) {};
	std::vector<uint8_t>& exportDataToWriteFile() 
	{
		size_t size = deltaTimeArr.size() + sizeof(firstByte) + sizeof(eventType) + dataSize.size() + data.size();
		std::vector<uint8_t>* res = new std::vector<uint8_t>();
		res->reserve(size);
		res->insert(res->end(), deltaTimeArr.begin(), deltaTimeArr.end());
		res->emplace_back(firstByte);
		res->emplace_back(eventType);
		res->insert(res->end(), dataSize.begin(), dataSize.end());
		res->insert(res->end(), data.begin(), data.end());

		return *res;
	};
	void setEventType(uint8_t eventType) { this->eventType = eventType; }
	void setDataSize(uint8_t* variableLengthArr, size_t size)
	{
		dataSize.resize(size);
		memcpy(dataSize.data(), variableLengthArr, size);
	}

private:
    uint8_t eventType = 0;
	std::vector<uint8_t> dataSize;
};

class SysExMessage : public TrackData
{
public:
	SysExMessage(std::vector<uint8_t>& deltaTimeArr, uint8_t firstByte) : TrackData(deltaTimeArr, firstByte) {};
	std::vector<uint8_t>& exportDataToWriteFile()
	{
		size_t size = deltaTimeArr.size() + sizeof(firstByte) + dataSize.size() + data.size();
		std::vector<uint8_t>* res = new std::vector<uint8_t>();
		res->reserve(size);
		res->insert(res->end(), deltaTimeArr.begin(), deltaTimeArr.end());
		res->emplace_back(firstByte);
		res->insert(res->end(), dataSize.begin(), dataSize.end());
		res->insert(res->end(), data.begin(), data.end());

		return *res;
	};

	void setDataSize(uint8_t* variableLengthArr, size_t size)
	{
		dataSize.resize(size);
		memcpy(dataSize.data(), variableLengthArr, size);
	}
private:
	std::vector<uint8_t> dataSize;
};