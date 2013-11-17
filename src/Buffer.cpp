#include "Buffer.h"

#include <cassert>
#include <zlib.h>

namespace NBT
{

__thread u_int8_t* Buffer::preallocatedBuffer = nullptr;

Buffer::Buffer(uint8_t* compressedBuffer, unsigned int compressedLength)
    : mode(MODE_NONE)
    , compressedBuffer(compressedBuffer)
    , compressedLength(compressedLength)
    , buffer(nullptr)
    , bufferSize(0)
    , bufferPosition(0)
{
}

Buffer::~Buffer()
{
}

void Buffer::FreeMemory()
{
    delete preallocatedBuffer;
    preallocatedBuffer = nullptr;
    preallocatedBufferSize = 0;
}

void Buffer::allocateMoreMemory()
{
    preallocatedBufferSize *= 2;
    preallocatedBuffer = static_cast<uint8_t*>(realloc(preallocatedBuffer, preallocatedBufferSize));
}

bool Buffer::Load()
{
    assert(mode == MODE_NONE);
    mode = MODE_READING;

    if (preallocatedBuffer == nullptr)
    {
        preallocatedBuffer = static_cast<uint8_t*>(malloc(PREALLOC_BUFFER_BASE_SIZE));
        preallocatedBufferSize = PREALLOC_BUFFER_BASE_SIZE;
    }
    size_t deflatedSize = preallocatedBufferSize;

    int result = uncompress(preallocatedBuffer, &deflatedSize, compressedBuffer, compressedLength);
    while (result == Z_BUF_ERROR)
    {
        allocateMoreMemory();
        deflatedSize = preallocatedBufferSize;
        result = uncompress(preallocatedBuffer, &deflatedSize, compressedBuffer, compressedLength);
    }

    if (result != Z_STREAM_END && result!= Z_OK)
    {
        mode = MODE_NONE;
        return false;
    }

    buffer = reinterpret_cast<char*>(preallocatedBufferSize);
    bufferSize = deflatedSize;

    try
    {
        readNbtData();
    }
    catch (NbtException &e)
    {
        mode = MODE_NONE;
        return false;
    }

    mode = MODE_NONE;
    return true;
}

bool Buffer::Save()
{
    assert(mode == MODE_NONE);
    mode = MODE_WRITING;

    if (preallocatedBuffer == nullptr)
    {
        preallocatedBuffer = static_cast<uint8_t*>(malloc(PREALLOC_BUFFER_BASE_SIZE));
        preallocatedBufferSize = PREALLOC_BUFFER_BASE_SIZE;
    }

    buffer = reinterpret_cast<char*>(preallocatedBufferSize);
    bufferSize = preallocatedBufferSize;

    writeNbtData();

    mode = MODE_NONE;
    return false;
}


char* Buffer::GetCompressedBuffer(uLongf& len)
{
    len = bufferPosition + 64;
    char* buffer = new char[len];
    compress(reinterpret_cast<uint8_t*>(buffer), &len, reinterpret_cast<uint8_t*>(buffer), bufferPosition);
    return buffer;

}

char* Buffer::GetCompressedBufferAsGzip(uLongf& len)
{
    len = bufferPosition + 64;
    uint8_t* buffer = new uint8_t[len];

    z_stream stream;
    int err;

    stream.next_in = reinterpret_cast<uint8_t*>(buffer);
    stream.avail_in = bufferPosition;
    stream.next_out = buffer;
    stream.avail_out = (uInt)len;
    stream.zalloc = (alloc_func)0;
    stream.zfree = (free_func)0;
    stream.opaque = (voidpf)0;

    err = deflateInit2(&stream, Z_DEFAULT_COMPRESSION, Z_DEFLATED, MAX_WBITS + 16, 8, Z_DEFAULT_STRATEGY);
    if (err != Z_OK)
    {
        delete[] buffer;
        return nullptr;
    }

    err = deflate(&stream, Z_FINISH);
    if (err != Z_STREAM_END)
    {
        deflateEnd(&stream);
        delete[] buffer;
        return nullptr;
    }
    len = stream.total_out;

    err = deflateEnd(&stream);

    return (char*)buffer;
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
    if (bufferPosition + 1 >= bufferSize)
    {
        writeNoEnoughSpace();
    }
    buffer[bufferPosition++] = value;
}

void Buffer::writeShort(short value) throw (NbtException)
{
    if (bufferPosition + 2 >= bufferSize)
    {
        writeNoEnoughSpace();
    }

    short writeValue = htobe16(value);
    *((short*) (&buffer[bufferPosition])) = writeValue;
    bufferPosition += 2;
}

void Buffer::writeInt(int value) throw (NbtException)
{
    if (bufferPosition + 4 >= bufferSize)
    {
        writeNoEnoughSpace();
    }

    int writeValue = htobe32(value);
    *((int*) (&buffer[bufferPosition])) = writeValue;
    bufferPosition += 4;
}

void Buffer::writeLong(long long value) throw (NbtException)
{
    if (bufferPosition + 8 >= bufferSize)
    {
        writeNoEnoughSpace();
    }

    long long writeValue = htobe64(value);
    *((long long*) (&buffer[bufferPosition])) = writeValue;
    bufferPosition += 8;
}

void Buffer::writeFloat(float value) throw (NbtException)
{
    IntToFloat itf;
    itf.f = value;
    writeInt(itf.i);
}

void Buffer::writeDouble(double value) throw (NbtException)
{
    LongToDouble dbl;
    dbl.f = value;
    writeLong(dbl.i);
}

void Buffer::writeString(const std::string& string) throw (NbtException)
{
    writeShort(string.size());
    int stringSize =  string.size();
    if (bufferPosition + stringSize >= bufferSize)
    {
        writeNoEnoughSpace();
    }
    if (bufferPosition + stringSize >= bufferSize)
    {
        writeBuffer(string.data(), stringSize);
    }
    else
    {
        memcpy(&buffer[bufferPosition], string.data(), stringSize);
        bufferPosition += stringSize;
    }
}

void Buffer::writeBuffer(const char* data, size_t size) throw (NbtException)
{
    if (size > 0)
    {
        while (bufferSize - bufferPosition < long(size))
        {
            writeNoEnoughSpace();
        }
        memcpy(buffer + bufferPosition, data, size);
        bufferPosition += size;
    }
}


void Buffer::writeNoEnoughSpace()
{
    allocateMoreMemory();
    buffer = reinterpret_cast<char*>(preallocatedBufferSize);
    bufferSize = preallocatedBufferSize;
}

} /* namespace NBT */
