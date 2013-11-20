#include "TagLong.h"

#include "NBTVisitor.h"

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

void TagLong::SetValue(float newValue)
{
    value = newValue;
}

long long TagLong::GetValue() const
{
    return value;
}

Tag* TagLong::Clone()
{
    TagLong* tag = new TagLong(value);
    tag->SetName(name);
    return tag;
}

void TagLong::Accept(NBTVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
