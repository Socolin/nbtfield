#include "TagShort.h"

#include "NBTVisitor.h"

namespace NBT
{

TagShort::TagShort(short value)
    : value(value)
{
}

TagShort::TagShort(const std::string& tagName, short value)
    : Tag(tagName)
    , value(value)
{
}

TagShort::~TagShort()
{
}

TagType::eTagType TagShort::GetType() const
{
    return TagType::TAG_SHORT;
}

void TagShort::SetValue(short newValue)
{
    value = newValue;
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

void TagShort::Accept(NBTVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */

