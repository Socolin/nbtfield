#include <iostream>

#include <NBTField/NBTField.h>

#include "NBTPrettyPrinter.h"

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        std::cerr << "Usage: " << argv[0] << " nbtfile" << std::endl;
        return 1;
    }

    for (int i = 0; i < 100000; i++)
    {
        NBT::File file(argv[1]);
        if (!file.Load())
            std::cerr << "Error while loading file: " << file.GetLastErrorMessage() << std::endl;

    }
    return 0;
}
