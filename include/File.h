#ifndef FILE_H_
#define FILE_H_

#include <zlib.h>
#include <string>

#include "NbtException.h"

#define BUFFER_SIZE 2048

namespace NBT
{
class Tag;
class File
{
public:
    File(const std::string& filename);
    virtual ~File();

    /**
     * Read all tag and define the `root` tag
     */
    bool Load();

    /**
     * Save all tag from `root` in file
     */
    void Save();

    /**
     * Close the file
     */
    void Close();

    Tag* GetRoot() const;

    void SetRoot(Tag* tag);
private:
    Tag* readTag() throw (NbtException);
    Tag* readTagData(char type) throw (NbtException);
    void readNbtData() throw (NbtException);
    void readBuffer() throw (NbtException);

    char readByte() throw (NbtException);
    short readShort() throw (NbtException);
    int readInt() throw (NbtException);
    long long readLong() throw (NbtException);
    float readFloat() throw (NbtException);
    double readDouble() throw (NbtException);
    void readString(std::string& string) throw (NbtException);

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
    Tag* root;
};

} /* namespace NBT */

#include "File.hxx"

#endif /* FILE_H_ */
