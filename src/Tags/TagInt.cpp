#include "TagInt.h"

#include "NbtVisitor.h"

namespace NBT
{

TagInt::TagInt(int value)
    : value(value)
{
}

TagInt::~TagInt()
{
}

TagType::eTagType TagInt::GetType() const
{
    return TagType::TAG_INT;
}

int TagInt::GetValue() const
{
    return value;
}

void TagInt::Accept(NbtVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
