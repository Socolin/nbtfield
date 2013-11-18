#ifndef SAVELOADSYSTEM_H_
#define SAVELOADSYSTEM_H_

#include <zlib.h>
#include <string>

#include "NbtException.h"

#define BUFFER_SIZE 2048

namespace NBT
{

class Tag;
class TagEnd;
class TagByte;
class TagShort;
class TagInt;
class TagLong;
class TagFloat;
class TagDouble;
class TagByteArray;
class TagString;
class TagList;
class TagCompound;
class TagIntArray;

/**
 * Abstract class for managing loading and saving nbt data.
 * Source of data does not matter in this class, it just
 * implement how to read and store nbt data in memory.
 * So you can Save or Load nbt data, if you load data, result
 * will be set in `root` so you can get loaded nbt data here.
 * If you want save data, you must provide root tag first then
 * save.
 * Inherited classes will implement source and destination
 * of the nbt (like file or memory buffer).
 */
class SaveLoadSystem
{
public:
    SaveLoadSystem();
    SaveLoadSystem(Tag* root);
    virtual ~SaveLoadSystem();

    /**
     * Read all tag and define the `root` tag
     * @return true if no error occur
     */
    virtual bool Load() = 0;

    /**
     * Save all tag from `root`
     * @return true if no error occur, else you can can
     */
    virtual bool Save() = 0;

    /**
     * Get root pointer, be carefull, when this object will be destroy,
     * de root tag will be deleted to.
     * @return
     */
    Tag* GetRoot() const;

    /**
     * Define the root tag, it must be set before you save
     * data, or can be give at the constructor
     * @param tag the tag to save
     */
    void SetRoot(Tag* tag);

    /**
     * Get the root pointer, and set this to null so
     * when object will be destroy, the tag will not be delete.
     * @return the root tag
     */
    Tag* TakeRoot();

    /**
     * Set root = nullptr, then it will be not delete on object destruction
     */
    void ClearRoot();

    /**
     * If an error occur, you can call this method to get reason of the error.
     * @return an error message, or empty string if no error occur
     */
    std::string GetLastErrorMessage();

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

    std::string errorMessage;
private:
    Tag* root;
};

} /* namespace NBT */

#include "SaveLoadSystem.hxx"

#endif /* SAVELOADSYSTEM_H_ */
