#ifndef SAVELOADSYSTEM_H_
#define SAVELOADSYSTEM_H_

#include <zlib.h>
#include <string>

#include "NbtException.h"

#include "TagEnd.h"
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
    virtual bool Save() = 0;

    Tag* GetRoot() const;

    void SetRoot(Tag* tag);

    Tag* TakeRoot();

protected:
    void readNbtData() throw (NbtException);
    void writeNbtData() throw (NbtException);

private:
    Tag* readTag() throw (NbtException);
    inline Tag* readTagData(char type) throw (NbtException);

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
    inline void writeTag(Tag* tag) throw (NbtException);
    inline void writeTagData(Tag* tag) throw (NbtException);

    virtual void writeByte(char value) throw (NbtException) = 0;
    virtual void writeShort(short value) throw (NbtException) = 0;
    virtual void writeInt(int value) throw (NbtException) = 0;
    virtual void writeLong(long long value) throw (NbtException) = 0;
    virtual void writeFloat(float value) throw (NbtException) = 0;
    virtual void writeDouble(double value) throw (NbtException) = 0;
    virtual void writeString(const std::string& string) throw (NbtException) = 0;
    virtual void writeBuffer(const char* data, size_t size) throw (NbtException) = 0;

    void writeTag(TagEnd* tag) throw (NbtException);
    void writeTag(TagByte* tag) throw (NbtException);
    void writeTag(TagShort* tag) throw (NbtException);
    void writeTag(TagInt* tag) throw (NbtException);
    void writeTag(TagLong* tag) throw (NbtException);
    void writeTag(TagFloat* tag) throw (NbtException);
    void writeTag(TagDouble* tag) throw (NbtException);
    void writeTag(TagByteArray* tag) throw (NbtException);
    void writeTag(TagString* tag) throw (NbtException);
    void writeTag(TagList* tag) throw (NbtException);
    void writeTag(TagCompound* tag) throw (NbtException);
    void writeTag(TagIntArray* tag) throw (NbtException);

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
protected:
    Tag* root;
};

} /* namespace NBT */

#include "SaveLoadSystem.hxx"

#endif /* SAVELOADSYSTEM_H_ */
