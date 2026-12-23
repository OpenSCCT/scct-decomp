// linker_load.cpp -- functions at file offsets 0x3dbd90 to 0x3dee10.

#include "object_globals.h"

// A member function at VA 0x10cdbd90 that passes a reference to its this pointer to the member at
// VA 0x10cd9e20 of the global object at VA 0x113120a8. guess: adds the object to a global list. The
// class, method and global names are invented; the addresses are the binary's.

class UnkType_10cdbd90
{
public:
    void Unk_10cdbd90();
};

// UnkType_10cdbd90::Unk_10cdbd90
void UnkType_10cdbd90::Unk_10cdbd90()
{
    GUnk_113120a8.Unk_10cd9e20(this);
}

// File offset 0x3dee10, VA 0x10cdee10: a constructor: it installs the vtable at 0x11132c88,
// constructs the member at 0x2c (constructor at 0x10d04700) and clears the words at 0x70 to 0x90
// and 0x98 to 0xa0. The class, member and slot names are invented; the offsets and the bytes are
// the binary's.

class UnkType_10cdee10_Member
{
public:
    UnkType_10cdee10_Member();

    unsigned char unk_0[0x44];
};

class UnkType_10cdee10
{
public:
    UnkType_10cdee10();
    virtual void VirtualSlot0();

    unsigned char unk_4[0x28];
    UnkType_10cdee10_Member unk_2c;
    int unk_70;
    int unk_74;
    int unk_78;
    int unk_7c;
    int unk_80;
    int unk_84;
    int unk_88;
    int unk_8c;
    int unk_90;
    int unk_94;
    int unk_98;
    int unk_9c;
    int unk_a0;
};

// UnkType_10cdee10::UnkType_10cdee10
UnkType_10cdee10::UnkType_10cdee10()
{
    unk_70 = 0;
    unk_74 = 0;
    unk_78 = 0;
    unk_7c = 0;
    unk_80 = 0;
    unk_84 = 0;
    unk_88 = 0;
    unk_8c = 0;
    unk_90 = 0;
    unk_98 = 0;
    unk_9c = 0;
    unk_a0 = 0;
}
