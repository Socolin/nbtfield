#include "TagFloat.h"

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

} /* namespace NBT */
