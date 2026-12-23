// object_selectors.cpp -- functions at file offsets 0x487f80 to 0x488ad0.

#include "quazal_globals.h"

// Constructor at VA 0x10d87f80 of a polymorphic class whose vtable is at VA 0x1113cb38; runs the
// base constructor at VA 0x10dbd740 and stores its int argument at offset 8. All names are
// invented.

class UnkType_10dbd740
{
public:
    UnkType_10dbd740();
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10d87f80 : public UnkType_10dbd740
{
public:
    UnkType_10d87f80(int Value);
    virtual void VirtualSlot0();

private:
    int unk_08;
};

// UnkType_10d87f80::UnkType_10d87f80
UnkType_10d87f80::UnkType_10d87f80(int Value) : unk_08(Value)
{
}

// Thiscall method at VA 0x10d88810. With no object at 0x00 it calls the function at 0x10d977f0 with
// the code 0xa0030004 and returns false. Otherwise it looks up an object by the top ten bits of the
// word at 0x2c of the object at 0x00 (function at 0x10d83ac0) and calls its sixteenth virtual
// method with the global at 0x1131b154; when that fails it reports the code 0xe003000c the same way
// and returns false, else true. The class and method names are invented.

class UnkType_10d88810_Lookup
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual bool VirtualSlot15(int Value);
};

struct UnkType_10d88810_Item
{
    unsigned char unk_0[0x2c];
    unsigned int unk_2c;
};

void Unk_10d977f0(int First, int Second, unsigned int Code, int Fourth);

UnkType_10d88810_Lookup* Unk_10d83ac0(unsigned int Index);

class UnkType_10d88810
{
public:
    bool Unk_10d88810();

private:
    UnkType_10d88810_Item* unk_0;
};

// UnkType_10d88810::Unk_10d88810
bool UnkType_10d88810::Unk_10d88810()
{
    if ( unk_0 == 0 )
    {
        Unk_10d977f0(0, 0, 0xa0030004, 0);
        return false;
    }
    if ( !Unk_10d83ac0(unk_0->unk_2c >> 22)->VirtualSlot15(GUnk_1131b154) )
    {
        Unk_10d977f0(0, 0, 0xe003000c, 0);
        return false;
    }
    return true;
}

// Thiscall at VA 0x10d889f0: returns the pointer at offset 0 when the boolean method at VA
// 0x10d88810 on the same object returns true, else null. All names are invented.

class UnkType_10d889f0
{
public:
    bool Unk_10d88810();
    void* Unk_10d889f0();

private:
    void* unk_00;
};

// UnkType_10d889f0::Unk_10d889f0
void* UnkType_10d889f0::Unk_10d889f0()
{
    if (!Unk_10d88810()) {
        return 0;
    }
    return unk_00;
}

// Thiscall method at VA 0x10d88a10 that does not use this. It builds a local reference from the
// 4-byte key it is given by value (constructor at 0x10d8ef70, destructor at 0x10d8edb0); when the
// reference is valid (0x10d88810) it returns the result of the method at 0x10d844e0 of the
// referenced object, else false. The class, method and parameter names are invented.

struct UnkType_10d88a10_Key
{
    UnkType_10d88a10_Key(const UnkType_10d88a10_Key& Other) : unk_0(Other.unk_0) {}

    int unk_0;
};

class UnkType_10d88a10_Object
{
public:
    bool Unk_10d844e0();
};

class UnkType_10d88a10_Ref
{
public:
    UnkType_10d88a10_Ref(UnkType_10d88a10_Key Key);
    ~UnkType_10d88a10_Ref();
    bool Unk_10d88810();

    UnkType_10d88a10_Object* operator->()
    {
        return Unk_10d88810() ? unk_0 : 0;
    }

private:
    UnkType_10d88a10_Object* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10d88a10
{
public:
    bool Unk_10d88a10(UnkType_10d88a10_Key Key);
};

// UnkType_10d88a10::Unk_10d88a10
bool UnkType_10d88a10::Unk_10d88a10(UnkType_10d88a10_Key Key)
{
    UnkType_10d88a10_Ref Ref(Key);

    if ( !Ref.Unk_10d88810() )
    {
        return false;
    }
    return Ref->Unk_10d844e0();
}

// Thiscall method at VA 0x10d88a70 that does not use this. It builds a local reference from the
// 4-byte key it is given by value (constructor at 0x10d8ef70, destructor at 0x10d8edb0); when the
// reference is valid (0x10d88810) it returns the result of the method at 0x10d84880 of the
// referenced object, else false. The class, method and parameter names are invented.

struct UnkType_10d88a70_Key
{
    UnkType_10d88a70_Key(const UnkType_10d88a70_Key& Other) : unk_0(Other.unk_0) {}

    int unk_0;
};

class UnkType_10d88a70_Object
{
public:
    bool Unk_10d84880();
};

class UnkType_10d88a70_Ref
{
public:
    UnkType_10d88a70_Ref(UnkType_10d88a70_Key Key);
    ~UnkType_10d88a70_Ref();
    bool Unk_10d88810();

    UnkType_10d88a70_Object* operator->()
    {
        return Unk_10d88810() ? unk_0 : 0;
    }

private:
    UnkType_10d88a70_Object* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10d88a70
{
public:
    bool Unk_10d88a70(UnkType_10d88a70_Key Key);
};

// UnkType_10d88a70::Unk_10d88a70
bool UnkType_10d88a70::Unk_10d88a70(UnkType_10d88a70_Key Key)
{
    UnkType_10d88a70_Ref Ref(Key);

    if ( !Ref.Unk_10d88810() )
    {
        return false;
    }
    return Ref->Unk_10d84880();
}

// Thiscall method at VA 0x10d88ad0. It builds a local reference from the 4-byte key it is given by
// value (constructor at 0x10d8ef70, destructor at 0x10d8edb0) and returns false when the reference
// is not valid (0x10d88810). Otherwise it returns the result of the method at 0x10d83dc0 of the
// referenced object, inverted unless its flag at 0x8 is set. The class, method and parameter names
// are invented.

struct UnkType_10d88ad0_Key
{
    UnkType_10d88ad0_Key(const UnkType_10d88ad0_Key& Other) : unk_0(Other.unk_0) {}

    int unk_0;
};

class UnkType_10d88ad0_Object
{
public:
    bool Unk_10d83dc0();
};

class UnkType_10d88ad0_Ref
{
public:
    UnkType_10d88ad0_Ref(UnkType_10d88ad0_Key Key);
    ~UnkType_10d88ad0_Ref();
    bool Unk_10d88810();

    UnkType_10d88ad0_Object* operator->()
    {
        return Unk_10d88810() ? unk_0 : 0;
    }

private:
    UnkType_10d88ad0_Object* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10d88ad0
{
public:
    bool Unk_10d88ad0(UnkType_10d88ad0_Key Key);

private:
    unsigned char unk_0[0x8];
    bool unk_8;
};

// UnkType_10d88ad0::Unk_10d88ad0
bool UnkType_10d88ad0::Unk_10d88ad0(UnkType_10d88ad0_Key Key)
{
    UnkType_10d88ad0_Ref Ref(Key);

    if ( !Ref.Unk_10d88810() )
    {
        return false;
    }
    if ( unk_8 )
    {
        return Ref->Unk_10d83dc0();
    }
    return !Ref->Unk_10d83dc0();
}
