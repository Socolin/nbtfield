#ifndef TAGSTRING_H_
#define TAGSTRING_H_

#include "Tag.h"

#include <string>

namespace NBT
{

class TagString : public Tag
{
public:
    TagString(const std::string& value);
    TagString(const std::string& tagName, const std::string& value);
    virtual ~TagString();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

    /**
     * Define value of tag
     * @param newValue new value
     */
    void SetValue(const std::string& newValue);

    /**
     * Get value of tag
     * @return value as string
     */
    const std::string& GetValue() const;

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
    std::string value;
};

} /* namespace NBT */
#endif /* TAGSTRING_H_ */
