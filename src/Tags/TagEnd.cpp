#include "TagEnd.h"

#include "NBTVisitor.h"

namespace NBT
{

TagEnd::TagEnd()
{
}

TagEnd::TagEnd(const std::string& tagName)
    : Tag(tagName)
{
}

TagEnd::~TagEnd()
{
}

TagType::eTagType TagEnd::GetType() const
{
    return TagType::TAG_END;
}

Tag* TagEnd::Clone()
{
    TagEnd* tag = new TagEnd();
    tag->SetName(name);
    return tag;
}

void TagEnd::Accept(NBTVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
