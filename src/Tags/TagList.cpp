#include "TagList.h"

#include "NBTVisitor.h"

namespace NBT
{

TagList::TagList(TagType::eTagType listType)
    : listType(listType)
    , listSize(0)
{
}

NBT::TagList::TagList(const std::string& tagName, TagType::eTagType listType)
    : Tag(tagName)
    , listType(listType)
    , listSize(0)
{
}

TagList::~TagList()
{
    for (Tag* tag : tagList)
        delete tag;
    tagList.clear();
}

TagType::eTagType TagList::GetType() const
{
    return TagType::TAG_LIST;
}

void TagList::AddTag(Tag* tag) throw (NBTException)
{
    if (tag->GetType() == listType)
    {
        tagList.push_back(tag);
        listSize++;
    }
    else
        throw NBTException("Invalid tag type");
}

const std::vector<Tag*>& TagList::GetTagList() const
{
    return tagList;
}

TagType::eTagType TagList::GetListType() const
{
    return listType;
}

Tag* TagList::TakeTag(size_t pos)
{
    Tag* tag = nullptr;
    if (pos < listSize)
    {
        tag = tagList[pos];
        tagList.erase(tagList.begin() + pos);
    }
    return tag;
}

Tag* TagList::Clone()
{
    TagList* tag = new TagList(listType);
    tag->SetName(name);
    for (Tag* t: tagList)
    {
        tag->AddTag(t->Clone());
    }
    return tag;
}

void TagList::Accept(NBTVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
