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
    virtual ~TagCompound();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

    /**
     * Add tag to map
     * @param tag tag
     */
    void AddTag(Tag* tag);

    /**
     * Get tag from his name
     * @param name
     * @return tag, or null ptr if not found
     */
    Tag* GetTag(const std::string& name) const;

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
     * Accept a visitor, see design patern Visitor
     * @param v
     */
    virtual void Accept(NbtVisitor &v) override;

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
