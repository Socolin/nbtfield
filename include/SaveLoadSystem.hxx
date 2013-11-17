#include "SaveLoadSystem.h"

#include <cstring>

#include "TagEnd.h"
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

inline void SaveLoadSystem::writeTag(Tag* tag) throw (NbtException)
{
    writeByte(tag->GetType());
    writeString(tag->GetName());
    writeTagData(tag);
}

inline void SaveLoadSystem::writeTagData(Tag* tag) throw (NbtException)
{
    switch (tag->GetType())
    {
    case TagType::TAG_END:
        writeTag(dynamic_cast<TagEnd*>(tag));
        break;
    case TagType::TAG_BYTE:
        writeTag(dynamic_cast<TagByte*>(tag));
        break;
    case TagType::TAG_SHORT:
        writeTag(dynamic_cast<TagShort*>(tag));
        break;
    case TagType::TAG_INT:
        writeTag(dynamic_cast<TagInt*>(tag));
        break;
    case TagType::TAG_LONG:
        writeTag(dynamic_cast<TagLong*>(tag));
        break;
    case TagType::TAG_FLOAT:
        writeTag(dynamic_cast<TagFloat*>(tag));
        break;
    case TagType::TAG_DOUBLE:
        writeTag(dynamic_cast<TagDouble*>(tag));
        break;
    case TagType::TAG_BYTE_ARRAY:
        writeTag(dynamic_cast<TagByteArray*>(tag));
        break;
    case TagType::TAG_STRING:
        writeTag(dynamic_cast<TagString*>(tag));
        break;
    case TagType::TAG_LIST:
        writeTag(dynamic_cast<TagList*>(tag));
        break;
    case TagType::TAG_COMPOUND:
        writeTag(dynamic_cast<TagCompound*>(tag));
        break;
    case TagType::TAG_INT_ARRAY:
        writeTag(dynamic_cast<TagIntArray*>(tag));
        break;
    default:
        throw NbtException("unknow tag");
    }
}

}
