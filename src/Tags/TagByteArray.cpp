#include "TagByteArray.h"

#include <cstring>

#include "NBTVisitor.h"

namespace NBT
{

TagByteArray::TagByteArray(size_t size)
    : size(size)
{
    array = new char[size];
}

TagByteArray::TagByteArray(const std::string& tagName, size_t size)
    : Tag(tagName)
    , size(size)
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

void TagByteArray::SetArray(char* newArray, size_t newSize)
{
    delete[] array;
    array = newArray;
    size = newSize;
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

Tag* TagByteArray::Clone()
{
    TagByteArray* tag = new TagByteArray(size);
    tag->SetName(name);
    memcpy(tag->GetData(), array, size);
    return tag;
}

void TagByteArray::Accept(NBTVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */

