// do_class.cpp -- functions at file offsets 0x49f130 to 0x49f9e0.

#include "quazal_globals.h"

// Thiscall method at VA 0x10d9f130. It returns a key built from the global at 0x1131b2ac
// (0x10d9d3c0) and this object's key at 0x4 (0x10d9d3a0). The class, method and parameter names are
// invented.

struct UnkType_10d9f130_Key
{
    UnkType_10d9f130_Key(int Value, UnkType_10d9f130_Key Other) : unk_0(0)
    {
        Unk_10d9d3c0(Value);
        Unk_10d9d3a0(Other);
    }

    UnkType_10d9f130_Key(const UnkType_10d9f130_Key& Other) : unk_0(Other.unk_0) {}
    void Unk_10d9d3c0(int Value);
    void Unk_10d9d3a0(UnkType_10d9f130_Key Other);

    int unk_0;
};

class UnkType_10d9f130
{
public:
    UnkType_10d9f130_Key Unk_10d9f130();

private:
    int unk_0;
    UnkType_10d9f130_Key unk_4;
};

// UnkType_10d9f130::Unk_10d9f130
UnkType_10d9f130_Key UnkType_10d9f130::Unk_10d9f130()
{
    UnkType_10d9f130_Key Key(GUnk_1131b2ac, unk_4);

    return Key;
}

// Thiscall method at VA 0x10d9f1d0. With no object at 0x00 it calls the function at 0x10d977f0 with
// the code 0xa0030004 and returns false. Otherwise it looks up an object by the top ten bits of the
// word at 0x2c of the object at 0x00 (function at 0x10d83ac0) and calls its sixteenth virtual
// method with the global at 0x1131b2ac; when that fails it reports the code 0xe003000c the same way
// and returns false, else true. The class and method names are invented.

class UnkType_10d9f1d0_Lookup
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

struct UnkType_10d9f1d0_Item
{
    unsigned char unk_0[0x2c];
    unsigned int unk_2c;
};

void Unk_10d977f0(int First, int Second, unsigned int Code, int Fourth);

UnkType_10d9f1d0_Lookup* Unk_10d83ac0(unsigned int Index);

class UnkType_10d9f1d0
{
public:
    bool Unk_10d9f1d0();

private:
    UnkType_10d9f1d0_Item* unk_0;
};

// UnkType_10d9f1d0::Unk_10d9f1d0
bool UnkType_10d9f1d0::Unk_10d9f1d0()
{
    if ( unk_0 == 0 )
    {
        Unk_10d977f0(0, 0, 0xa0030004, 0);
        return false;
    }
    if ( !Unk_10d83ac0(unk_0->unk_2c >> 22)->VirtualSlot15(GUnk_1131b2ac) )
    {
        Unk_10d977f0(0, 0, 0xe003000c, 0);
        return false;
    }
    return true;
}

// Thiscall at VA 0x10d9f5d0: returns the pointer at offset 0 when the boolean method at VA
// 0x10d9f1d0 on the same object returns true, else null. All names are invented.

class UnkType_10d9f5d0
{
public:
    bool Unk_10d9f1d0();
    void* Unk_10d9f5d0();

private:
    void* unk_00;
};

// UnkType_10d9f5d0::Unk_10d9f5d0
void* UnkType_10d9f5d0::Unk_10d9f5d0()
{
    if (!Unk_10d9f1d0()) {
        return 0;
    }
    return unk_00;
}

// Thiscall method at VA 0x10d9f850. It builds a key from the global at 0x1131b2ac (0x10d9d3c0) and
// this object's key at 0x4 (0x10d9d3a0), then a local reference from that key (constructor at
// 0x10d8ef70, destructor at 0x10d8edb0), and returns true when the reference is valid (0x10d9f1d0)
// and the method at 0x10d84880 of the referenced object returns true. The class, method and
// parameter names are invented.

struct UnkType_10d9f850_Key
{
    UnkType_10d9f850_Key(int Value, UnkType_10d9f850_Key Other) : unk_0(0)
    {
        Unk_10d9d3c0(Value);
        Unk_10d9d3a0(Other);
    }

    UnkType_10d9f850_Key(const UnkType_10d9f850_Key& Other) : unk_0(Other.unk_0) {}
    void Unk_10d9d3c0(int Value);
    void Unk_10d9d3a0(UnkType_10d9f850_Key Other);

    int unk_0;
};

class UnkType_10d9f850_Object
{
public:
    bool Unk_10d84880();
};

class UnkType_10d9f850_Ref
{
public:
    UnkType_10d9f850_Ref(UnkType_10d9f850_Key Key);
    ~UnkType_10d9f850_Ref();
    bool Unk_10d9f1d0();

    UnkType_10d9f850_Object* operator->()
    {
        return Unk_10d9f1d0() ? unk_0 : 0;
    }

private:
    UnkType_10d9f850_Object* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10d9f850
{
public:
    bool Unk_10d9f850();

private:
    int unk_0;
    UnkType_10d9f850_Key unk_4;
};

// UnkType_10d9f850::Unk_10d9f850
bool UnkType_10d9f850::Unk_10d9f850()
{
    UnkType_10d9f850_Key Key(GUnk_1131b2ac, unk_4);

    UnkType_10d9f850_Ref Ref(Key);

    if ( !Ref.Unk_10d9f1d0() )
    {
        return false;
    }
    if ( Ref->Unk_10d84880() )
    {
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10d9f9e0. It builds a key from the global at 0x1131b2ac (0x10d9d3c0) and
// this object's key at 0x4 (0x10d9d3a0), then a local reference from that key (constructor at
// 0x10d8ef70, destructor at 0x10d8edb0). When the reference is valid (0x10d9f1d0) it passes the
// given value and 0x3ffffe to the method at 0x10dd34d0 of the referenced object and returns true,
// else false. The class, method and parameter names are invented.

struct UnkType_10d9f9e0_Key
{
    UnkType_10d9f9e0_Key(int Value, UnkType_10d9f9e0_Key Other) : unk_0(0)
    {
        Unk_10d9d3c0(Value);
        Unk_10d9d3a0(Other);
    }

    UnkType_10d9f9e0_Key(const UnkType_10d9f9e0_Key& Other) : unk_0(Other.unk_0) {}
    void Unk_10d9d3c0(int Value);
    void Unk_10d9d3a0(UnkType_10d9f9e0_Key Other);

    int unk_0;
};

class UnkType_10d9f9e0_Object
{
public:
    void Unk_10dd34d0(int Value, int Mask);
};

class UnkType_10d9f9e0_Ref
{
public:
    UnkType_10d9f9e0_Ref(UnkType_10d9f9e0_Key Key);
    ~UnkType_10d9f9e0_Ref();
    bool Unk_10d9f1d0();

    UnkType_10d9f9e0_Object* operator->()
    {
        return Unk_10d9f1d0() ? unk_0 : 0;
    }

private:
    UnkType_10d9f9e0_Object* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10d9f9e0
{
public:
    bool Unk_10d9f9e0(int Value);

private:
    int unk_0;
    UnkType_10d9f9e0_Key unk_4;
};

// UnkType_10d9f9e0::Unk_10d9f9e0
bool UnkType_10d9f9e0::Unk_10d9f9e0(int Value)
{
    UnkType_10d9f9e0_Key Key(GUnk_1131b2ac, unk_4);

    UnkType_10d9f9e0_Ref Ref(Key);

    if ( !Ref.Unk_10d9f1d0() )
    {
        return false;
    }
    Ref->Unk_10dd34d0(Value, 0x3ffffe);
    return true;
}
