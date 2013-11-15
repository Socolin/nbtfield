#ifndef TAGFLOAT_H_
#define TAGFLOAT_H_

#include "Tag.h"

namespace NBT
{

class TagFloat : public Tag
{
public:
    TagFloat(float value);
    virtual ~TagFloat();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

    /**
     * Get value of tag
     * @return value as float
     */
    float GetValue() const;
private:
    float value;
};

} /* namespace NBT */
#endif /* TAGFLOAT_H_ */
