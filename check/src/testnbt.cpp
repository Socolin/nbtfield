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
        std::cerr << "Error while loading file" << std::endl;
    }
    else
    {
        std::cout << "File loaded" << std::endl;
        NBT::Tag* tag = file.GetRoot();
        NBT::NBTPrettyPrinter p;
        tag->Accept(p);
    }
    file.Close();

}
