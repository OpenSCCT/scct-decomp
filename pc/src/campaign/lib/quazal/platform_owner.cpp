// platform_owner.cpp -- functions at file offsets 0x4c3310 to 0x4c3340.

#include "quazal_globals.h"

// File offset 0x4c3310, VA 0x10dc3310: it deletes the object at offset 0, if any, through its
// destructor at 0x10d963c0 and the operator delete at 0x10d87b90. The class, method and member
// names are invented; the offset and the bytes are the binary's.

class UnkType_10dc3310_Item
{
public:
    int unk_0;

    ~UnkType_10dc3310_Item();
};

class UnkType_10dc3310
{
public:
    UnkType_10dc3310_Item* unk_0;

    void Unk_10dc3310();
};

// UnkType_10dc3310::Unk_10dc3310
void UnkType_10dc3310::Unk_10dc3310()
{
    if ( unk_0 != 0 )
    {
        delete unk_0;
    }
}

// File offset 0x4c3340, VA 0x10dc3340: the constructor runs the base constructor at 0x10d982f0,
// calls the cdecl function at 0x10d90c50 and stores the new object in the global at 0x1131b278. The
// class, function and global names are invented; the offset and the bytes are the binary's.

class UnkType_10dc3340_Base
{
public:
    UnkType_10dc3340_Base();
};

void Unk_10d90c50();

class UnkType_10dc3340 : public UnkType_10dc3340_Base
{
public:
    UnkType_10dc3340();
};

// UnkType_10dc3340::UnkType_10dc3340
UnkType_10dc3340::UnkType_10dc3340()
{
    Unk_10d90c50();
    GUnk_1131b278 = this;
}
