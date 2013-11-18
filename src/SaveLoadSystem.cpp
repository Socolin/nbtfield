#include "SaveLoadSystem.h"

#include <cassert>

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

SaveLoadSystem::SaveLoadSystem()
    : root(nullptr)
{

}

SaveLoadSystem::SaveLoadSystem(Tag* root)
    : root(root)
{
}

SaveLoadSystem::~SaveLoadSystem()
{
    delete root;
}

std::string SaveLoadSystem::GetLastErrorMessage()
{
    std::string lastErrorMessage;
    std::swap(errorMessage, lastErrorMessage);
    return lastErrorMessage;
}

Tag* SaveLoadSystem::readTag() throw (NbtException)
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

void SaveLoadSystem::readNbtData() throw (NbtException)
{
    assert(root == nullptr);
    root = readTag();
}

void SaveLoadSystem::writeNbtData() throw (NbtException)
{
    assert(root != nullptr);
    writeTag(root);
}

Tag* SaveLoadSystem::GetRoot() const
{
    return root;
}

void SaveLoadSystem::SetRoot(Tag* tag)
{
    if (root)
        delete root;
    root = tag;
}

Tag* SaveLoadSystem::TakeRoot()
{
    Tag* root_tag = root;
    root = nullptr;
    return root_tag;
}

void SaveLoadSystem::ClearRoot()
{
    root = nullptr;
}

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

inline Tag* SaveLoadSystem::readTagIntArray() throw (NbtException)
{
    int size = readInt();

    TagIntArray *tagIntArray = new TagIntArray(size);
    int *data = tagIntArray->GetData();

    for (int i = 0; i < size; i++)
        data[i] = readInt();

    return tagIntArray;
}

void SaveLoadSystem::writeTag(TagEnd* /*tag*/) throw (NbtException)
{
}

void SaveLoadSystem::writeTag(TagByte* tag) throw (NbtException)
{
    writeByte(tag->GetValue());
}

void SaveLoadSystem::writeTag(TagShort* tag) throw (NbtException)
{
    writeShort(tag->GetValue());
}

void SaveLoadSystem::writeTag(TagInt* tag) throw (NbtException)
{
    writeInt(tag->GetValue());
}

void SaveLoadSystem::writeTag(TagLong* tag) throw (NbtException)
{
    writeLong(tag->GetValue());
}

void SaveLoadSystem::writeTag(TagFloat* tag) throw (NbtException)
{
    writeFloat(tag->GetValue());
}

void SaveLoadSystem::writeTag(TagDouble* tag) throw (NbtException)
{
    writeDouble(tag->GetValue());
}

void SaveLoadSystem::writeTag(TagByteArray* tag) throw (NbtException)
{
    writeInt(tag->GetSize());
    writeBuffer(tag->GetData(), tag->GetSize());
}

void SaveLoadSystem::writeTag(TagString* tag) throw (NbtException)
{
    writeString(tag->GetValue());
}

void SaveLoadSystem::writeTag(TagList* tag) throw (NbtException)
{
    writeByte(tag->GetListType());
    writeInt(tag->GetTagList().size());
    for (Tag* tagItr : tag->GetTagList())
    {
        writeTagData(tagItr);
    }
}

void SaveLoadSystem::writeTag(TagCompound* tag) throw (NbtException)
{
    auto tagList = tag->GetTags();
    for (auto tagItr : tagList)
    {
        writeTag(tagItr.second);
    }
    writeByte(TagType::TAG_END);
}


void SaveLoadSystem::writeTag(TagIntArray* tag) throw (NbtException)
{
    int size = tag->GetSize();
    writeInt(size);
    int* data = tag->GetData();
    for (int i = 0; i < size; i++)
    {
        writeInt(data[i]);
    }
}

} /* namespace NBT */
