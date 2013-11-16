#ifndef SAVELOADSYSTEM_H_
#define SAVELOADSYSTEM_H_

#include <zlib.h>
#include <string>

#include "NbtException.h"

#define BUFFER_SIZE 2048

namespace NBT
{

class Tag;
class SaveLoadSystem
{
public:
    SaveLoadSystem();
    virtual ~SaveLoadSystem();

    /**
     * Read all tag and define the `root` tag
     */
    virtual bool Load() = 0;

    /**
     * Save all tag from `root`
     */
    virtual void Save() = 0;

    /**
     * Close end working on this
     */
    virtual void Close() = 0;

    Tag* GetRoot() const;

    void SetRoot(Tag* tag);

    Tag* TakeRoot();

protected:
    Tag* readTag() throw (NbtException);
    Tag* readTagData(char type) throw (NbtException);
    void readNbtData() throw (NbtException);

    virtual void readBuffer() throw (NbtException) = 0;
    virtual void readDataToBuffer(char* data, int size) throw (NbtException) = 0;

    virtual char readByte() throw (NbtException) = 0;
    virtual short readShort() throw (NbtException) = 0;
    virtual int readInt() throw (NbtException) = 0;
    virtual long long readLong() throw (NbtException) = 0;
    virtual float readFloat() throw (NbtException) = 0;
    virtual double readDouble() throw (NbtException) = 0;
    virtual void readString(std::string& string) throw (NbtException) = 0;

    inline Tag* readTagByte() throw (NbtException);
    inline Tag* readTagShort() throw (NbtException);
    inline Tag* readTagInt() throw (NbtException);
    inline Tag* readTagLong() throw (NbtException);
    inline Tag* readTagFloat() throw (NbtException);
    inline Tag* readTagDouble() throw (NbtException);
    inline Tag* readTagByteArray() throw (NbtException);
    inline Tag* readTagString() throw (NbtException);
    inline Tag* readTagList() throw (NbtException);
    inline Tag* readTagCompound() throw (NbtException);
    inline Tag* readTagIntArray() throw (NbtException);

protected:
    typedef union
    {
        int i;
        float f;
    } IntToFloat;

    typedef union
    {
        long long i;
        double f;
    } LongToDouble;
private:
    Tag* root;
};

} /* namespace NBT */

#include "SaveLoadSystem.hxx"

#endif /* SAVELOADSYSTEM_H_ */
