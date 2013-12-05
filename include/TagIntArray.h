#ifndef TAGINTARRAY_H_
#define TAGINTARRAY_H_

#include "Tag.h"

namespace NBT
{

class TagIntArray : public Tag
{
public:
    TagIntArray(size_t size);
    TagIntArray(const std::string& tagName, size_t size);
    virtual ~TagIntArray();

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
    void SetArray(int* newArray, size_t newSize);

    /**
     * Get data of array
     * @return value as float
     */
    int* GetData() const;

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
    int* TakeData();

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
    int* array;
};

} /* namespace NBT */
#endif /* TAGINTARRAY_H_ */
