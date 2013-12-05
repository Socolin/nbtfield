#include "TagIntArray.h"

#include <cstring>

#include "NBTVisitor.h"

namespace NBT
{

TagIntArray::TagIntArray(size_t size)
    : size(size)
{
    array = new int[size];
}

TagIntArray::TagIntArray(const std::string& tagName, size_t size)
    : Tag(tagName)
    , size(size)
{
    array = new int[size];
}

TagIntArray::~TagIntArray()
{
    delete[] array;
}

TagType::eTagType TagIntArray::GetType() const
{
    return TagType::TAG_INT_ARRAY;
}

void TagIntArray::SetArray(int* newArray, size_t newSize)
{
    delete[] array;
    array = newArray;
    size = newSize;
}

int* TagIntArray::GetData() const
{
    return array;
}

size_t TagIntArray::GetSize() const
{
    return size;
}

int* TagIntArray::TakeData()
{
    int* value = array;
    array = nullptr;
    return value;
}

Tag* TagIntArray::Clone()
{
    TagIntArray* tag = new TagIntArray(size);
    tag->SetName(name);
    memcpy(tag->GetData(), array, size * sizeof(int));
    return tag;
}

void TagIntArray::Accept(NBTVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
