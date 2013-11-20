#include <iostream>

#include <NBTField/NBTField.h>

#include "NBTPrettyPrinter.h"

int main(int argc, char **argv) {
    if (argc < 4)
    {
        std::cerr << "Usage: " << argv[0] << " nbtfile type tag [subtag1 [...]]" << std::endl;
        return 1;
    }

    NBT::File file(argv[1]);
    std::string type = argv[2];

    if (!file.Load())
    {
        std::cerr << "Error while loading file: " << file.GetLastErrorMessage() << std::endl;
    }
    else
    {
         // Get the tag from file, then next file.GetRoot or file.TakeRoot will return nullptr
        NBT::Tag* tag = file.GetRoot();

        int i = 3;
        for (; i < argc - 1; i++)
        {
            if (!tag)
            {
                std::cerr << "Error, tag not found" << std::endl;
                return 1;
            }
            NBT::TagCompound* compound = tag->GetTagAs<NBT::TagCompound>();
            tag = compound->GetTag(argv[i]);
        }
        if (!tag)
        {
            std::cerr << "Error, tag not found" << std::endl;
            return 1;
        }

        if (type == "byte")
        {
            NBT::TagByte* tagByte = tag->GetTagAs<NBT::TagByte>();
            if (tagByte)
                tagByte->SetValue(atol(argv[i]));
            else
            {
                std::cerr << "Error, Bad tag type" << std::endl;
                return 1;
            }
        }
        else if (type == "short")
        {
            NBT::TagShort* tagShort = tag->GetTagAs<NBT::TagShort>();
            if (tagShort)
                tagShort->SetValue(atol(argv[i]));
            else
            {
                std::cerr << "Error, Bad tag type" << std::endl;
                return 1;
            }
        }
        else if (type == "int")
        {
            NBT::TagInt* tagInt = tag->GetTagAs<NBT::TagInt>();
            if (tagInt)
                tagInt->SetValue(atoi(argv[i]));
            else
            {
                std::cerr << "Error, Bad tag type" << std::endl;
                return 1;
            }
        }
        else if (type == "long")
        {
            NBT::TagLong* tagLong = tag->GetTagAs<NBT::TagLong>();
            if (tagLong)
                tagLong->SetValue(atol(argv[i]));
            else
            {
                std::cerr << "Error, Bad tag type" << std::endl;
                return 1;
            }
        }
        else if (type == "float")
        {
            NBT::TagFloat* tagFloat = tag->GetTagAs<NBT::TagFloat>();
            if (tagFloat)
                tagFloat->SetValue(atof(argv[i]));
            else
            {
                std::cerr << "Error, Bad tag type" << std::endl;
                return 1;
            }
        }
        else if (type == "double")
        {
            NBT::TagDouble* tagDouble = tag->GetTagAs<NBT::TagDouble>();
            if (tagDouble)
                tagDouble->SetValue(atof(argv[i]));
            else
            {
                std::cerr << "Error, Bad tag type" << std::endl;
                return 1;
            }
        }
        if (file.Save())
        {
            std::cout << "Tag edited" << std::endl;
        }
    }
}
