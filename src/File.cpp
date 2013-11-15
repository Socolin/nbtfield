#include "File.h"

#include <cassert>
#include <cstring>

#include "Tag.h"
#include "TagEnd.h"
#include "TagByte.h"

namespace NBT
{

File::File(const std::string& filename)
    : filename(filename)
    , file(nullptr)
    , bufferSize(0)
    , bufferPosition(0)
    , root(nullptr)
{
}

File::~File()
{
    delete root;
}

bool File::Load()
{
    assert(file == nullptr);
    file = gzopen(filename.c_str(), "r");
    if (file == nullptr)
    {
        return false;
    }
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

void File::Save()
{
    assert(file == nullptr);
    gzopen(filename.c_str(), "w");
}

void File::Close()
{
    assert(file != nullptr);
    gzclose(file);
    file = nullptr;
}

Tag* File::GetRoot() const
{
    return root;
}

void File::SetRoot(Tag* tag)
{
    if (root)
        delete root;
    root = tag;
}

Tag* File::readTag() throw (NbtException)
{
    char type = readByte();
    Tag* currentTag = nullptr;
    std::string name;
    if (type != TagType::TAG_END)
    {
        readString(name);
    }
    currentTag = readTagData(type);
    currentTag->SetName(name);
    return currentTag;
}

Tag* File::readTagData(char type) throw (NbtException)
{
    Tag* currentTag = nullptr;
    switch (type)
    {
    case TagType::TAG_END:
        currentTag = new TagEnd();
        break;
    case TagType::TAG_BYTE:
        currentTag = readTagByte();
        break;
    case TagType::TAG_SHORT:
        currentTag = readTagShort();
        break;
    case TagType::TAG_INT:
        currentTag = readTagInt();
        break;
    case TagType::TAG_LONG:
        currentTag = readTagLong();
        break;
    case TagType::TAG_FLOAT:
        currentTag = readTagFloat();
        break;
    case TagType::TAG_DOUBLE:
        currentTag = readTagDouble();
        break;
    case TagType::TAG_BYTE_ARRAY:
        currentTag = readTagByteArray();
        break;
    case TagType::TAG_STRING:
        currentTag = readTagString();
        break;
    case TagType::TAG_LIST:
        currentTag = readTagList();
        break;
    case TagType::TAG_COMPOUND:
        currentTag = readTagCompound();
        break;
    case TagType::TAG_INT_ARRAY:
        currentTag = readTagIntArray();
        break;
    default:
        throw NbtException("unknow tag");
    }
    return currentTag;

}
void File::readNbtData() throw (NbtException)
{
    assert(root == nullptr);
    root = readTag();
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
        //TODO special exception for i/o using errno
        throw NbtException("Error while reading gzread");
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

} /* namespace NBT */
