#include "TagCompound.h"

#include "NbtVisitor.h"

namespace NBT
{

TagCompound::TagCompound()
{
}

TagCompound::~TagCompound()
{
    for (auto itr : tagMap)
    {
        delete itr.second;
    }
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

void TagCompound::Accept(NbtVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */

