#ifndef TAGLONG_H_
#define TAGLONG_H_

#include "Tag.h"

namespace NBT
{

class TagLong : public Tag
{
public:
    TagLong(long long value);
    TagLong(const std::string& tagName, long long value);
    virtual ~TagLong();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

    /**
     * Define value of tag
     * @param newValue new value
     */
    void SetValue(long newValue);

    /**
     * Get value of tag
     * @return value as long
     */
    long long GetValue() const;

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
    long long value;
};

} /* namespace NBT */

#endif /* TAGLONG_H_ */
