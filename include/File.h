#ifndef FILE_H_
#define FILE_H_

#include "SaveLoadSystem.h"

#define BUFFER_SIZE 2048

namespace NBT
{
class Tag;
class File : public SaveLoadSystem
{
public:
    File(const std::string& filename);
    virtual ~File();

    /**
     * Read all tag and define the `root` tag
     */
    bool Load() override;

    /**
     * Save all tag from `root` in file
     */
    void Save() override;

    /**
     * Close the file
     */
    void Close() override;
private:
    void readBuffer() throw (NbtException) override;
    void readDataToBuffer(char* data, int size) throw (NbtException) override;

    char readByte() throw (NbtException);
    short readShort() throw (NbtException);
    int readInt() throw (NbtException);
    long long readLong() throw (NbtException);
    float readFloat() throw (NbtException);
    double readDouble() throw (NbtException);
    void readString(std::string& string) throw (NbtException);

private:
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
    char buffer[BUFFER_SIZE];
    std::string filename;
    gzFile file;
    int bufferSize;
    int bufferPosition;
};

} /* namespace NBT */

#endif /* FILE_H_ */
