#ifndef TAGBYTE_H_
#define TAGBYTE_H_

#include "Tag.h"

namespace NBT
{

class TagByte : public Tag
{
public:
    TagByte(char value);
    TagByte(const std::string& tagName, char value);
    virtual ~TagByte();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

    /**
     * Define value of tag
     * @param newValue new value
     */
    void SetValue(char newValue);

    /**
     * Get value of tag
     * @return value as signed char
     */
    signed char GetValue() const;

    /**
     * Get value of tag as unsigned byte
     * @return value as unsigned char
     */
    unsigned char GetUValue() const;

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
    union uChar
    {
        char raw_char;
        signed char s_char;
        unsigned char u_char;
    };

    uChar value;
};

} /* namespace NBT */

#endif /* TAGBYTE_H_ */
