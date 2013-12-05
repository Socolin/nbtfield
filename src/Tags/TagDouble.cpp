#include "TagDouble.h"

#include "NBTVisitor.h"

namespace NBT
{

TagDouble::TagDouble(double value)
    : value(value)
{
}

TagDouble::TagDouble(const std::string& tagName, double value)
    : Tag(tagName)
    , value(value)
{
}

TagDouble::~TagDouble()
{
}

TagType::eTagType TagDouble::GetType() const
{
    return TagType::TAG_DOUBLE;
}

void TagDouble::SetValue(double newValue)
{
    value = newValue;
}

double TagDouble::GetValue() const
{
    return value;
}

Tag* TagDouble::Clone()
{
    TagDouble* tag = new TagDouble(value);
    tag->SetName(name);
    return tag;
}

void TagDouble::Accept(NBTVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */

