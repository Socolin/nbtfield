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

    char readByte() throw (NbtException) override;
    short readShort() throw (NbtException) override;
    int readInt() throw (NbtException) override;
    long long readLong() throw (NbtException) override;
    float readFloat() throw (NbtException) override;
    double readDouble() throw (NbtException) override;
    void readString(std::string& string) throw (NbtException) override;

private:
    char buffer[BUFFER_SIZE];
    std::string filename;
    gzFile file;
    int bufferSize;
    int bufferPosition;
};

} /* namespace NBT */

#endif /* FILE_H_ */
