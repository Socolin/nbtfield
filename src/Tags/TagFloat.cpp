#include "TagFloat.h"

#include "NBTVisitor.h"

namespace NBT
{

TagFloat::TagFloat(float value)
    : value(value)
{
}

TagFloat::TagFloat(const std::string& tagName, float value)
    : Tag(tagName)
    , value(value)
{
}

TagFloat::~TagFloat()
{
}

TagType::eTagType TagFloat::GetType() const
{
    return TagType::TAG_FLOAT;
}

void TagFloat::SetValue(float newValue)
{
    value = newValue;
}

float TagFloat::GetValue() const
{
    return value;
}

Tag* TagFloat::Clone()
{
    TagFloat* tag = new TagFloat(value);
    tag->SetName(name);
    return tag;
}

void TagFloat::Accept(NBTVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
