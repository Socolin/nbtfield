#include "NBTPhpPrinter.h"

#include <iostream>


namespace NBT
{

NBTPhpPrinter::NBTPhpPrinter()
{
}

NBTPhpPrinter::~NBTPhpPrinter()
{
}

void NBTPhpPrinter::Visit(TagEnd* t)
{
}

void NBTPhpPrinter::Visit(TagByte* t)
{
    std::cout << "\"" << t->GetName() << "\" => \"" << int(t->GetValue()) << "\"," << std::endl;
}

void NBTPhpPrinter::Visit(TagShort* t)
{
    std::cout << "\"" << t->GetName() << "\" => \"" << t->GetValue() << "\"," << std::endl;
}

void NBTPhpPrinter::Visit(TagInt* t)
{
    std::cout << "\"" << t->GetName() << "\" => \"" << t->GetValue() << "\"," << std::endl;
}

void NBTPhpPrinter::Visit(TagLong* t)
{
    std::cout << "\"" << t->GetName() << "\" => \"" << t->GetValue() << "\"," << std::endl;
}

void NBTPhpPrinter::Visit(TagFloat* t)
{
    std::cout << "\"" << t->GetName() << "\" => \"" << t->GetValue() << "\"," << std::endl;
}

void NBTPhpPrinter::Visit(TagDouble* t)
{
    std::cout << "\"" << t->GetName() << "\" => \"" << t->GetValue() << "\"," << std::endl;
}

void NBTPhpPrinter::Visit(TagByteArray* t)
{
    std::cout << "\"" << t->GetName() << "\" => \"" << t->GetData() << "\"," << std::endl;
}

void NBTPhpPrinter::Visit(TagString* t)
{
    std::cout << "\"" << t->GetName() << "\" => \"" << t->GetValue() << "\"," << std::endl;
}

void NBTPhpPrinter::Visit(TagList* t)
{
    std::cout << "\"" << t->GetName() << "\" => ";
    std::cout << "[" << std::endl;
    for (auto tagItr : t->GetTagList())
    {
        tagItr->Accept(*this);
    }
    std::cout << "]," << std::endl;
}

void NBTPhpPrinter::Visit(TagCompound* t)
{
    std::cout << "\"" << t->GetName() << "\" =>";
    std::cout << "[" << std::endl;
    for (auto tagItr : t->GetTags())
    {
        tagItr.second->Accept(*this);
    }
    std::cout << "]," << std::endl;
}

void NBTPhpPrinter::init()
{
    std::cout << "<?php" << std::endl;
    std::cout << "$nbtdata = array(" << std::endl;
}

void NBTPhpPrinter::end()
{
    std::cout << "); ?>" << std::endl;
}

void NBTPhpPrinter::Visit(TagIntArray* t)
{
    std::cout << "\"" << t->GetName() << "\" => \"" << t->GetData() << std::endl;
}

} /* namespace NBT */
