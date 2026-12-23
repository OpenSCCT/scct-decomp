// root_do_ddl.cpp -- functions at file offsets 0x4a0970 to 0x4a0f70.

#include "quazal_globals.h"

// File offset 0x4a0970, VA 0x10da0970: it passes First and a copy of the 8-byte Second to the
// method at 0x10d83a90 of the same object. The class, structure, method and parameter names are
// invented; the offset and the bytes are the binary's.

struct UnkType_10da0970_Pair
{
    int unk_0;
    int unk_4;
};

class UnkType_10da0970
{
public:
    void Unk_10d83a90(int First, UnkType_10da0970_Pair Second);
    void Unk_10da0970(int First, const UnkType_10da0970_Pair& Second);
};

// UnkType_10da0970::Unk_10da0970
void UnkType_10da0970::Unk_10da0970(int First, const UnkType_10da0970_Pair& Second)
{
    Unk_10d83a90(First, Second);
}

// File offset 0x4a0d00, VA 0x10da0d00: the constructor runs the base constructor at 0x10da0670 with
// Value, installs the vtable at 0x1113e4c8 and stores at offsets 0x18, 0x1a and 0x1c the numbers
// the function at 0x10da4220 returns for the names "AddDuplicaLocation", "DeleteDuplica" and
// "RemoveFromCachedDuplicationSet". The class, function, member and parameter names are invented;
// the offset and the bytes are the binary's.

class UnkType_10da0d00_Name
{
public:
    int unk_0;

    UnkType_10da0d00_Name(const char* Text);
    UnkType_10da0d00_Name(const UnkType_10da0d00_Name& Other);
};

unsigned short Unk_10da4220(UnkType_10da0d00_Name Name);

class UnkType_10da0d00_Base
{
public:
    unsigned char unk_4[0x14];

    UnkType_10da0d00_Base(int Value);

    virtual void VirtualSlot0();
};

class UnkType_10da0d00 : public UnkType_10da0d00_Base
{
public:
    unsigned short unk_18;
    unsigned short unk_1a;
    unsigned short unk_1c;

    UnkType_10da0d00(int Value);

    virtual void VirtualSlot0();
};

// UnkType_10da0d00::UnkType_10da0d00
UnkType_10da0d00::UnkType_10da0d00(int Value)
    : UnkType_10da0d00_Base(Value)
{
    unk_18 = Unk_10da4220(UnkType_10da0d00_Name("AddDuplicaLocation"));
    unk_1a = Unk_10da4220(UnkType_10da0d00_Name("DeleteDuplica"));
    unk_1c = Unk_10da4220(UnkType_10da0d00_Name("RemoveFromCachedDuplicationSet"));
}

// File offset 0x4a0de0, VA 0x10da0de0: the constructor runs the base constructor at 0x10d84c50,
// installs the vtable at 0x1113e528 and builds the member at offset 0x2c with the constructor at
// 0x10d9d3c0 from the global at 0x1131b154. The class, member and global names are invented; the
// offset and the bytes are the binary's.

class UnkType_10da0de0_Base
{
public:
    unsigned char unk_4[0x28];

    UnkType_10da0de0_Base();

    virtual void VirtualSlot0();
};

class UnkType_10da0de0_Member
{
public:
    int unk_0;

    UnkType_10da0de0_Member(int Value);
};

class UnkType_10da0de0 : public UnkType_10da0de0_Base
{
public:
    UnkType_10da0de0_Member unk_2c;

    UnkType_10da0de0();

    virtual void VirtualSlot0();
};

// UnkType_10da0de0::UnkType_10da0de0
UnkType_10da0de0::UnkType_10da0de0()
    : unk_2c(GUnk_1131b154)
{
}

// File offset 0x4a0f40, VA 0x10da0f40: it passes its four arguments and 0 to the virtual method in
// slot 5 of the object at offset 0x20. The class, method, member and parameter names are invented;
// the offset and the bytes are the binary's.

class UnkType_10da0f40_Item
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int First, int Second, int Third, int Fourth, int Fifth);
};

class UnkType_10da0f40
{
public:
    unsigned char unk_0[0x20];
    UnkType_10da0f40_Item* unk_20;

    void Unk_10da0f40(int First, int Second, int Third, int Fourth);
};

// UnkType_10da0f40::Unk_10da0f40
void UnkType_10da0f40::Unk_10da0f40(int First, int Second, int Third, int Fourth)
{
    unk_20->VirtualSlot5(First, Second, Third, Fourth, 0);
}

// File offset 0x4a0f70, VA 0x10da0f70: it deletes the object at offset 0x20 through its virtual
// destructor and stores Item there. The class, method, member and parameter names are invented; the
// offset and the bytes are the binary's.

class UnkType_10da0f70_Item
{
public:
    virtual ~UnkType_10da0f70_Item();
};

class UnkType_10da0f70
{
public:
    unsigned char unk_0[0x20];
    UnkType_10da0f70_Item* unk_20;

    void Unk_10da0f70(UnkType_10da0f70_Item* Item);
};

// UnkType_10da0f70::Unk_10da0f70
void UnkType_10da0f70::Unk_10da0f70(UnkType_10da0f70_Item* Item)
{
    delete unk_20;
    unk_20 = Item;
}
