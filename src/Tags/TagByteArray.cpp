#include "TagByteArray.h"

namespace NBT
{

TagByteArray::TagByteArray(size_t size)
    : size(size)
{
    array = new char[size];
}

TagByteArray::~TagByteArray()
{
    delete[] array;
}

TagType::eTagType TagByteArray::GetType() const
{
    return TagType::TAG_BYTE_ARRAY;
}

char* TagByteArray::GetData() const
{
    return array;
}

size_t TagByteArray::GetSize() const
{
    return size;
}

char* TagByteArray::TakeData()
{
    char* value = array;
    array = nullptr;
    return value;
}

} /* namespace NBT */
