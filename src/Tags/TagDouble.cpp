#include "TagDouble.h"

namespace NBT
{

TagDouble::TagDouble(double value)
    : value(value)
{
}

TagDouble::~TagDouble()
{
}

TagType::eTagType TagDouble::GetType() const
{
    return TagType::TAG_DOUBLE;
}

double TagDouble::GetValue() const
{
    return value;
}

} /* namespace NBT */
