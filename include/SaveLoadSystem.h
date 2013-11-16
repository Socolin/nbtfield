#ifndef SAVELOADSYSTEM_H_
#define SAVELOADSYSTEM_H_

#include <zlib.h>
#include <string>

#include "NbtException.h"

#include "TagByte.h"
#include "TagShort.h"
#include "TagInt.h"
#include "TagLong.h"
#include "TagFloat.h"
#include "TagDouble.h"
#include "TagByteArray.h"
#include "TagString.h"
#include "TagList.h"
#include "TagCompound.h"
#include "TagIntArray.h"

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
    inline Tag* readTagData(char type) throw (NbtException);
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

    Tag* readTagByte() throw (NbtException);
    Tag* readTagShort() throw (NbtException);
    Tag* readTagInt() throw (NbtException);
    Tag* readTagLong() throw (NbtException);
    Tag* readTagFloat() throw (NbtException);
    Tag* readTagDouble() throw (NbtException);
    Tag* readTagByteArray() throw (NbtException);
    Tag* readTagString() throw (NbtException);
    Tag* readTagList() throw (NbtException);
    Tag* readTagCompound() throw (NbtException);
    Tag* readTagIntArray() throw (NbtException);
private:
//    virtual void writeByte(char value) throw (NbtException) = 0;
//    virtual void writeShort(short value) throw (NbtException) = 0;
//    virtual void writeInt(int value) throw (NbtException) = 0;
//    virtual void writeLong(long long value) throw (NbtException) = 0;
//    virtual void writeFloat(float value) throw (NbtException) = 0;
//    virtual void writeDouble(double value) throw (NbtException) = 0;
//    virtual void writeString(const std::string& string) throw (NbtException) = 0;
//    virtual void writeBuffer(const char* data, size_t size) throw (NbtException) = 0;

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
