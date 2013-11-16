#include "SaveLoadSystem.h"

#include <cstring>

#include "TagEnd.h"

namespace NBT
{

inline Tag* SaveLoadSystem::readTagData(char type) throw (NbtException)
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
}
