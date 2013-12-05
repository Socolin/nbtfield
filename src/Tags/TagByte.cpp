#include "TagByte.h"

#include "NBTVisitor.h"

namespace NBT
{

TagByte::TagByte(char value)
{
    this->value.raw_char = value;
}

TagByte::TagByte(const std::string& tagName, char value)
    : Tag(tagName)
{
    this->value.raw_char = value;
}

TagByte::~TagByte()
{
}

TagType::eTagType TagByte::GetType() const
{
    return TagType::TAG_BYTE;
}

void TagByte::SetValue(char newValue)
{
    value.raw_char = newValue;
}

signed char TagByte::GetValue() const
{
    return value.s_char;
}

unsigned char TagByte::GetUValue() const
{
    return value.u_char;
}

Tag* TagByte::Clone()
{
    TagByte* tag = new TagByte(value.raw_char);
    tag->SetName(name);
    return tag;
}

void TagByte::Accept(NBTVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */

