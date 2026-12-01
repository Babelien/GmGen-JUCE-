#pragma once

#include <vector>
#include <string>
#include <cstdint>
#include <typeinfo>

class TrackData;
class MidiEvent;
class MetaEvent;
class SysExMessage;
struct Header;
struct Track;

class Midi
{
public:
	Midi();
	~Midi();

    bool loadFromBuffer(std::vector<uint8_t>& data);
	std::vector<Track*>& getTracks() { return _tracks; }
	std::vector<uint8_t>& exportDataToWriteFile();
	void rebuildHeaderInfo();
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
		read(dst, numByte);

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

template<typename T>
class BufferCreater
{
public:
	BufferCreater()
	{
		_buffer = new std::vector<T>();
	}

	~BufferCreater()
	{

	}

	void addToBuffer(T* src, size_t size)
	{
		_buffer->resize(_buffer->size() + size);

		memcpy(_buffer->data() + _pos, src, size);

		_pos += size;
	}

	std::vector<T>& getBuffer() { return *_buffer; }
private:
	std::vector<T>* _buffer;
	size_t _pos = 0;
};

struct Header
{
	uint8_t MThd[4];       // 4 Byte
	uint8_t dataSize[4];   // 4 Byte
	uint8_t format[2];     // 2 Byte
	uint8_t numTrack[2];   // 2 Byte
	uint8_t timeUnit[2];   // 2 Byte

	std::vector<uint8_t>& exportDataToWriteFile();
};

struct Track
{
	uint8_t MTrk[4];       // 4 Byte
	uint8_t dataSize[4];   // 4 Byte
	std::vector<TrackData*> data;
	uint8_t instrumentNumber;
	std::string trackName;
	bool isInstrumentTrack = true;

	void embedNewInstrumentToData();
	void embedNewTrackNameToData();
	uint8_t getChannel();
	void setChannel(uint8_t newCh);
	void updateDataSize();
	std::vector<uint8_t>& exportDataToWriteFile();
};

class TrackData
{
public:
	TrackData(std::vector<uint8_t>& deltaTimeArr, uint8_t firstByte) : _deltaTimeArr(deltaTimeArr), _firstByte(firstByte) {};

	virtual std::vector<uint8_t>& exportDataToWriteFile() = 0;

	virtual size_t getTotalSize()
	{
		return getDeltaTimeArr().size() + sizeof(_firstByte) + getData().size();
	}

	uint8_t getFirstByte() const { return _firstByte; }
	void setFirstByte(uint8_t newFirstByte) { _firstByte = newFirstByte; };
	void setData(uint8_t* arr, size_t size)
	{
		_data.resize(size);
		memcpy(_data.data(), arr, size);
	}
	std::vector<uint8_t>& getData() { return _data; }

	std::vector<uint8_t>& getDeltaTimeArr() { return _deltaTimeArr; }

protected:
	std::vector<uint8_t>& _deltaTimeArr;
	uint8_t _firstByte = 0;
	std::vector<uint8_t> _data;
};

class MidiEvent : public TrackData
{
public:
	MidiEvent(std::vector<uint8_t>& deltaTimeArr, uint8_t firstByte) : TrackData(deltaTimeArr, firstByte) {};

	size_t getTotalSize() override
	{
		return TrackData::getTotalSize();
	}

	std::vector<uint8_t>& exportDataToWriteFile()
	{
		BufferCreater<uint8_t>bc;
		bc.addToBuffer(_deltaTimeArr.data(), _deltaTimeArr.size());
		bc.addToBuffer(&_firstByte, 1);
		bc.addToBuffer(_data.data(), _data.size());

		return bc.getBuffer();
	};
	
private:
};

class MetaEvent : public TrackData
{
public:
	MetaEvent(std::vector<uint8_t>& deltaTimeArr, uint8_t firstByte) : TrackData(deltaTimeArr, firstByte) {};

	size_t getTotalSize() override
	{
		return TrackData::getTotalSize() + sizeof(_eventType) + _dataSize.size();
	}

	std::vector<uint8_t>& exportDataToWriteFile() 
	{
		BufferCreater<uint8_t>bc;
		bc.addToBuffer(_deltaTimeArr.data(), _deltaTimeArr.size());
		bc.addToBuffer(&_firstByte, 1);
		bc.addToBuffer(&_eventType, 1);
		bc.addToBuffer(_dataSize.data(), _dataSize.size());
		bc.addToBuffer(_data.data(), _data.size());

		return bc.getBuffer();
	};
	void setEventType(uint8_t eventType) { this->_eventType = eventType; }
	uint8_t getEventType() { return _eventType; }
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

	size_t getTotalSize() override
	{
		return TrackData::getTotalSize() + _dataSize.size();
	}

	std::vector<uint8_t>& exportDataToWriteFile()
	{
		BufferCreater<uint8_t>bc;
		bc.addToBuffer(_deltaTimeArr.data(), _deltaTimeArr.size());
		bc.addToBuffer(&_firstByte, 1);
		bc.addToBuffer(_dataSize.data(), _dataSize.size());
		bc.addToBuffer(_data.data(), _data.size());

		return bc.getBuffer();
	};

	void setDataSize(uint8_t* variableLengthArr, size_t size)
	{
		_dataSize.resize(size);
		memcpy(_dataSize.data(), variableLengthArr, size);
	}
private:
	std::vector<uint8_t> _dataSize;
};