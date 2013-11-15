#include "TagLong.h"

namespace NBT
{

TagLong::TagLong(long long value)
    : value(value)
{
}

TagLong::~TagLong()
{
}

TagType::eTagType TagLong::GetType() const
{
    return TagType::TAG_LONG;
}

long long TagLong::GetValue() const
{
    return value;
}

} /* namespace NBT */
