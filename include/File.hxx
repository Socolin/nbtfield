#include "File.h"

#include <cstring>

#include "TagByte.h"
#include "TagShort.h"
#include "TagInt.h"
#include "TagLong.h"
#include "TagFloat.h"
#include "TagDouble.h"
#include "TagByteArray.h"
#include "TagString.h"
#include "TagList.h"
#include "TagCompound.h"
#include "TagIntArray.h"

namespace NBT
{
inline Tag* File::readTagByte() throw (NbtException)
{
    char value = readByte();
    return new TagByte(value);
}
inline Tag* File::readTagShort() throw (NbtException)
{
    short value = readShort();
    return new TagShort(value);
}
inline Tag* File::readTagInt() throw (NbtException)
{
    int value = readInt();
    return new TagInt(value);
}
inline Tag* File::readTagLong() throw (NbtException)
{
    long long value = readLong();
    return new TagLong(value);
}
inline Tag* File::readTagFloat() throw (NbtException)
{
    float value = readFloat();
    return new TagFloat(value);
}
inline Tag* File::readTagDouble() throw (NbtException)
{
    double value = readDouble();
    return new TagDouble(value);
}
inline Tag* File::readTagByteArray() throw (NbtException)
{
    int size = readInt();

    TagByteArray *tagByteArray = new TagByteArray(size);
    char *data = tagByteArray->GetData();

    // Read data from buffer
    int avaible = (bufferSize - bufferPosition);
    int toRead = std::min(avaible, size);
    memmove(data, buffer, toRead);
    bufferPosition += toRead;

    // If there is not enough data in buffer, read from file missing data
    if (toRead < size)
    {
        gzread(file, data + toRead, size - toRead);
    }

    return tagByteArray;
}

inline Tag* File::readTagString() throw (NbtException)
{
    std::string value;
    readString(value);
    return new TagString(value);
}
inline Tag* File::readTagList() throw (NbtException)
{
    char type = readByte();
    int len = readInt();

    TagList *tag = new TagList(static_cast<TagType::eTagType>(type));

    for (int i = 0; i < len; i++)
    {
        Tag* t = readTagData(type);
        tag->AddTag(t);
    }

    return tag;
}
inline Tag* File::readTagCompound() throw (NbtException)
{
    TagCompound* tag = new TagCompound();
    Tag* t = readTag();

    while (t != nullptr && t->GetType() != TagType::TAG_END)
    {
        tag->AddTag(t);
        t = readTag();
    }
    delete t;

    return tag;
}

inline Tag* File::readTagIntArray() throw (NbtException)
{
    int size = readInt();

    TagIntArray *tagIntArray = new TagIntArray(size);
    int *data = tagIntArray->GetData();

    for (int i = 0; i < size; i++)
        data[i] = readInt();

    return tagIntArray;
}

}
