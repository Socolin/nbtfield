#include "TagByte.h"

#include "NbtVisitor.h"

namespace NBT
{

TagByte::TagByte(char value)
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

void TagByte::Accept(NbtVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
