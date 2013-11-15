#include "TagDouble.h"

#include "NbtVisitor.h"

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

void TagDouble::Accept(NbtVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
