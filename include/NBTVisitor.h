#ifndef NBTVISITOR_H_
#define NBTVISITOR_H_

namespace NBT
{

class TagEnd;
class TagByte;
class TagShort;
class TagInt;
class TagLong;
class TagFloat;
class TagDouble;
class TagByteArray;
class TagString;
class TagList;
class TagCompound;
class TagIntArray;

/**
 * Interface that must implement all visitor to visit a nbt tag.
 * Cf: Design patern visitor
 */
class NBTVisitor
{
public:
    NBTVisitor();
    virtual ~NBTVisitor();

    virtual void Visit(TagEnd* t) = 0;
    virtual void Visit(TagByte* t) = 0;
    virtual void Visit(TagShort* t) = 0;
    virtual void Visit(TagInt* t) = 0;
    virtual void Visit(TagLong* t) = 0;
    virtual void Visit(TagFloat* t) = 0;
    virtual void Visit(TagDouble* t) = 0;
    virtual void Visit(TagByteArray* t) = 0;
    virtual void Visit(TagString* t) = 0;
    virtual void Visit(TagList* t) = 0;
    virtual void Visit(TagCompound* t) = 0;
    virtual void Visit(TagIntArray* t) = 0;
};

} /* namespace NBT */
#endif /* NBTVISITOR_H_ */
