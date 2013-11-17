#include "NBTPrettyPrinter.h"

#include <iostream>


namespace NBT
{

/* Helper function to get a storage index in a stream */
int get_indent_index()
{
    /* std::ios_base::xalloc allocates indices for custom-storage locations. These indices are valid for all streams */
    static int index = std::ios_base::xalloc();
    return index;
}

std::ios_base& inc_ind(std::ios_base& stream)
{
    /* The iword(index) function gives a reference to the index-th custom storage location as a integer */
    stream.iword(get_indent_index())++;
    return stream;
}

std::ios_base& dec_ind(std::ios_base& stream)
{
    /* The iword(index) function gives a reference to the index-th custom storage location as a integer */
    stream.iword(get_indent_index())--;
    return stream;
}

template<class charT, class traits>
std::basic_ostream<charT, traits>& endl_ind(std::basic_ostream<charT, traits>& stream)
{
    int indent = stream.iword(get_indent_index());
    stream.put(stream.widen('\n'));
    while (indent)
    {
        stream << "    ";
        indent--;
    }
    stream.flush();
    return stream;
}

template<class charT, class traits>
std::basic_ostream<charT, traits>& ind(std::basic_ostream<charT, traits>& stream)
{
    int indent = stream.iword(get_indent_index());
    while (indent)
    {
        stream << "    ";
        indent--;
    }
    return stream;
}

NBTPrettyPrinter::NBTPrettyPrinter()
{
}

NBTPrettyPrinter::~NBTPrettyPrinter()
{
}

void NBTPrettyPrinter::Visit(TagEnd* t)
{
    std::cout << ind << "TagEnd \"" << t->GetName() << "\"" << std::endl;
}

void NBTPrettyPrinter::Visit(TagByte* t)
{
    std::cout << ind << "TagByte \"" << t->GetName() << "\" = " << int(t->GetValue()) << std::endl;
}

void NBTPrettyPrinter::Visit(TagShort* t)
{
    std::cout << ind << "TagShort \"" << t->GetName() << "\" = " << t->GetValue() << std::endl;
}

void NBTPrettyPrinter::Visit(TagInt* t)
{
    std::cout << ind << "TagInt \"" << t->GetName() << "\" = " << t->GetValue() << std::endl;
}

void NBTPrettyPrinter::Visit(TagLong* t)
{
    std::cout << ind << "TagLong \"" << t->GetName() << "\" = " << t->GetValue() << std::endl;
}

void NBTPrettyPrinter::Visit(TagFloat* t)
{
    std::cout << ind << "TagFloat \"" << t->GetName() << "\" = " << t->GetValue() << std::endl;
}

void NBTPrettyPrinter::Visit(TagDouble* t)
{
    std::cout << ind << "TagDouble \"" << t->GetName() << "\" = " << t->GetValue() << std::endl;
}

void NBTPrettyPrinter::Visit(TagByteArray* t)
{
    std::cout << ind << "TagByteArray \"" << t->GetName() << "\" size:" << t->GetSize() << "" << std::endl;
}

void NBTPrettyPrinter::Visit(TagString* t)
{
    std::cout << ind << "TagString \"" << t->GetName() << "\" = \"" << t->GetValue() << "\"" << std::endl;
}

void NBTPrettyPrinter::Visit(TagList* t)
{
    std::cout << ind << "TagList \"" << t->GetName() << "\"" << std::endl;
    std::cout << ind << "{" << inc_ind << std::endl;
    for (auto tagItr : t->GetTagList())
    {
        tagItr->Accept(*this);
    }
    std::cout << dec_ind << ind << "}" << std::endl;
}

void NBTPrettyPrinter::Visit(TagCompound* t)
{
    std::cout << ind << "TagCompound \"" << t->GetName() << "\"" << std::endl;
    std::cout << ind << "{" << inc_ind << std::endl;
    for (auto tagItr : t->GetTags())
    {
        tagItr.second->Accept(*this);
    }
    std::cout << dec_ind << ind << "}" << std::endl;
}

void NBTPrettyPrinter::Visit(TagIntArray* t)
{
    std::cout << ind << "TagIntArray \"" << t->GetName() << "\" size:" << t->GetSize() << "" << std::endl;
}

} /* namespace NBT */
