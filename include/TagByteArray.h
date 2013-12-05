#ifndef TAGBYTEARRAY_H_
#define TAGBYTEARRAY_H_

#include "Tag.h"

namespace NBT
{

class TagByteArray : public Tag
{
public:
    TagByteArray(size_t size);
    TagByteArray(const std::string& tagName, size_t size);
    virtual ~TagByteArray();

    /**
     * Get type of tag, see TagType::eTagType for list
     * @return type of tag
     */
    TagType::eTagType GetType() const override;

    /**
     * Change array contained in tag, delete the previous array
     * @param newArray new pointer to char array
     * @param newSize size of array
     */
    void SetArray(char* newArray, size_t newSize);

    /**
     * Get data of array
     * @return value as float
     */
    char* GetData() const;

    /**
     * Get size of array
     * @return value as float
     */
    size_t GetSize() const;

    /**
     * Take data, this mean the array will be remove from the tag
     * array = nullptr, so it will not be free when tag will be deleted
     * @return pointer to data, must be delete[] after used
     */
    char* TakeData();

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
    size_t size;
    char* array;
};

} /* namespace NBT */
#endif /* TAGBYTEARRAY_H_ */
