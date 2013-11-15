#include "TagLong.h"

#include "NbtVisitor.h"

namespace NBT
{

TagLong::TagLong(long long value)
    : value(value)
{
}

TagLong::~TagLong()
{
}

TagType::eTagType TagLong::GetType() const
{
    return TagType::TAG_LONG;
}

long long TagLong::GetValue() const
{
    return value;
}

void TagLong::Accept(NbtVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
