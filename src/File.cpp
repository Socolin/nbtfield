#include "File.h"

#include <cassert>
#include <cstring>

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
        readNbtData();
    }
    catch (NbtException &e)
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
    bufferSize = BUFFER_SIZE;

    try
    {
        writeNbtData();
        writeFlush();
    }
    catch (NbtException &e)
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

void File::readDataToBuffer(char* data, int size) throw (NbtException)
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


void File::readBuffer() throw (NbtException)
{
    memmove(buffer, buffer + bufferPosition, bufferSize - bufferPosition);
    bufferPosition = bufferSize - bufferPosition;
    bufferSize = gzread(file, buffer, BUFFER_SIZE - bufferPosition);

    if (bufferSize == Z_OK)
    {
        throw NbtException("End of file reached");
    }
    else if (bufferSize < 0)
    {
        int errnum;
        errorMessage = gzerror(file, &errnum);

        throw NbtException("Error while reading gzread: " + errorMessage);
    }
}

char File::readByte() throw (NbtException)
{
    if (1 + bufferPosition > bufferSize)
    {
        readBuffer();
        if (1 + bufferPosition > bufferSize)
            throw NbtException("1 + bufferPosition > bufferSize");
    }

    return buffer[bufferPosition++];
}
short File::readShort() throw (NbtException)
{
    if (2 + bufferPosition > bufferSize)
    {
        readBuffer();
        if (2 + bufferPosition > bufferSize)
            throw NbtException("2 + bufferPosition > bufferSize");
    }

    short result;
    result = *((short*) (&buffer[bufferPosition]));
    result = be16toh(result);
    bufferPosition += 2;

    return result;
}

int File::readInt() throw (NbtException)
{
    if (4 + bufferPosition > bufferSize)
    {
        readBuffer();
        if (4 + bufferPosition > bufferSize)
            throw NbtException("4 + bufferPosition > bufferSize");
    }

    int result;
    result = *((int*) (&buffer[bufferPosition]));
    result = be32toh(result);
    bufferPosition += 4;

    return result;
}

long long File::readLong() throw (NbtException)
{
    if (8 + bufferPosition > bufferSize)
    {
        readBuffer();
        if (8 + bufferPosition > bufferSize)
            throw NbtException("8 + bufferPosition > bufferSize");
    }

    long long result;
    result = *((long long*) (&buffer[bufferPosition]));
    result = be64toh(result);
    bufferPosition += 8;

    return result;
}


double File::readDouble() throw (NbtException)
{
    LongToDouble dbl;
    dbl.i = readLong();
    return dbl.f;
}

float File::readFloat() throw (NbtException)
{
    IntToFloat dbl;
    dbl.i = readInt();
    return dbl.f;
}

void File::readString(std::string& string) throw (NbtException)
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

void File::writeByte(char value) throw (NbtException)
{
    if (bufferPosition + 1 >= bufferSize)
    {
        writeFlush();
    }
    buffer[bufferPosition++] = value;
}

void File::writeShort(short value) throw (NbtException)
{
    if (bufferPosition + 2 >= bufferSize)
    {
        writeFlush();
    }

    short writeValue = htobe16(value);
    *((short*) (&buffer[bufferPosition])) = writeValue;
    bufferPosition += 2;
}

void File::writeInt(int value) throw (NbtException)
{
    if (bufferPosition + 4 >= bufferSize)
    {
        writeFlush();
    }

    int writeValue = htobe32(value);
    *((int*) (&buffer[bufferPosition])) = writeValue;
    bufferPosition += 4;
}

void File::writeLong(long long value) throw (NbtException)
{
    if (bufferPosition + 8 >= bufferSize)
    {
        writeFlush();
    }

    long long writeValue = htobe64(value);
    *((long long*) (&buffer[bufferPosition])) = writeValue;
    bufferPosition += 8;
}

void File::writeFloat(float value) throw (NbtException)
{
    IntToFloat itf;
    itf.f = value;
    writeInt(itf.i);
}

void File::writeDouble(double value) throw (NbtException)
{
    LongToDouble dbl;
    dbl.f = value;
    writeLong(dbl.i);
}

void File::writeString(const std::string& string) throw (NbtException)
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

void File::writeBuffer(const char* data, size_t size) throw (NbtException)
{
    if (size > 0)
    {
        writeFlush();
        size_t written = gzwrite(file, data, size);
        if (written != size)
        {
            throw NbtException("writeBuffer: written != size");
        }
    }
}

void File::writeFlush() throw (NbtException)
{
    if (bufferPosition > 0)
    {
        int written = gzwrite(file, buffer, bufferPosition);

        if (written != bufferPosition)
        {
            throw NbtException("writeFlush: written != bufferPosition");
        }
        bufferPosition = 0;
    }
}

} /* namespace NBT */
