#ifndef FILE_H_
#define FILE_H_

#include "SaveLoadSystem.h"

#define FILE_BUFFER_SIZE 2048

namespace NBT
{
class Tag;
/**
 * This class manage nbt data as compressed file format, like for player data,
 * world data, generally all *.dat.
 * This does not handle region file, (*.mca)
 */
class File : public SaveLoadSystem
{
public:
    /**
     * Initialize with name of file to read or write
     * @param filename path to file to read or write
     */
    File(const std::string& filename);

    /**
     * Initialize with name of file to read or write
     * @param filename path to file to read or write
     * @param root tag
     */
    File(const std::string& filename, Tag* root);

    /**
     * Destructor, if root tag is not null, then it will be deleted
     * if you need to keep root tag, use TakeTag instead GetTag and
     * don't forget to free it when you no more need it.
     */
    virtual ~File();

    /**
     * Read all tag and define the `root` tag
     */
    bool Load() override;

    /**
     * Save all tag from `root` in file
     */
    bool Save() override;

    /**
     * Get filename where read and write data
     * @return the filename
     */
    const std::string& GetFilename();

protected:
    void readBuffer() throw (NBTException) override;
    void readDataToBuffer(char* data, int size) throw (NBTException) override;

    char readByte() throw (NBTException) override;
    short readShort() throw (NBTException) override;
    int readInt() throw (NBTException) override;
    long long readLong() throw (NBTException) override;
    float readFloat() throw (NBTException) override;
    double readDouble() throw (NBTException) override;
    void readString(std::string& string) throw (NBTException) override;

    void writeByte(char value) throw (NBTException) override;
    void writeShort(short value) throw (NBTException) override;
    void writeInt(int value) throw (NBTException) override;
    void writeLong(long long value) throw (NBTException) override;
    void writeFloat(float value) throw (NBTException) override;
    void writeDouble(double value) throw (NBTException) override;
    void writeString(const std::string& string) throw (NBTException) override;
    void writeBuffer(const char* data, size_t size) throw (NBTException) override;
private:
    /**
     * Close the file
     */
    void close();

    void writeFlush() throw (NBTException);
private:
    enum eMode
    {
        MODE_NONE,
        MODE_WRITING,
        MODE_READING,
    };
private:
    eMode mode;
    std::string filename;
    gzFile file;
    int bufferSize;
    int bufferPosition;
    char buffer[FILE_BUFFER_SIZE];
};

} /* namespace NBT */

#endif /* FILE_H_ */
