#include "SaveLoadSystem.h"

#include <cassert>

#include "Tag.h"
#include "TagEnd.h"

namespace NBT
{

SaveLoadSystem::SaveLoadSystem()
    : root(nullptr)
{

}

SaveLoadSystem::~SaveLoadSystem()
{
    delete root;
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

Tag* SaveLoadSystem::readTagData(char type) throw (NbtException)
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
void SaveLoadSystem::readNbtData() throw (NbtException)
{
    assert(root == nullptr);
    root = readTag();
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

} /* namespace NBT */
