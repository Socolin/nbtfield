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
         // Get the tag from file, then next file.GetRoot or file.TakeRoot will return nullptr
        NBT::Tag* tag = file.GetRoot();

        // Print tag in std::cout
        NBT::NBTPrettyPrinter p;
        tag->Accept(p);
    }
}
