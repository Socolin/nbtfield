#include "Buffer.h"

namespace NBT
{

Buffer::Buffer(uint8_t* compressedBuffer, unsigned int compressedLength)
    : compressedBuffer(compressedBuffer)
    , compressedLength(compressedLength)
    , buffer(nullptr)
    , bufferSize(0)
    , bufferPosition(0)
{
}

Buffer::~Buffer()
{
}

bool Buffer::Load()
{
    // TODO use thread_local
    static __thread uint8_t* inflatedBuffer = new uint8_t[BASE_BUFFER_SIZE];
    static __thread size_t inflatedBufferSize = BASE_BUFFER_SIZE;
    size_t deflatedSize = inflatedBufferSize;

    int result = uncompress(inflatedBuffer, &deflatedSize, compressedBuffer, compressedLength);
    while (result == Z_BUF_ERROR)
    {
        inflatedBufferSize *= 2;
        delete[] inflatedBuffer;
        inflatedBuffer = new uint8_t[inflatedBufferSize];
        deflatedSize = inflatedBufferSize;

        result = uncompress(inflatedBuffer, &deflatedSize, compressedBuffer, compressedLength);
    }
    if (result != Z_STREAM_END && result!= Z_OK)
    {
        return false;
    }

    buffer = reinterpret_cast<char*>(inflatedBuffer);
    bufferSize = deflatedSize;
    try
    {
        readNbtData();
    }
    catch (NbtException &e)
    {
        return false;
    }
    return true;
}

bool Buffer::Save()
{
    // TODO
    return false;
}

void Buffer::readDataToBuffer(char* data, int size) throw (NbtException)
{
    // Read data from buffer
    int avaible = (bufferSize - bufferPosition);
    if (avaible < size)
    {
        throw NbtException("avaible < size, not enough data");
    }

    memmove(data, buffer + bufferPosition, size);
    bufferPosition += size;

}


void Buffer::readBuffer() throw (NbtException)
{
    throw NbtException("readBuffer: Not enough data");
}

char Buffer::readByte() throw (NbtException)
{
    if (1 + bufferPosition > bufferSize)
        throw NbtException("1 + bufferPosition > bufferSize");

    return buffer[bufferPosition++];
}
short Buffer::readShort() throw (NbtException)
{
    if (2 + bufferPosition > bufferSize)
        throw NbtException("2 + bufferPosition > bufferSize");

    short result;
    result = *((short*) (&buffer[bufferPosition]));
    result = be16toh(result);
    bufferPosition += 2;

    return result;
}

int Buffer::readInt() throw (NbtException)
{
    if (4 + bufferPosition > bufferSize)
        throw NbtException("4 + bufferPosition > bufferSize");

    int result;
    result = *((int*) (&buffer[bufferPosition]));
    result = be32toh(result);
    bufferPosition += 4;

    return result;
}

long long Buffer::readLong() throw (NbtException)
{
    if (8 + bufferPosition > bufferSize)
        throw NbtException("8 + bufferPosition > bufferSize");

    long long result;
    result = *((long long*) (&buffer[bufferPosition]));
    result = be64toh(result);
    bufferPosition += 8;

    return result;
}


double Buffer::readDouble() throw (NbtException)
{
    LongToDouble dbl;
    dbl.i = readLong();
    return dbl.f;
}

float Buffer::readFloat() throw (NbtException)
{
    IntToFloat dbl;
    dbl.i = readInt();
    return dbl.f;
}

void Buffer::readString(std::string& string) throw (NbtException)
{
    int size = readShort();

    string.reserve(size);

    int readed = 0;
    // Read data from buffer
    int avaible = (bufferSize - bufferPosition);
    int toRead = std::min(avaible, size);
    string.append(buffer + bufferPosition, toRead);
    bufferPosition += toRead;
    readed += toRead;

    // If there is not enough data in buffer, read from file missing data
    while (readed < size)
    {
        readBuffer();
        avaible = (bufferSize - bufferPosition);
        toRead = std::min(avaible, size);
        string.append(buffer + bufferPosition, toRead);
        bufferPosition += toRead;
        readed += toRead;
    }

}

void Buffer::writeByte(char value) throw (NbtException)
{
}

void Buffer::writeShort(short value) throw (NbtException)
{
}

void Buffer::writeInt(int value) throw (NbtException)
{
}

void Buffer::writeLong(long long value) throw (NbtException)
{
}

void Buffer::writeFloat(float value) throw (NbtException)
{
}

void Buffer::writeDouble(double value) throw (NbtException)
{
}

void Buffer::writeString(const std::string& string) throw (NbtException)
{
}

void Buffer::writeBuffer(const char* data, size_t size) throw (NbtException)
{
}

} /* namespace NBT */
