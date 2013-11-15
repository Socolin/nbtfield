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
        stream.put(stream.widen('\t'));
        indent--;
    }
    stream.flush();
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
    std::cout << "TagEnd \"" << t->GetName() << "\"" << endl_ind;
}

void NBTPrettyPrinter::Visit(TagByte* t)
{
    std::cout << "TagByte \"" << t->GetName() << "\" = " << int(t->GetValue()) << endl_ind;
}

void NBTPrettyPrinter::Visit(TagShort* t)
{
    std::cout << "TagShort \"" << t->GetName() << "\" = " << t->GetValue() << endl_ind;
}

void NBTPrettyPrinter::Visit(TagInt* t)
{
    std::cout << "TagInt \"" << t->GetName() << "\" = " << t->GetValue() << endl_ind;
}

void NBTPrettyPrinter::Visit(TagLong* t)
{
    std::cout << "TagLong \"" << t->GetName() << "\" = " << t->GetValue() << endl_ind;
}

void NBTPrettyPrinter::Visit(TagFloat* t)
{
    std::cout << "TagFloat \"" << t->GetName() << "\" = " << t->GetValue() << endl_ind;
}

void NBTPrettyPrinter::Visit(TagDouble* t)
{
    std::cout << "TagDouble \"" << t->GetName() << "\" = " << t->GetValue() << endl_ind;
}

void NBTPrettyPrinter::Visit(TagByteArray* t)
{
    std::cout << "TagByteArray \"" << t->GetName() << "\" size:" << t->GetSize() << "" << endl_ind;
}

void NBTPrettyPrinter::Visit(TagString* t)
{
    std::cout << "TagString \"" << t->GetName() << "\" = \"" << t->GetValue() << "\"" << endl_ind;
}

void NBTPrettyPrinter::Visit(TagList* t)
{
    std::cout << "TagList \"" << t->GetName() << "\"" << endl_ind;
    std::cout << "{" << inc_ind << endl_ind;
    for (auto tagItr : t->GetTagList())
    {
        tagItr->Accept(*this);
    }
    std::cout << dec_ind << endl_ind;
    std::cout << "}" << endl_ind;
}

void NBTPrettyPrinter::Visit(TagCompound* t)
{
    std::cout << "TagCompound \"" << t->GetName() << "\"" << endl_ind;
    std::cout << "{" << inc_ind << endl_ind;
    for (auto tagItr : t->GetTags())
    {
        tagItr.second->Accept(*this);
    }
    std::cout << dec_ind << endl_ind;
    std::cout << "}" << endl_ind;
}

void NBTPrettyPrinter::Visit(TagIntArray* t)
{
    std::cout << "TagIntArray \"" << t->GetName() << "\" size:" << t->GetSize() << "" << endl_ind;
}

} /* namespace NBT */
