#ifndef NBTJSONPRINTER_H_
#define NBTJSONPRINTER_H_

#include <NBTField/NBTField.h>

namespace NBT
{

class NBTPhpPrinter : public NBTVisitor
{
public:
    NBTPhpPrinter();
    virtual ~NBTPhpPrinter();

    void init();
    void end();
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
private:

};

} /* namespace NBT */

#endif /* NBTJSONPRINTER_H_ */
