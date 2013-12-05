#ifndef TAGFLOAT_H_
#define TAGFLOAT_H_

#include "Tag.h"

namespace NBT
{

class TagFloat : public Tag
{
public:
    TagFloat(float value);
    TagFloat(const std::string& tagName, float value);
    virtual ~TagFloat();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

    /**
     * Define value of tag
     * @param newValue new value
     */
    void SetValue(float newValue);

    /**
     * Get value of tag
     * @return value as float
     */
    float GetValue() const;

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
    float value;
};

} /* namespace NBT */
#endif /* TAGFLOAT_H_ */
