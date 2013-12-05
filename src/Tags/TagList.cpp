#include "TagList.h"

#include "NBTVisitor.h"

#include "TagFloat.h"
#include "TagDouble.h"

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

TagList::TagList(const std::string& tagName, std::initializer_list<float> values)
    : Tag(tagName)
    , listType(NBT::TagType::TAG_FLOAT)
    , listSize(0)
{
    for (float f : values)
    {
        TagFloat* tag = new TagFloat(f);
        tagList.push_back(tag);
    }
}

TagList::TagList(const std::string& tagName, std::initializer_list<double> values)
    : Tag(tagName)
    , listType(NBT::TagType::TAG_DOUBLE)
    , listSize(0)
{
    for (double d : values)
    {
        TagDouble* tag = new TagDouble(d);
        tagList.push_back(tag);
    }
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

