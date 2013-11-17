#include <iostream>

#include <NbtField.h>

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
        std::cout << "File loaded" << std::endl;
        NBT::Tag* tag = file.TakeRoot();
        NBT::NBTPrettyPrinter p;
        tag->Accept(p);

        NBT::File file2("tmp.dat");
        file2.SetRoot(tag);
        if (!file2.Save())
        {
            std::cerr << "Error while saving file: " << file2.GetLastErrorMessage() << std::endl;
        }
        else
        {
            std::cout << "File saved" << std::endl;
        }
    }

}
