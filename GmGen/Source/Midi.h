#pragma once

#include <vector>
#include <string>
#include <cstdint>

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
	std::vector<Track*>& getTracks() { return _tracks; }
private:
	Header* _header;
	std::vector<Track*> _tracks;
};

template<typename T>
class BufferReader
{
public:
	BufferReader(T* data, size_t size)
		:_data(data)
		,_size(size)
	{

	}

	T* read(size_t numByte)
	{
		T* dst = new T[numByte];
		memcpy(dst, _data + _pos, numByte);
		_pos += numByte;

		return dst;
	}

	void read(T* dst, size_t numByte)
	{
		memcpy(dst, _data + _pos, numByte);
		_pos += numByte;
	}

private:
	size_t _pos = 0;
	T* _data;
	size_t _size;
};


class TrackData
{
public:
	TrackData(std::vector<uint8_t>& deltaTimeArr, uint8_t firstByte) : _deltaTimeArr(deltaTimeArr), _firstByte(firstByte) {};

	virtual std::vector<uint8_t>& exportDataToWriteFile() = 0;

	uint8_t getFirstByte() const { return _firstByte; }
	void setData(uint8_t* arr, size_t size)
	{
		_data.resize(size);
		memcpy(_data.data(), arr, size);
	}
	std::vector<uint8_t>& getData() { return _data; }

protected:
	std::vector<uint8_t>& _deltaTimeArr;
	uint8_t _firstByte = 0;
	std::vector<uint8_t> _data;
};

class MidiEvent : public TrackData
{
public:
	MidiEvent(std::vector<uint8_t>& deltaTimeArr, uint8_t firstByte) : TrackData(deltaTimeArr, firstByte) {};

	std::vector<uint8_t>& exportDataToWriteFile()
	{
		size_t size = _deltaTimeArr.size() + sizeof(_firstByte) + _data.size();
		std::vector<uint8_t>* res = new std::vector<uint8_t>();
		res->reserve(size);
		res->insert(res->end(), _deltaTimeArr.begin(), _deltaTimeArr.end());
		res->emplace_back(_firstByte);
		res->insert(res->end(), _data.begin(), _data.end());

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
		size_t size = _deltaTimeArr.size() + sizeof(_firstByte) + sizeof(_eventType) + _dataSize.size() + _data.size();
		std::vector<uint8_t>* res = new std::vector<uint8_t>();
		res->reserve(size);
		res->insert(res->end(), _deltaTimeArr.begin(), _deltaTimeArr.end());
		res->emplace_back(_firstByte);
		res->emplace_back(_eventType);
		res->insert(res->end(), _dataSize.begin(), _dataSize.end());
		res->insert(res->end(), _data.begin(), _data.end());

		return *res;
	};
	void setEventType(uint8_t eventType) { this->_eventType = eventType; }
	void setDataSize(uint8_t* variableLengthArr, size_t size)
	{
		_dataSize.resize(size);
		memcpy(_dataSize.data(), variableLengthArr, size);
	}

private:
    uint8_t _eventType = 0;
	std::vector<uint8_t> _dataSize;
};

class SysExMessage : public TrackData
{
public:
	SysExMessage(std::vector<uint8_t>& deltaTimeArr, uint8_t firstByte) : TrackData(deltaTimeArr, firstByte) {};
	std::vector<uint8_t>& exportDataToWriteFile()
	{
		size_t size = _deltaTimeArr.size() + sizeof(_firstByte) + _dataSize.size() + _data.size();
		std::vector<uint8_t>* res = new std::vector<uint8_t>();
		res->reserve(size);
		res->insert(res->end(), _deltaTimeArr.begin(), _deltaTimeArr.end());
		res->emplace_back(_firstByte);
		res->insert(res->end(), _dataSize.begin(), _dataSize.end());
		res->insert(res->end(), _data.begin(), _data.end());

		return *res;
	};

	void setDataSize(uint8_t* variableLengthArr, size_t size)
	{
		_dataSize.resize(size);
		memcpy(_dataSize.data(), variableLengthArr, size);
	}
private:
	std::vector<uint8_t> _dataSize;
};