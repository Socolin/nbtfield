#ifndef TAGINT_H_
#define TAGINT_H_

#include "Tag.h"

namespace NBT
{

class TagInt : public Tag
{
public:
    TagInt(int value);
    TagInt(const std::string& tagName, int value);
    virtual ~TagInt();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

    /**
     * Define value of tag
     * @param newValue new value
     */
    void SetValue(int newValue);

    /**
     * Get value of tag
     * @return value as int
     */
    int GetValue() const;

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
    int value;
};

} /* namespace NBT */

#endif /* TAGINT_H_ */
