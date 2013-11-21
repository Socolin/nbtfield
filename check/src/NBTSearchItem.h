#ifndef NBTSEARCHITEM_H_
#define NBTSEARCHITEM_H_

#include <NBTField/NBTField.h>

namespace NBT
{

class NBTSearchItem : public NBTVisitor
{
public:
    NBTSearchItem(short searchId, short searchData);
    virtual ~NBTSearchItem();

    virtual void Visit(TagEnd* t) override;
    virtual void Visit(TagByte* t) override;
    virtual void Visit(TagShort* t) override;
    virtual void Visit(TagInt* t) override;
    virtual void Visit(TagLong* t) override;
    virtual void Visit(TagFloat* t) override;
    virtual void Visit(TagDouble* t) override;
    virtual void Visit(TagByteArray* t) override;
    virtual void Visit(TagString* t) override;
    virtual void Visit(TagList* t) override;
    virtual void Visit(TagCompound* t) override;
    virtual void Visit(TagIntArray* t) override;

    bool isFoundItem() const
    {
        return foundItem;
    }

private:
    bool inInventory;
    bool foundId;
    bool foundData;
    short searchId;
    short searchData;
    bool foundItem;
};

} /* namespace NBT */

#endif /* NBTSEARCHITEM_H_ */
