#ifndef BUFFER_H_
#define BUFFER_H_

#include "SaveLoadSystem.h"

#define BASE_BUFFER_SIZE 32768

namespace NBT
{

class Buffer : public SaveLoadSystem
{
public:
    Buffer(uint8_t* compressedBuffer, unsigned int compressedLength);
    virtual ~Buffer();

    /**
     * Read all tag and define the `root` tag
     */
    bool Load() override;

    /**
     * Write into buffer the tags
     */
    bool Save() override;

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

    void writeByte(char value) throw (NbtException) override;
    void writeShort(short value) throw (NbtException) override;
    void writeInt(int value) throw (NbtException) override;
    void writeLong(long long value) throw (NbtException) override;
    void writeFloat(float value) throw (NbtException) override;
    void writeDouble(double value) throw (NbtException) override;
    void writeString(const std::string& string) throw (NbtException) override;
    void writeBuffer(const char* data, size_t size) throw (NbtException) override;
private:
    uint8_t *compressedBuffer;
    unsigned int compressedLength;
    char* buffer;
    int bufferSize;
    int bufferPosition;
};

} /* namespace NBT */

#endif /* BUFFER_H_ */
