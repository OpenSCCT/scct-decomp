// session.cpp -- functions at file offsets 0x4801b0 to 0x482420.

#include "quazal_globals.h"
#include "session_parts.h"

// Thiscall at VA 0x10d801b0: passes its four-byte by-value argument to the method at VA 0x10d8ef70
// on the same object, and returns the object. All names are invented.

class UnkType_10d801b0_Param
{
public:
    UnkType_10d801b0_Param(const UnkType_10d801b0_Param& Other) : unk_00(Other.unk_00) {}

private:
    int unk_00;
};

class UnkType_10d801b0
{
public:
    void Unk_10d8ef70(UnkType_10d801b0_Param Value);
    UnkType_10d801b0& Unk_10d801b0(UnkType_10d801b0_Param Value);
};

// UnkType_10d801b0::Unk_10d801b0
UnkType_10d801b0& UnkType_10d801b0::Unk_10d801b0(UnkType_10d801b0_Param Value)
{
    Unk_10d8ef70(Value);
    return *this;
}

// Thiscall method at VA 0x10d801e0. With no object at 0x00 it calls the function at 0x10d977f0 with
// the code 0xa0030004 and returns false. Otherwise it looks up an object by the top ten bits of the
// word at 0x2c of the object at 0x00 (function at 0x10d83ac0) and calls its sixteenth virtual
// method with the global at 0x1131b194; when that fails it reports the code 0xe003000c the same way
// and returns false, else true. The class and method names are invented.

class UnkType_10d801e0_Lookup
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

struct UnkType_10d801e0_Item
{
    unsigned char unk_0[0x2c];
    unsigned int unk_2c;
};

void Unk_10d977f0(int First, int Second, unsigned int Code, int Fourth);

UnkType_10d801e0_Lookup* Unk_10d83ac0(unsigned int Index);

class UnkType_10d801e0
{
public:
    bool Unk_10d801e0();

private:
    UnkType_10d801e0_Item* unk_0;
};

// UnkType_10d801e0::Unk_10d801e0
bool UnkType_10d801e0::Unk_10d801e0()
{
    if ( unk_0 == 0 )
    {
        Unk_10d977f0(0, 0, 0xa0030004, 0);
        return false;
    }
    if ( !Unk_10d83ac0(unk_0->unk_2c >> 22)->VirtualSlot15(GUnk_1131b194) )
    {
        Unk_10d977f0(0, 0, 0xe003000c, 0);
        return false;
    }
    return true;
}

// Thiscall at VA 0x10d80240: passes its four-byte by-value argument to the method at VA 0x10d8ef70
// on the same object, and returns the object. All names are invented.

class UnkType_10d80240_Param
{
public:
    UnkType_10d80240_Param(const UnkType_10d80240_Param& Other) : unk_00(Other.unk_00) {}

private:
    int unk_00;
};

class UnkType_10d80240
{
public:
    void Unk_10d8ef70(UnkType_10d80240_Param Value);
    UnkType_10d80240& Unk_10d80240(UnkType_10d80240_Param Value);
};

// UnkType_10d80240::Unk_10d80240
UnkType_10d80240& UnkType_10d80240::Unk_10d80240(UnkType_10d80240_Param Value)
{
    Unk_10d8ef70(Value);
    return *this;
}

// Thiscall at VA 0x10d80b20: returns the pointer at offset 0 when the boolean method at VA
// 0x10d801e0 on the same object returns true, else null. All names are invented.

class UnkType_10d80b20
{
public:
    bool Unk_10d801e0();
    void* Unk_10d80b20();

private:
    void* unk_00;
};

// UnkType_10d80b20::Unk_10d80b20
void* UnkType_10d80b20::Unk_10d80b20()
{
    if (!Unk_10d801e0()) {
        return 0;
    }
    return unk_00;
}

// Thiscall at VA 0x10d80b40: returns the pointer at offset 0 when the boolean method at VA
// 0x10d801e0 on the same object returns true, else null. All names are invented.

class UnkType_10d80b40
{
public:
    bool Unk_10d801e0();
    void* Unk_10d80b40();

private:
    void* unk_00;
};

// UnkType_10d80b40::Unk_10d80b40
void* UnkType_10d80b40::Unk_10d80b40()
{
    if (!Unk_10d801e0()) {
        return 0;
    }
    return unk_00;
}

// Thiscall at VA 0x10d80bb0: returns the pointer at offset 0 when the boolean method at VA
// 0x10d80480 on the same object returns true, else null. All names are invented.

class UnkType_10d80bb0
{
public:
    bool Unk_10d80480();
    void* Unk_10d80bb0();

private:
    void* unk_00;
};

// UnkType_10d80bb0::Unk_10d80bb0
void* UnkType_10d80bb0::Unk_10d80bb0()
{
    if (!Unk_10d80480()) {
        return 0;
    }
    return unk_00;
}

// Function at VA 0x10d81080. It builds a local reference from the key at 0x1131b1a0 (constructor at
// 0x10d8ef70, destructor at 0x10d8edb0) and returns the referenced object when the reference is
// valid (0x10d801e0), else null. The class and function names are invented.

class UnkType_10d81080_Object;

class UnkType_10d81080_Ref
{
public:
    UnkType_10d81080_Ref(UnkType_1131b1a0 Key);
    ~UnkType_10d81080_Ref();
    bool Unk_10d801e0();

    UnkType_10d81080_Object* operator->()
    {
        return Unk_10d801e0() ? unk_0 : 0;
    }

private:
    UnkType_10d81080_Object* unk_0;
    int unk_4;
    int unk_8;
};

// Unk_10d81080
UnkType_10d81080_Object* Unk_10d81080()
{
    UnkType_10d81080_Ref Ref(GUnk_1131b1a0);

    return Ref.operator->();
}

// Function at VA 0x10d810c0. It builds a local reference from the key at 0x1131b1a0 (constructor at
// 0x10d8ef70, destructor at 0x10d8edb0) and returns 0 when the reference is not valid (0x10d801e0),
// 1 when the method at 0x10d844e0 of the referenced object returns true, else 2. The class and
// function names are invented.

class UnkType_10d810c0_Object
{
public:
    bool Unk_10d844e0();
};

class UnkType_10d810c0_Ref
{
public:
    UnkType_10d810c0_Ref(UnkType_1131b1a0 Key);
    ~UnkType_10d810c0_Ref();
    bool Unk_10d801e0();

    UnkType_10d810c0_Object* operator->()
    {
        return Unk_10d801e0() ? unk_0 : 0;
    }

private:
    UnkType_10d810c0_Object* unk_0;
    int unk_4;
    int unk_8;
};

// Unk_10d810c0
unsigned char Unk_10d810c0()
{
    UnkType_10d810c0_Ref Ref(GUnk_1131b1a0);

    if ( !Ref.Unk_10d801e0() )
    {
        return 0;
    }
    if ( Ref->Unk_10d844e0() )
    {
        return 1;
    }
    return 2;
}

// Destructor at VA 0x10d81cb0. It calls the method at 0x10d8ed80 of its reference at 0xb54 when
// that holds an object, then destroys its list at 0xb60 (whose buffer goes back to the allocator
// with tag 7) and the reference (0x10d8edb0). The inline destructor of its middle base follows,
// destroying the parts at 0xb50, 0xb4c (0x10d9d570), 0xa44 (0x10db4810) and 0x44 (0x10db4c90),
// before the base destructor at 0x10da2740. The class and member names are invented.

void* Unk_10d8b460();

void Unk_10d8b550(void* Heap, void* Block, int Tag);

// guess: the inline that returns a block to the allocator at 0x10d8b460 with tag 7
inline void FreeBlock(void* Block)
{
    Unk_10d8b550(Unk_10d8b460(), Block, 7);
}

class UnkType_10d81cb0_Base
{
public:
    virtual ~UnkType_10d81cb0_Base();

private:
    unsigned char unk_4[0x40];
};

class UnkType_10d81cb0_Word
{
public:
    ~UnkType_10d81cb0_Word();

private:
    int unk_0;
};

class UnkType_10d81cb0_Middle : public UnkType_10d81cb0_Base
{
public:
    virtual ~UnkType_10d81cb0_Middle()
    {
    }

private:
    UnkType_10d81cb0_Part44 unk_44;
    UnkType_10d81cb0_PartA44 unk_a44;
    UnkType_10d81cb0_Word unk_b4c;
    UnkType_10d81cb0_Word unk_b50;
};

class UnkType_10d81cb0_Ref
{
public:
    ~UnkType_10d81cb0_Ref();
    void Unk_10d8ed80();

    void* unk_0;

private:
    int unk_4;
    int unk_8;
};

class UnkType_10d81cb0_Items
{
public:
    ~UnkType_10d81cb0_Items()
    {
        Unk_10d81300();
        FreeBlock(unk_4);
        unk_4 = 0;
    }

    void Unk_10d81300();

private:
    int unk_0;
    void* unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_10d81cb0 : public UnkType_10d81cb0_Middle
{
public:
    ~UnkType_10d81cb0();

private:
    UnkType_10d81cb0_Ref unk_b54;
    UnkType_10d81cb0_Items unk_b60;
};

// UnkType_10d81cb0::~UnkType_10d81cb0
UnkType_10d81cb0::~UnkType_10d81cb0()
{
    if ( unk_b54.unk_0 != 0 )
    {
        unk_b54.Unk_10d8ed80();
    }
}

// Function at VA 0x10d82060. It builds a 0x5c-byte local object (constructor at 0x10d95e80,
// destructor at 0x10d956a0) and fills it from its three arguments through 0x10d81f70; on failure it
// returns 0. Otherwise it calls the object's method at 0x10d94df0 with -1 and returns the word at
// 0x08 of the first argument. The class, function and parameter names are invented.

class UnkType_10d82060_Local
{
public:
    UnkType_10d82060_Local();
    ~UnkType_10d82060_Local();
    void Unk_10d94df0(int Value);

private:
    unsigned char unk_0[0x5c];
};

struct UnkType_10d82060_Source
{
    int unk_0;
    int unk_4;
    int unk_8;
};

bool Unk_10d81f70(UnkType_10d82060_Local* Local, UnkType_10d82060_Source* Source, int Second,
                  int Third);

// Unk_10d82060
int Unk_10d82060(UnkType_10d82060_Source* Source, int Second, int Third)
{
    UnkType_10d82060_Local Local;

    if ( !Unk_10d81f70(&Local, Source, Second, Third) )
    {
        return 0;
    }
    Local.Unk_10d94df0(-1);
    return Source->unk_8;
}

// Function at VA 0x10d82420. It builds a local reference from the key at 0x1131b1a0 (constructor at
// 0x10d8ef70, destructor at 0x10d8edb0) and, when the reference is valid (0x10d801e0) and the
// method at 0x10d844e0 of the referenced object returns true, calls that object's method at
// 0x10d82230. The class and function names are invented.

class UnkType_10d82420_Object
{
public:
    bool Unk_10d844e0();
    void Unk_10d82230();
};

class UnkType_10d82420_Ref
{
public:
    UnkType_10d82420_Ref(UnkType_1131b1a0 Key);
    ~UnkType_10d82420_Ref();
    bool Unk_10d801e0();

    UnkType_10d82420_Object* operator->()
    {
        return Unk_10d801e0() ? unk_0 : 0;
    }

private:
    UnkType_10d82420_Object* unk_0;
    int unk_4;
    int unk_8;
};

// Unk_10d82420
void Unk_10d82420()
{
    UnkType_10d82420_Ref Ref(GUnk_1131b1a0);

    if ( Ref.Unk_10d801e0() && Ref->Unk_10d844e0() )
    {
        Ref->Unk_10d82230();
    }
}
