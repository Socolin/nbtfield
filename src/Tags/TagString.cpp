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

void TagString::Accept(NbtVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
