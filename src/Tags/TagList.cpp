#include "TagList.h"

#include "NbtAssert.h"
#include "NbtVisitor.h"

namespace NBT
{

TagList::TagList(TagType::eTagType listType)
    : listType(listType)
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

void TagList::AddTag(Tag* tag)
{
    NBT_ASSERT(tag->GetType() == listType, "listType: " << listType << " tag:" << tag->GetType() );
    tagList.push_back(tag);
}

const std::vector<Tag*>& TagList::GetTagList() const
{
    return tagList;
}

TagType::eTagType TagList::GetListType() const
{
    return listType;
}

void TagList::Accept(NbtVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
