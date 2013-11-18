#ifndef SAVELOADSYSTEM_H_
#define SAVELOADSYSTEM_H_

#include <zlib.h>
#include <string>

#include "NBTException.h"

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
    void readNBTData() throw (NBTException);
    void writeNBTData() throw (NBTException);

private:
    Tag* readTag() throw (NBTException);
    inline Tag* readTagData(char type) throw (NBTException);

    virtual void readBuffer() throw (NBTException) = 0;
    virtual void readDataToBuffer(char* data, int size) throw (NBTException) = 0;

    virtual char readByte() throw (NBTException) = 0;
    virtual short readShort() throw (NBTException) = 0;
    virtual int readInt() throw (NBTException) = 0;
    virtual long long readLong() throw (NBTException) = 0;
    virtual float readFloat() throw (NBTException) = 0;
    virtual double readDouble() throw (NBTException) = 0;
    virtual void readString(std::string& string) throw (NBTException) = 0;

    Tag* readTagByte() throw (NBTException);
    Tag* readTagShort() throw (NBTException);
    Tag* readTagInt() throw (NBTException);
    Tag* readTagLong() throw (NBTException);
    Tag* readTagFloat() throw (NBTException);
    Tag* readTagDouble() throw (NBTException);
    Tag* readTagByteArray() throw (NBTException);
    Tag* readTagString() throw (NBTException);
    Tag* readTagList() throw (NBTException);
    Tag* readTagCompound() throw (NBTException);
    Tag* readTagIntArray() throw (NBTException);
private:
    inline void writeTag(Tag* tag) throw (NBTException);
    inline void writeTagData(Tag* tag) throw (NBTException);

    virtual void writeByte(char value) throw (NBTException) = 0;
    virtual void writeShort(short value) throw (NBTException) = 0;
    virtual void writeInt(int value) throw (NBTException) = 0;
    virtual void writeLong(long long value) throw (NBTException) = 0;
    virtual void writeFloat(float value) throw (NBTException) = 0;
    virtual void writeDouble(double value) throw (NBTException) = 0;
    virtual void writeString(const std::string& string) throw (NBTException) = 0;
    virtual void writeBuffer(const char* data, size_t size) throw (NBTException) = 0;

    void writeTag(TagEnd* tag) throw (NBTException);
    void writeTag(TagByte* tag) throw (NBTException);
    void writeTag(TagShort* tag) throw (NBTException);
    void writeTag(TagInt* tag) throw (NBTException);
    void writeTag(TagLong* tag) throw (NBTException);
    void writeTag(TagFloat* tag) throw (NBTException);
    void writeTag(TagDouble* tag) throw (NBTException);
    void writeTag(TagByteArray* tag) throw (NBTException);
    void writeTag(TagString* tag) throw (NBTException);
    void writeTag(TagList* tag) throw (NBTException);
    void writeTag(TagCompound* tag) throw (NBTException);
    void writeTag(TagIntArray* tag) throw (NBTException);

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
