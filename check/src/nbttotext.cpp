#include <iostream>

#include <NBTField/NBTField.h>

#include "NBTPrettyPrinter.h"
#include "NBTPhpPrinter.h"

int main(int argc, char **argv) {
    if (argc < 2)
    {
        std::cerr << "Usage: " << argv[0] << " nbtfile" << std::endl;
        return 1;
    }
    bool printPhp = false;
    if (argc >= 3)
    {
        if (std::string(argv[2]) == "--php")
        {
            printPhp = true;
        }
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

        if (printPhp)
        {
            // Print tag in std::cout
            NBT::NBTPhpPrinter p;
            p.init();
            tag->Accept(p);
            p.end();
        }
        else
        {
            // Print tag in std::cout
            NBT::NBTPrettyPrinter p;
            tag->Accept(p);
        }
    }
}
