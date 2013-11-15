#include <iostream>

#include <NbtField.h>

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
        NBT::TagCompound* compound = tag->GetTagAs<NBT::TagCompound>();
        if (compound)
        {
            for (auto itr : compound->GetTags())
            {
                std::cout << itr.second->GetName() << std::endl;
                NBT::TagCompound* compound2 = itr.second->GetTagAs<NBT::TagCompound>();
                if (compound2)
                {
                    for (auto itr2 : compound2->GetTags())
                    {
                        std::cout << "  " << itr2.second->GetName() << std::endl;
                    }
                }
            }
        }
    }
    file.Close();

}
