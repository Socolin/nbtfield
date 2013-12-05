#include "TagString.h"

#include "NBTVisitor.h"

namespace NBT
{

TagString::TagString(const std::string& value)
    : value(value)
{
}
TagString::TagString(const std::string& tagName, const std::string& value)
    : Tag(tagName)
    , value(value)
{
}

TagString::~TagString()
{
}

TagType::eTagType TagString::GetType() const
{
    return TagType::TAG_STRING;
}

void TagString::SetValue(const std::string& newValue)
{
    value = newValue;
}

const std::string& TagString::GetValue() const
{
    return value;
}

Tag* TagString::Clone()
{
    TagString* tag = new TagString(value);
    tag->SetName(name);
    return tag;
}

void TagString::Accept(NBTVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */

