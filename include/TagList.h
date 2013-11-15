#ifndef TAGLIST_H_
#define TAGLIST_H_

#include "Tag.h"

#include <vector>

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
    void AddTag(Tag* tag);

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
     * Accept a visitor, see design patern Visitor
     * @param v
     */
    virtual void Accept(NbtVisitor &v) override;

private:
    TagType::eTagType listType;
    std::vector<Tag*> tagList;
};

} /* namespace NBT */
#endif /* TAGLIST_H_ */
