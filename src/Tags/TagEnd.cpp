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

void TagEnd::Accept(NbtVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
