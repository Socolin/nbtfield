#ifndef TAGLIST_H_
#define TAGLIST_H_

#include "Tag.h"

#include <vector>

#include "NBTException.h"

namespace NBT
{

class TagList : public Tag
{
public:
    TagList(TagType::eTagType listType);
    virtual ~TagList();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

    /**
     * Add a tag to list
     * @param tag tag to add
     */
    void AddTag(Tag* tag) throw (NBTException);

    /**
     * Get list of tag, can't edit the list from here, just for read
     * @return list of tag
     */
    const std::vector<Tag*>& GetTagList() const;

    /**
     * Get type of tag contained in the list, see TagType::eTagType for list
     * @return type of tags in list
     */
    TagType::eTagType GetListType() const;

    /**
     * Return tag at asked pos, and remove it from list.
     * @param pos index in list, start at 0
     * @return a tag, or nullptr if out of range.
     */
    Tag* TakeTag(size_t pos);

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

private:
    TagType::eTagType listType;
    std::vector<Tag*> tagList;
    size_t listSize;
};

} /* namespace NBT */
#endif /* TAGLIST_H_ */
