#ifndef TAGDOUBLE_H_
#define TAGDOUBLE_H_

#include "Tag.h"

namespace NBT
{

class TagDouble : public Tag
{
public:
    TagDouble(double value);
    virtual ~TagDouble();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

    /**
     * Get value of tag
     * @return value as double
     */
    double GetValue() const;

private:
    double value;
};

} /* namespace NBT */
#endif /* TAGDOUBLE_H_ */
