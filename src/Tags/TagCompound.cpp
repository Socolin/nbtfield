#include "TagCompound.h"

#include "NBTVisitor.h"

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

Tag* TagCompound::TakeTag(const std::string& name)
{
    auto tagItr = tagMap.find(name);
    if (tagItr == tagMap.end())
    {
        return nullptr;
    }
    Tag* tag = tagItr->second;
    tagMap.erase(tagItr);
    return tag;
}

const std::map<std::string, Tag*>& TagCompound::GetTags() const
{
    return tagMap;
}

Tag* TagCompound::Clone()
{
    TagCompound* tag = new TagCompound();
    tag->SetName(name);
    for (auto tagItr : tagMap)
    {
        tag->AddTag(tagItr.second->Clone());
    }
    return tag;
}

void TagCompound::Accept(NBTVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */

