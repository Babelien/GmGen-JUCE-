#pragma once

#include <vector>
#include <string>

struct Header
{
	char MThd[4];       // 4 Byte
	char dataSize[4];   // 4 Byte
	char format[2];     // 2 Byte
	char numTrack[2];   // 2 Byte
	char timeUnit[2];   // 2 Byte
};

struct Track
{
	char MTrk[4];       // 4 Byte
	char dataSize[4];   // 4 Byte
	char instrumentNumber;
	std::string trackName;
	std::vector<char> data;
};

class Midi
{
public:
	Midi();
    ~Midi() {}

    bool load(std::vector<char>& data);
private:
	Header header{};
	std::vector<Track*> tracks;
};

class BufferReader
{
public:
	BufferReader(char* data, size_t size)
		:data(data)
		,size(size)
	{

	}

	char* read(size_t numByte)
	{
		char* dst = new char[numByte];
		memcpy(dst, data + pos, numByte);
		pos += numByte;

		return dst;
	}

	void read(char* dst, size_t numByte)
	{
		memcpy(dst, data + pos, numByte);
		pos += numByte;
	}

private:
	size_t pos = 0;
	char* data;
	size_t size;
};