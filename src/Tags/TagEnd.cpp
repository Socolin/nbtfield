#include "TagEnd.h"

namespace NBT
{

TagEnd::TagEnd()
{
}

TagEnd::~TagEnd()
{
}

TagType::eTagType TagEnd::GetType() const
{
    return TagType::TAG_END;
}

} /* namespace NBT */
