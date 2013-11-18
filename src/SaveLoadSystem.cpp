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

Tag* SaveLoadSystem::readTag() throw (NBTException)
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

void SaveLoadSystem::readNBTData() throw (NBTException)
{
    assert(root == nullptr);
    root = readTag();
}

void SaveLoadSystem::writeNBTData() throw (NBTException)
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

Tag* SaveLoadSystem::readTagByte() throw (NBTException)
{
    char value = readByte();
    return new TagByte(value);
}
Tag* SaveLoadSystem::readTagShort() throw (NBTException)
{
    short value = readShort();
    return new TagShort(value);
}
Tag* SaveLoadSystem::readTagInt() throw (NBTException)
{
    int value = readInt();
    return new TagInt(value);
}
Tag* SaveLoadSystem::readTagLong() throw (NBTException)
{
    long long value = readLong();
    return new TagLong(value);
}
Tag* SaveLoadSystem::readTagFloat() throw (NBTException)
{
    float value = readFloat();
    return new TagFloat(value);
}
Tag* SaveLoadSystem::readTagDouble() throw (NBTException)
{
    double value = readDouble();
    return new TagDouble(value);
}
Tag* SaveLoadSystem::readTagByteArray() throw (NBTException)
{
    int size = readInt();

    TagByteArray *tagByteArray = new TagByteArray(size);
    char *data = tagByteArray->GetData();

    readDataToBuffer(data, size);

    return tagByteArray;
}

Tag* SaveLoadSystem::readTagString() throw (NBTException)
{
    std::string value;
    readString(value);
    return new TagString(value);
}
Tag* SaveLoadSystem::readTagList() throw (NBTException)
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
Tag* SaveLoadSystem::readTagCompound() throw (NBTException)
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

Tag* SaveLoadSystem::readTagIntArray() throw (NBTException)
{
    int size = readInt();

    TagIntArray *tagIntArray = new TagIntArray(size);
    int *data = tagIntArray->GetData();

    for (int i = 0; i < size; i++)
        data[i] = readInt();

    return tagIntArray;
}

void SaveLoadSystem::writeTag(TagEnd* /*tag*/) throw (NBTException)
{
}

void SaveLoadSystem::writeTag(TagByte* tag) throw (NBTException)
{
    writeByte(tag->GetValue());
}

void SaveLoadSystem::writeTag(TagShort* tag) throw (NBTException)
{
    writeShort(tag->GetValue());
}

void SaveLoadSystem::writeTag(TagInt* tag) throw (NBTException)
{
    writeInt(tag->GetValue());
}

void SaveLoadSystem::writeTag(TagLong* tag) throw (NBTException)
{
    writeLong(tag->GetValue());
}

void SaveLoadSystem::writeTag(TagFloat* tag) throw (NBTException)
{
    writeFloat(tag->GetValue());
}

void SaveLoadSystem::writeTag(TagDouble* tag) throw (NBTException)
{
    writeDouble(tag->GetValue());
}

void SaveLoadSystem::writeTag(TagByteArray* tag) throw (NBTException)
{
    writeInt(tag->GetSize());
    writeBuffer(tag->GetData(), tag->GetSize());
}

void SaveLoadSystem::writeTag(TagString* tag) throw (NBTException)
{
    writeString(tag->GetValue());
}

void SaveLoadSystem::writeTag(TagList* tag) throw (NBTException)
{
    writeByte(tag->GetListType());
    writeInt(tag->GetTagList().size());
    for (Tag* tagItr : tag->GetTagList())
    {
        writeTagData(tagItr);
    }
}

void SaveLoadSystem::writeTag(TagCompound* tag) throw (NBTException)
{
    auto tagList = tag->GetTags();
    for (auto tagItr : tagList)
    {
        writeTag(tagItr.second);
    }
    writeByte(TagType::TAG_END);
}


void SaveLoadSystem::writeTag(TagIntArray* tag) throw (NBTException)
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
