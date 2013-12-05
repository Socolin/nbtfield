#ifndef TAGEND_H_
#define TAGEND_H_

#include "Tag.h"
namespace NBT
{

class TagEnd : public Tag
{
public:
    TagEnd();
    TagEnd(const std::string& tagName);
    virtual ~TagEnd();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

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
};

} /* namespace NBT */

#endif /* TAGEND_H_ */
