#include <iostream>

#include <NBTField/NBTField.h>

#include "NBTPrettyPrinter.h"

int main(int argc, char **argv) {
    if (argc < 2)
    {
        std::cerr << "Usage: " << argv[0] << " nbtfile" << std::endl;
        return 1;
    }

    NBT::File file(argv[1]);

    if (!file.Load())
    {
        std::cerr << "Error while loading file: " << file.GetLastErrorMessage() << std::endl;
    }
    else
    {
        std::cout << "File loaded: " << file.GetFilename() << std::endl;

        // Get the tag from file, then next file.GetRoot or file.TakeRoot will return nullptr
        NBT::Tag* tag = file.TakeRoot();

        // Print tag in std::cout
        NBT::NBTPrettyPrinter p;
        tag->Accept(p);

        // Save data in a new file
        NBT::File file2("tmp.dat");
        file2.SetRoot(tag);
        if (!file2.Save())
            std::cerr << "Error while saving file: " << file2.GetLastErrorMessage() << std::endl;
        else
            std::cout << "File saved: "  << file2.GetFilename() << std::endl;

        // Example of use of clone
        NBT::Tag* copy = tag->Clone();

        // Self management of tag memory, if we don't want that destructor of File delete tag.
        NBT::File filecopy("save.dat", copy);
        if (!filecopy.Save())
            std::cerr << "Error while saving file: " << file2.GetLastErrorMessage() << std::endl;
        else
            std::cout << "File saved: " << filecopy.GetFilename() << std::endl;
        filecopy.ClearRoot();
        delete copy;

        // Let the destructor of File delete tag.
        NBT::File filecopy2("save2.dat", tag->Clone());
        if (!filecopy2.Save())
            std::cerr << "Error while saving file: " << file2.GetLastErrorMessage() << std::endl;
        else
            std::cout << "File saved: "  << filecopy2.GetFilename() << std::endl;

        NBT::Tag* tagbuf = filecopy2.TakeRoot();
        NBT::Buffer buffer(tagbuf);
        buffer.Save();
        uLongf size;
        char* buf = buffer.GetCompressedBuffer(size);

        NBT::Buffer buffer2((uint8_t*)buf, (int)size);
        buffer2.Load();
        NBT::Tag* tagbuf2 = buffer2.GetRoot();
        tagbuf2->Accept(p);
    }

}
