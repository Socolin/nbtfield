#include "TagCompound.h"

namespace NBT
{

TagCompound::TagCompound()
{
}

TagCompound::~TagCompound()
{
}

TagType::eTagType TagCompound::GetType() const
{
    return TagType::TAG_COMPOUND;
}

void TagCompound::AddTag(Tag* tag)
{
    tagMap[tag->GetName()] = tag;
}

Tag* TagCompound::GetTag(const std::string& name) const
{
    auto tagItr = tagMap.find(name);
    if (tagItr == tagMap.end())
    {
        return nullptr;
    }
    return tagItr->second;
}

const std::map<std::string, Tag*>& TagCompound::GetTags() const
{
    return tagMap;
}

} /* namespace NBT */

