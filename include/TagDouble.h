#ifndef TAGDOUBLE_H_
#define TAGDOUBLE_H_

#include "Tag.h"

namespace NBT
{

class TagDouble : public Tag
{
public:
    TagDouble(double value);
    TagDouble(const std::string& tagName, double value);
    virtual ~TagDouble();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

    /**
     * Define value of tag
     * @param newValue new value
     */
    void SetValue(double newValue);

    /**
     * Get value of tag
     * @return value as double
     */
    double GetValue() const;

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
    double value;
};

} /* namespace NBT */
#endif /* TAGDOUBLE_H_ */
