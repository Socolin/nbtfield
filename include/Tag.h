#ifndef TAG_H_
# define TAG_H_

#include <string>

namespace NBT
{

namespace TagType
{
enum eTagType
{
    TAG_END,
    TAG_BYTE,
    TAG_SHORT,
    TAG_INT,
    TAG_LONG,
    TAG_FLOAT,
    TAG_DOUBLE,
    TAG_BYTE_ARRAY,
    TAG_STRING,
    TAG_LIST,
    TAG_COMPOUND,
    TAG_INT_ARRAY
};
} /* namespace TagType */

class NBTVisitor;
/**
 * This abstract class represent a Nbt tag.
 * A tag can have a name, and can contain data depending on his type.
 */
class Tag
{
public:
    Tag();
    Tag(const std::string& tagName);
    virtual ~Tag();

    /**
     * Cast the tag casted into type given in template.
     * @return casted tag into asked type, if possible, else it return nullptr.
     */
    template<typename T>
    T* GetTagAs();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    virtual TagType::eTagType GetType() const = 0;

    /**
     * Define tagname
     * @param name name of tag
     */
    void SetName(const std::string& name);

    /**
     * Get tag name
     * @return
     */
    const std::string& GetName() const;

    /**
     * Do a clone of tag
     * @return a copy ot tag
     */
    virtual Tag* Clone() = 0;

    /**
     * Accept a visitor, see design patern Visitor
     * @param v
     */
    virtual void Accept(NBTVisitor &v) = 0;

protected:
    std::string name;
};

} /* namespace NBT */

# include "Tag.hxx"

#endif /* TAG_H_ */
