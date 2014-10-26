#include <iostream>

#include <NBTField/NBTField.h>

#include "NBTPrettyPrinter.h"

int main(int argc, char **argv) {
    if (argc < 4)
    {
        std::cerr << "Usage: " << argv[0] << " nbtfile type tag [subtag1 [...]] value" << std::endl;
        return 1;
    }
    int i = 1;
    bool list = false;
    if (std::string(argv[i]) == "--list")
    {
        list = true;
        i++;
    }

    NBT::File file(argv[i++]);
    std::string type = argv[i++];

    if (!file.Load())
    {
        std::cerr << "Error while loading file: " << file.GetLastErrorMessage() << std::endl;
    }
    else
    {
         // Get the tag from file, then next file.GetRoot or file.TakeRoot will return nullptr
        NBT::Tag* tag = file.GetRoot();
        NBT::Tag* oldtag = tag;

        for (; i < argc - 1; i++)
        {
            if (!tag)
            {
                if (i == argc - 2 && oldtag) {
                    if (oldtag->GetType() == NBT::TagType::TAG_COMPOUND) {
                        if (type == "byte")
                         {
                            tag = new NBT::TagByte(argv[i], 0);
                         }
                         else if (type == "short")
                         {
                             tag = new NBT::TagShort(argv[i], 0);
                         }
                         else if (type == "int")
                         {
                             tag = new NBT::TagInt(argv[i], 0);
                         }
                         else if (type == "long")
                         {
                             tag = new NBT::TagLong(argv[i], 0);
                         }
                         else if (type == "float")
                         {
                             tag = new NBT::TagFloat(argv[i], 0);
                         }
                         else if (type == "double")
                         {
                             tag = new NBT::TagDouble(argv[i], 0);
                         }
                         else if (type == "string")
                         {
                             tag = new NBT::TagString(argv[i], 0);
                         } else {
                             return 1;
                         }
                        NBT::TagCompound* parent = oldtag->GetTagAs<NBT::TagCompound>();
                        parent->AddTag(tag);
                    }
                } else {
                    std::cerr << "Error, tag not found" << std::endl;
                    return 1;
                }
            } else {
                oldtag = tag;
                NBT::TagCompound* compound = tag->GetTagAs<NBT::TagCompound>();
                tag = compound->GetTag(argv[i]);
            }
        }
        if (list)
        {
            NBT::TagCompound* compound = tag->GetTagAs<NBT::TagCompound>();
            if (compound)
            {
                tag = compound->GetTag(argv[i]);
                if (compound)
                {
                    compound = tag->GetTagAs<NBT::TagCompound>();
                    for (auto compoundItr : compound->GetTags())
                    {
                        std::cout << compoundItr.first << std::endl;
                    }
                }
            }
            return 0;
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
        else if (type == "string")
        {
            NBT::TagString* tagString = tag->GetTagAs<NBT::TagString>();
            if (tagString)
                tagString->SetValue(argv[i]);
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
