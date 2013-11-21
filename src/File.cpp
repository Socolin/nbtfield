#include "File.h"

#include <cassert>
#include <cstring>
#include <iostream>

#include "Tag.h"

namespace NBT
{

File::File(const std::string& filename)
    : mode(MODE_NONE)
    , filename(filename)
    , file(nullptr)
    , bufferSize(0)
    , bufferPosition(0)
{
}

File::File(const std::string& filename, Tag* root)
    : SaveLoadSystem(root)
    , mode(MODE_NONE)
    , filename(filename)
    , file(nullptr)
    , bufferSize(0)
    , bufferPosition(0)
{

}

File::~File()
{
    if (file)
    {
        gzclose(file);
        file = nullptr;
    }
}

bool File::Load()
{
    assert(file == nullptr);
    file = gzopen(filename.c_str(), "r");
    mode = MODE_READING;
    if (file == nullptr)
    {
        errorMessage = "Can't open file for reading: ";
        errorMessage += filename;
        return false;
    }
    try
    {
        readNBTData();
    }
    catch (NBTException &e)
    {
        close();
        errorMessage = e.what();
        return false;
    }
    close();
    return true;
}

bool File::Save()
{
    assert(file == nullptr);
    assert(GetRoot() != nullptr);

    mode = MODE_WRITING;
    if (file != nullptr)
    {
        close();
    }
    file = gzopen(filename.c_str(), "w");
    if (file == nullptr)
    {
        errorMessage = "Can't open file for writing: ";
        errorMessage += filename;
        return false;
    }

    gzsetparams(file, Z_DEFAULT_COMPRESSION ,Z_DEFAULT_STRATEGY);

    bufferPosition = 0;
    bufferSize = FILE_BUFFER_SIZE;

    try
    {
        writeNBTData();
        writeFlush();
    }
    catch (NBTException &e)
    {
        errorMessage = e.what();
        close();
        return false;
    }

    close();
    return true;
}

const std::string& File::GetFilename()
{
    return filename;
}

void File::close()
{
    assert(file != nullptr);
    if (mode == MODE_WRITING)
        gzflush(file, Z_FINISH);
    gzclose(file);
    file = nullptr;
    mode = MODE_NONE;
}

void File::readDataToBuffer(char* data, int size) throw (NBTException)
{
    // Read data from buffer
    int avaible = (bufferSize - bufferPosition);
    int toRead = std::min(avaible, size);
    memmove(data, buffer + bufferPosition, toRead);
    bufferPosition += toRead;

    // If there is not enough data in buffer, read from SaveLoadSystem missing data
    if (toRead < size)
    {
        gzread(file, data + toRead, size - toRead);
    }
}


void File::readBuffer() throw (NBTException)
{
    if (bufferPosition)
    {
        memmove(buffer, buffer + bufferPosition, bufferSize - bufferPosition);
        bufferSize = bufferSize - bufferPosition;
        if (bufferSize == FILE_BUFFER_SIZE)
        {
            throw NBTException("Buffer to small");
        }
        bufferPosition = 0;
    }
    int readed = gzread(file, buffer + bufferSize, FILE_BUFFER_SIZE - bufferSize);
    bufferSize += readed;

    if (readed == Z_OK)
    {
        throw NBTException("End of file reached");
    }
    else if (readed < 0)
    {
        int errnum;
        errorMessage = gzerror(file, &errnum);
        throw NBTException("Error while reading gzread: " + errorMessage);
    }
}

char File::readByte() throw (NBTException)
{
    if (1 + bufferPosition > bufferSize)
    {
        readBuffer();
        if (1 + bufferPosition > bufferSize)
            throw NBTException("1 + bufferPosition > bufferSize");
    }

    return buffer[bufferPosition++];
}
short File::readShort() throw (NBTException)
{
    if (2 + bufferPosition > bufferSize)
    {
        readBuffer();
        if (2 + bufferPosition > bufferSize)
            throw NBTException("2 + bufferPosition > bufferSize");
    }

    short* resultPos = (short*)(buffer + bufferPosition);
    bufferPosition += 2;

    return be16toh(*resultPos);
}

int File::readInt() throw (NBTException)
{
    if (4 + bufferPosition > bufferSize)
    {
        readBuffer();
        if (4 + bufferPosition > bufferSize)
            throw NBTException("4 + bufferPosition > bufferSize");
    }

    int* resultPos = (int*)(buffer + bufferPosition);
    bufferPosition += 4;

    return be32toh(*resultPos);
}

long long File::readLong() throw (NBTException)
{
    if (8 + bufferPosition > bufferSize)
    {
        readBuffer();
        if (8 + bufferPosition > bufferSize)
            throw NBTException("8 + bufferPosition > bufferSize");
    }

    long long* resultPos = (long long*)(buffer + bufferPosition);
    bufferPosition += 8;

    return be64toh(*resultPos);
}


double File::readDouble() throw (NBTException)
{
    LongToDouble dbl;
    dbl.i = readLong();
    return dbl.f;
}

float File::readFloat() throw (NBTException)
{
    IntToFloat dbl;
    dbl.i = readInt();
    return dbl.f;
}

void File::readString(std::string& string) throw (NBTException)
{
    int size = readShort();
    if (size < 0)
    {
        throw NBTException("string size < 0");
    }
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
        toRead = std::min(avaible, size - readed);
        string.append(buffer + bufferPosition, toRead);
        bufferPosition += toRead;
        readed += toRead;
    }
}

void File::writeByte(char value) throw (NBTException)
{
    if (bufferPosition + 1 >= bufferSize)
    {
        writeFlush();
    }
    buffer[bufferPosition++] = value;
}

void File::writeShort(short value) throw (NBTException)
{
    if (bufferPosition + 2 >= bufferSize)
    {
        writeFlush();
    }

    short* writePos = (short*)(buffer + bufferPosition);
    *writePos = htobe16(value);
    bufferPosition += 2;
}

void File::writeInt(int value) throw (NBTException)
{
    if (bufferPosition + 4 >= bufferSize)
    {
        writeFlush();
    }

    int* writePos = (int*)(buffer + bufferPosition);
    *writePos = htobe32(value);
    bufferPosition += 4;
}

void File::writeLong(long long value) throw (NBTException)
{
    if (bufferPosition + 8 >= bufferSize)
    {
        writeFlush();
    }

    long long * writePos = (long long *)(buffer + bufferPosition);
    *writePos = htobe64(value);
    bufferPosition += 8;
}

void File::writeFloat(float value) throw (NBTException)
{
    IntToFloat itf;
    itf.f = value;
    writeInt(itf.i);
}

void File::writeDouble(double value) throw (NBTException)
{
    LongToDouble dbl;
    dbl.f = value;
    writeLong(dbl.i);
}

void File::writeString(const std::string& string) throw (NBTException)
{
    writeShort(string.size());
    int stringSize =  string.size();
    if (bufferPosition + stringSize >= bufferSize)
    {
        writeFlush();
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

void File::writeBuffer(const char* data, size_t size) throw (NBTException)
{
    if (size > 0)
    {
        writeFlush();
        size_t written = gzwrite(file, data, size);
        if (written != size)
        {
            throw NBTException("writeBuffer: written != size");
        }
    }
}

void File::writeFlush() throw (NBTException)
{
    if (bufferPosition > 0)
    {
        int written = gzwrite(file, buffer, bufferPosition);

        if (written != bufferPosition)
        {
            throw NBTException("writeFlush: written != bufferPosition");
        }
        bufferPosition = 0;
    }
}

} /* namespace NBT */
