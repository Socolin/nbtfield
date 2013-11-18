#ifndef NBTEXCEPTION_H_
#define NBTEXCEPTION_H_

#include <string>

namespace NBT
{

class NBTException
{
public:
    NBTException(const std::string& message);
    virtual ~NBTException();

    virtual const char* what() const throw ()
    {
        return message.c_str();
    }
private:
    std::string message;
};

} /* namespace NBT */

#endif /* NBTEXCEPTION_H_ */
