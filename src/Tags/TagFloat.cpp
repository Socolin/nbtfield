#include "TagFloat.h"

#include "NbtVisitor.h"

namespace NBT
{

TagFloat::TagFloat(float value)
    : value(value)
{

}

TagFloat::~TagFloat()
{
}

TagType::eTagType TagFloat::GetType() const
{
    return TagType::TAG_FLOAT;
}

float TagFloat::GetValue() const
{
    return value;
}

void TagFloat::Accept(NbtVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
