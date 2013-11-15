#include "TagShort.h"

#include "NbtVisitor.h"

namespace NBT
{

TagShort::TagShort(short value)
    : value(value)
{
}

TagShort::~TagShort()
{
}

TagType::eTagType TagShort::GetType() const
{
    return TagType::TAG_SHORT;
}

short TagShort::GetValue() const
{
    return value;
}

void TagShort::Accept(NbtVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
