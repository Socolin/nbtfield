#include "TagInt.h"

#include "NBTVisitor.h"

namespace NBT
{

TagInt::TagInt(int value)
    : value(value)
{
}

TagInt::TagInt(const std::string& tagName, int value)
    : Tag(tagName)
    , value(value)
{
}

TagInt::~TagInt()
{
}

TagType::eTagType TagInt::GetType() const
{
    return TagType::TAG_INT;
}

void TagInt::SetValue(int newValue)
{
    value = newValue;
}

int TagInt::GetValue() const
{
    return value;
}

Tag* TagInt::Clone()
{
    TagInt* tag = new TagInt(value);
    tag->SetName(name);
    return tag;
}

void TagInt::Accept(NBTVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
