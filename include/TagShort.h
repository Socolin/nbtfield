#ifndef TAGSHORT_H_
#define TAGSHORT_H_

#include "Tag.h"

namespace NBT
{

class TagShort : public Tag
{
public:
    TagShort(short value);
    virtual ~TagShort();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

    /**
     * Get value of tag
     * @return value as short
     */
    short GetValue() const;

    /**
     * Accept a visitor, see design patern Visitor
     * @param v
     */
    virtual void Accept(NbtVisitor &v) override;

private:
    short value;
};

} /* namespace NBT */

#endif /* TAGSHORT_H_ */
