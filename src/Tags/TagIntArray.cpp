#include "TagIntArray.h"

#include <cstring>

#include "NbtVisitor.h"

namespace NBT
{

TagIntArray::TagIntArray(size_t size)
    : size(size)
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

void TagIntArray::Accept(NbtVisitor& v)
{
    v.Visit(this);
}

} /* namespace NBT */
