#ifndef TAGCOMPOUND_H_
#define TAGCOMPOUND_H_

#include "Tag.h"

#include <map>
#include <string>

namespace NBT
{

class TagCompound : public Tag
{
public:
    TagCompound();
    TagCompound(const std::string& tagName);
    virtual ~TagCompound();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

    /**
     * Add tag to map, if another tag with same name is already
     * in tag, the new replace, and old is delete
     * @param tag tag
     */
    void AddTag(Tag* tag);

    /**
     * Get tag from his name, if exist.
     * @param name name of tag
     * @return tag, or null ptr if not found
     */
    Tag* GetTag(const std::string& name) const;

    /**
     * Get tag from his name, if exist.
     * Remove from map.
     * @param name name of tag
     * @return tag, or null ptr if not found
     */
    Tag* TakeTag(const std::string& name);

    /**
     * Return type casted into asked type.
     * @param name name of tag
     * @return tag on asked type if possible, else nullptr
     */
    template<typename T>
    T* GetTagAs(const std::string& name) const;

    /**
     * Get list of all tag
     * @return read only list of tag
     */
    const std::map<std::string, Tag*>& GetTags() const;

    /**
     * Check if tag with asked name is present
     * @param string name of asked tag
     * @return true if present in tag
     */
    bool HasKey(const std::string& string) const;

    /**
     * Do a clone of tag
     * @return a copy ot tag
     */
    Tag* Clone() override;

    /**
     * Accept a visitor, see design patern Visitor
     * @param v
     */
    virtual void Accept(NBTVisitor &v) override;

    char GetByte(const std::string &key, const char defaultValue) const;
    short GetShort(const std::string &key, const short defaultValue) const;
    int GetInt(const std::string &key, const int defaultValue) const;
    long long GetLong(const std::string &key, const long long defaultValue) const;
    bool GetBool(const std::string &key, const bool defaultValue) const;
    float GetFloat(const std::string &key, const float defaultValue) const;
    double GetDouble(const std::string &key, const double defaultValue) const;
    std::string GetString(const std::string &key, const std::string& defaultValue) const;

private:
    std::map<std::string, Tag*> tagMap;
};

template<typename T>
inline T* TagCompound::GetTagAs(const std::string& name) const
{
    auto tagItr = tagMap.find(name);
    if (tagItr == tagMap.end())
    {
        return nullptr;
    }
    Tag* tag = tagItr->second;
    T* returnValue = dynamic_cast<T*>(tag);
    return returnValue;
}

} /* namespace NBT */

#endif /* TAGCOMPOUND_H_ */
