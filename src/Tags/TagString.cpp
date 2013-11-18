#include "TagString.h"

#include "NbtVisitor.h"

namespace NBT
{

TagString::TagString(const std::string& value)
    : value(value)
{
}

TagString::~TagString()
{
}

TagType::eTagType TagString::GetType() const
{
    return TagType::TAG_STRING;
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

void TagString::Accept(NbtVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
