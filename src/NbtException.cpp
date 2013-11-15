#include "NbtException.h"

namespace NBT
{

NbtException::NbtException(const std::string& message)
    : message(message)
{
}

NbtException::~NbtException()
{
}

} /* namespace NBT */
