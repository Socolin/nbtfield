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

Tag* TagShort::Clone()
{
    TagShort* tag = new TagShort(value);
    tag->SetName(name);
    return tag;
}

void TagShort::Accept(NbtVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
