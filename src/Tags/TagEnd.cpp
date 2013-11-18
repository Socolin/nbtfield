#include "TagEnd.h"

#include "NbtVisitor.h"

namespace NBT
{

TagEnd::TagEnd()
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

void TagEnd::Accept(NbtVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
