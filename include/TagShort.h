#ifndef TAGSHORT_H_
#define TAGSHORT_H_

#include "Tag.h"

namespace NBT
{

class TagShort : public Tag
{
public:
    TagShort(short value);
    TagShort(const std::string& tagName, short value);
    virtual ~TagShort();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

    /**
     * Define value of tag
     * @param newValue new value
     */
    void SetValue(short newValue);

    /**
     * Get value of tag
     * @return value as short
     */
    short GetValue() const;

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
    short value;
};

} /* namespace NBT */

#endif /* TAGSHORT_H_ */
