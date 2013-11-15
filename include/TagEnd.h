#ifndef TAGEND_H_
#define TAGEND_H_

#include "Tag.h"
namespace NBT
{

class TagEnd : public Tag
{
public:
    TagEnd();
    virtual ~TagEnd();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

};

} /* namespace NBT */

#endif /* TAGEND_H_ */
