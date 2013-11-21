#include "NBTSearchItem.h"
#include "NBTPrettyPrinter.h"
#include <iostream>

namespace NBT
{

NBTSearchItem::NBTSearchItem(short searchId, short searchData)
    : inInventory(false)
    , foundId(false)
    , foundData(false)
    , searchId(searchId)
    , searchData(searchData)
    , foundItem(false)
{
}

NBTSearchItem::~NBTSearchItem()
{
}

void NBTSearchItem::Visit(TagEnd* /*t*/)
{
}

void NBTSearchItem::Visit(TagByte* /*t*/)
{
}

void NBTSearchItem::Visit(TagShort* t)
{
    if (inInventory)
    {
        if (t->GetName() == "id")
        {
            if (t->GetValue() == searchId)
            {
                std::cout << "FOUND" << std::endl;
                foundId = true;
            }
        }
        else if (t->GetName() == "Damage")
        {
            if (searchData == -1 || t->GetValue() == searchData)
            {
                foundData = true;
            }
        }

    }
}

void NBTSearchItem::Visit(TagInt* /*t*/)
{
}

void NBTSearchItem::Visit(TagLong* /*t*/)
{
}

void NBTSearchItem::Visit(TagFloat* /*t*/)
{
}

void NBTSearchItem::Visit(TagDouble* /*t*/)
{
}

void NBTSearchItem::Visit(TagByteArray* /*t*/)
{
}

void NBTSearchItem::Visit(TagString* /*t*/)
{
}

void NBTSearchItem::Visit(TagList* t)
{
    if (t->GetName() == "Inventory" || t->GetName() == "EnderItems")
    {
        inInventory = true;
        for (auto tagItr : t->GetTagList())
        {
            foundId = false;
            foundData = false;
            tagItr->Accept(*this);
            if (foundId && foundData)
            {
                foundItem = true;
                NBTPrettyPrinter pp;
                tagItr->Accept(pp);
            }
        }
        inInventory = false;
    }
    else
    {
        for (auto tagItr : t->GetTagList())
        {
            tagItr->Accept(*this);
        }

    }
}

void NBTSearchItem::Visit(TagCompound* t)
{
    for (auto tagItr : t->GetTags())
    {
        tagItr.second->Accept(*this);
    }
}

void NBTSearchItem::Visit(TagIntArray* /*t*/)
{
}

} /* namespace NBT */
