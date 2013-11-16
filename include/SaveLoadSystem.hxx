#include "SaveLoadSystem.h"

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
inline Tag* SaveLoadSystem::readTagByte() throw (NbtException)
{
    char value = readByte();
    return new TagByte(value);
}
inline Tag* SaveLoadSystem::readTagShort() throw (NbtException)
{
    short value = readShort();
    return new TagShort(value);
}
inline Tag* SaveLoadSystem::readTagInt() throw (NbtException)
{
    int value = readInt();
    return new TagInt(value);
}
inline Tag* SaveLoadSystem::readTagLong() throw (NbtException)
{
    long long value = readLong();
    return new TagLong(value);
}
inline Tag* SaveLoadSystem::readTagFloat() throw (NbtException)
{
    float value = readFloat();
    return new TagFloat(value);
}
inline Tag* SaveLoadSystem::readTagDouble() throw (NbtException)
{
    double value = readDouble();
    return new TagDouble(value);
}
inline Tag* SaveLoadSystem::readTagByteArray() throw (NbtException)
{
    int size = readInt();

    TagByteArray *tagByteArray = new TagByteArray(size);
    char *data = tagByteArray->GetData();

    readDataToBuffer(data, size);

    return tagByteArray;
}

inline Tag* SaveLoadSystem::readTagString() throw (NbtException)
{
    std::string value;
    readString(value);
    return new TagString(value);
}
inline Tag* SaveLoadSystem::readTagList() throw (NbtException)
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
inline Tag* SaveLoadSystem::readTagCompound() throw (NbtException)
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

Tag* SaveLoadSystem::TakeRoot()
{
    Tag* root_tag = root;
    root = nullptr;
    return root_tag;
}

inline Tag* SaveLoadSystem::readTagIntArray() throw (NbtException)
{
    int size = readInt();

    TagIntArray *tagIntArray = new TagIntArray(size);
    int *data = tagIntArray->GetData();

    for (int i = 0; i < size; i++)
        data[i] = readInt();

    return tagIntArray;
}

}
