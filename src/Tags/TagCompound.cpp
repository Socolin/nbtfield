#include "TagCompound.h"

#include <cstring>

#include "NBTVisitor.h"

#include "TagByte.h"
#include "TagShort.h"
#include "TagInt.h"
#include "TagLong.h"
#include "TagFloat.h"
#include "TagDouble.h"
#include "TagString.h"
#include "TagIntArray.h"
#include "TagByteArray.h"

namespace NBT
{

TagCompound::TagCompound()
{
}

TagCompound::TagCompound(const std::string& tagName)
    : Tag(tagName)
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
    Tag* oldTag = tagMap[tag->GetName()];
    delete oldTag;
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

bool TagCompound::HasKey(const std::string& string) const
{
    return tagMap.find(string) != tagMap.end();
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

char TagCompound::GetByte(const std::string& key, const char defaultValue) const
{
    TagByte* tag = GetTagAs<TagByte>(key);
    if (tag)
    {
        return tag->GetValue();
    }
    return defaultValue;
}

short TagCompound::GetShort(const std::string& key, const short defaultValue) const
{
    TagShort* tag = GetTagAs<TagShort>(key);
    if (tag)
    {
        return tag->GetValue();
    }
    return defaultValue;
}

int TagCompound::GetInt(const std::string& key, const int defaultValue) const
{
    TagInt* tag = GetTagAs<TagInt>(key);
    if (tag)
    {
        return tag->GetValue();
    }
    return defaultValue;
}

long long TagCompound::GetLong(const std::string& key, const long long defaultValue) const
{
    TagLong* tag = GetTagAs<TagLong>(key);
    if (tag)
    {
        return tag->GetValue();
    }
    return defaultValue;
}

bool TagCompound::GetBool(const std::string& key, const bool defaultValue) const
{
    TagByte* tag = GetTagAs<TagByte>(key);
    if (tag)
    {
        return tag->GetValue();
    }
    return defaultValue;
}

float TagCompound::GetFloat(const std::string& key, const float defaultValue) const
{
    TagFloat* tag = GetTagAs<TagFloat>(key);
    if (tag)
    {
        return tag->GetValue();
    }
    return defaultValue;
}

double TagCompound::GetDouble(const std::string& key, const double defaultValue) const
{
    TagDouble* tag = GetTagAs<TagDouble>(key);
    if (tag)
    {
        return tag->GetValue();
    }
    return defaultValue;
}

std::string TagCompound::GetString(const std::string& key, const std::string& defaultValue) const
{
    TagString* tag = GetTagAs<TagString>(key);
    if (tag)
    {
        return tag->GetValue();
    }
    return defaultValue;
}

void TagCompound::AddByteArray(const std::string& name, const char* data, const size_t size)
{
    TagByteArray* tag = new TagByteArray(name, size);
    memcpy(tag->GetData(), data, size);
    AddTag(tag);
}

void TagCompound::AddIntArray(const std::string& name, const int* data, const size_t size)
{
    TagIntArray* tag = new TagIntArray(name, size);
    memcpy(tag->GetData(), data, size * sizeof (int));
    AddTag(tag);
}

void TagCompound::AddByte(const std::string& name, const int value)
{
    AddTag(new TagByte(name, value));
}

void TagCompound::AddShort(const std::string& name, const int value)
{
    AddTag(new TagShort(name, value));
}

void TagCompound::AddInt(const std::string& name, const int value)
{
    AddTag(new TagInt(name, value));
}

void TagCompound::AddLong(const std::string& name, const long long value)
{
    AddTag(new TagLong(name, value));
}

void TagCompound::AddFloat(const std::string& name, const float value)
{
    AddTag(new TagFloat(name, value));
}

void TagCompound::AddDouble(const std::string& name, const double value)
{
    AddTag(new TagDouble(name, value));
}

void TagCompound::AddString(const std::string& name, const std::string& value)
{
    AddTag(new TagString(name, value));
}

} /* namespace NBT */
