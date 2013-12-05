#include "Tag.h"

namespace NBT
{

Tag::Tag()
{
}

Tag::Tag(const std::string& tagName)
    : name(tagName)
{
}

Tag::~Tag()
{
}

void Tag::SetName(const std::string& name)
{
    this->name = name;
}

const std::string& Tag::GetName() const
{
    return name;
}

} /* namespace NBT */
