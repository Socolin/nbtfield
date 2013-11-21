#include <dirent.h>
#include <iostream>

#include <NBTField/NBTField.h>

#include "NBTSearchItem.h"

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        return 1;
    }
    DIR *dir;
    struct dirent *ent;
    std::string dirpath(argv[1]);
    if ((dir = opendir(dirpath.c_str())) != nullptr)
    {
        while ((ent = readdir(dir)) != nullptr)
        {
            std::string filename(ent->d_name);
            if (filename.size() > 4 && filename.substr(filename.size() - 4, 4) == ".dat")
            {

                NBT::File file(dirpath + "/" + filename);

                if (!file.Load())
                {
                    std::cerr << "Error while loading file: " << file.GetFilename() << " " << file.GetLastErrorMessage()
                            << std::endl;
                } else
                {
                    // Get the tag from file, then next file.GetRoot or file.TakeRoot will return nullptr
                    NBT::Tag* tag = file.GetRoot();

                    // Print tag in std::cout
                    NBT::NBTSearchItem p(atoi(argv[2]), atoi(argv[3]));
                    tag->Accept(p);
                    if (p.isFoundItem())
                        std::cout << filename << std::endl;
                }
            }
        }
        closedir(dir);
    } else
    {
        perror("");
        return 1;
    }
    return 0;
}
