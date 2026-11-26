// campaign_leaf_275770.cpp -- destructor at VA 0x10b75770 of a class with three base subobjects
// (vtables at VA 0x110e7480, 0x110e7468 and 0x110e745c): when the byte at 0x3c is set, calls the
// method at VA 0x10b65820 and virtual slot 14 (vtable offset 0x38) of the object the global at VA
// 0x1122e72c points to; then drops the count at VA 0x1122e730 and, when it reaches zero, deletes
// that object and clears the pointer; the first base class's destructor at VA 0x10b65af0 runs last.
// The class, member and method names are invented; the offsets, the slot and the addresses are the
// binary's.

#include "campaign_global_1122e72c.h"
#include "campaign_global_1122e730.h"

class UnkType_10b75770_Base
{
public:
    virtual ~UnkType_10b75770_Base();

    void Unk_10b65820();

private:
    int unk_04;
};

class UnkType_10b75770_Second
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b75770_Third
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10b75770 : public UnkType_10b75770_Base, public UnkType_10b75770_Second,
                         public UnkType_10b75770_Third
{
public:
    virtual ~UnkType_10b75770();

private:
    unsigned char unk_14[0x3c - 0x14];
    unsigned char unk_3c;
};

// UnkType_10b75770::~UnkType_10b75770
UnkType_10b75770::~UnkType_10b75770()
{
    if ( unk_3c )
    {
        Unk_10b65820();
        GUnk_1122e72c->VirtualSlot14();
    }
    if ( --GUnk_1122e730 == 0 && GUnk_1122e72c )
    {
        delete GUnk_1122e72c;
        GUnk_1122e72c = 0;
    }
}
