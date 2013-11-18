#include "NBTException.h"

namespace NBT
{

NBTException::NBTException(const std::string& message)
    : message(message)
{
}

NBTException::~NBTException()
{
}

} /* namespace NBT */
