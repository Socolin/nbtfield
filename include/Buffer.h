#ifndef BUFFER_H_
#define BUFFER_H_

#include "SaveLoadSystem.h"

namespace NBT
{
/**
 * This class manage nbt data as compressed buffer format, like for chunk
 * storage in region file, or in network exchange between client/server
 * like items data.
 */
class Buffer : public SaveLoadSystem
{
public:
    /**
     * Initialize buffer for writing
     * @param root The tag to write in compressed buffer
     */
    Buffer(Tag* root);

    /**
     * Initialize buffer with a compressed buffer containing data in nbt format
     * @param compressedBuffer non null buffer, that containing nbt data
     * @param compressedLength size of compressed buffer
     */
    Buffer(uint8_t* compressedBuffer, unsigned int compressedLength);

    /**
     * Destructor, if root tag is not null, then it will be deleted
     * if you need to keep root tag, use TakeTag instead GetTag and
     * don't forget to free it when you no more need it.
     */
    virtual ~Buffer();

    /**
     * Read all tag and define the `root` tag
     * data are read from compressedBuffer given in constructor
     * this method will failed if compressedBuffer is null
     * @return true if loading success, then you can get result with GetRoot
     * or TakeRoot, false if an error occur.
     */
    bool Load() override;

    /**
     * Write into buffer the tags
     * @return true if save succeed, false if an error occur
     */
    bool Save() override;

    /**
     * Get compressed data in a buffer, the compressions is done with function
     * compress() from zlib.
     * @param outLen size of compressed buffer
     * @return compressed buffer or nullptr if an error occur
     */
    char* GetCompressedBuffer(uLongf& outLen);

    /**
     * Get nbt compressed as a buffer, the compressions is done in gzip mode
     * with zlib.
     * @param outLen size of compressed buffer
     * @return compressed buffer or nullptr if an error occur
     */
    char* GetCompressedBufferAsGzip(uLongf& outLen);

public:
    /**
     * Free static allocated memory temporally using for compressing and
     * uncompressing data, it might be call at the end of program to
     * avoid any leaks
     */
    static void FreeMemory();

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

    void writeNoEnoughSpace();
private:
    enum eMode
    {
        MODE_NONE,
        MODE_WRITING,
        MODE_READING,
    };
private:
    eMode mode;
    eMode lastMode;
    uint8_t *compressedBuffer;
    unsigned int compressedLength;
    char* buffer;
    int bufferSize;
    int bufferPosition;
private:
    // TODO use thread_local when clang will support that
    // (currently clang >= clang++3.3 , with g++-4.8's C++ runtime library)
    static __thread u_int8_t* preallocatedBuffer;
    static __thread size_t preallocatedBufferSize;

    static void allocateMoreMemory();
};

} /* namespace NBT */

#endif /* BUFFER_H_ */
