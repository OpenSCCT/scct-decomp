// station.cpp -- functions at file offsets 0x47d4c0 to 0x47eb70.

#include "quazal_globals.h"

// Constructor at VA 0x10d7d4c0: constructs the member at offset 4 with the constructor at VA
// 0x10d8b2d0, then clears the dword at offset 0. All names are invented.

class UnkType_10d8b2d0
{
public:
    UnkType_10d8b2d0();

private:
    int unk_00;
};

class UnkType_10d7d4c0
{
public:
    UnkType_10d7d4c0();

private:
    int unk_00;
    UnkType_10d8b2d0 unk_04;
};

// UnkType_10d7d4c0::UnkType_10d7d4c0
UnkType_10d7d4c0::UnkType_10d7d4c0()
{
    unk_00 = 0;
}

// Thiscall method at VA 0x10d7d7b0. It passes the object to its own method at 0x10d85930; then,
// when the 16-bit state at 0x80 is 4 or 5, it calls the object's method at 0x10da4810 if the
// object's second virtual method returns 2, or returns 10 and the flag at 0x2c of the object (seen
// as the kind-10 class) is set. The class, method and parameter names are invented.

class UnkType_10d7d7b0_Base
{
public:
    virtual void VirtualSlot0();
    virtual int VirtualSlot1();

    void Unk_10da4810();
};

class UnkType_10d7d7b0_Kind10 : public UnkType_10d7d7b0_Base
{
public:
    unsigned char unk_4[0x28];
    bool unk_2c;
};

class UnkType_10d7d7b0
{
public:
    void Unk_10d7d7b0(UnkType_10d7d7b0_Base* Object);
    void Unk_10d85930(UnkType_10d7d7b0_Base* Object);

private:
    unsigned char unk_0[0x80];
    short unk_80;
};

// UnkType_10d7d7b0::Unk_10d7d7b0
void UnkType_10d7d7b0::Unk_10d7d7b0(UnkType_10d7d7b0_Base* Object)
{
    short State;

    Unk_10d85930(Object);
    State = unk_80;
    if ( State == 4 || State == 5 )
    {
        switch ( Object->VirtualSlot1() )
        {
        case 2:
            Object->Unk_10da4810();
            break;
        case 10:
            if ( ( Object->VirtualSlot1() == 10 ? (UnkType_10d7d7b0_Kind10*)Object : 0 )->unk_2c )
            {
                Object->Unk_10da4810();
            }
            break;
        }
    }
}

// Function at VA 0x10d7d980. It returns a key built from the global at 0x1131a698 (0x10d9d3c0) and
// the given key (0x10d9d3a0). The class, function and parameter names are invented.

struct UnkType_10d7d980_Key
{
    UnkType_10d7d980_Key(int Value, UnkType_10d7d980_Key Other) : unk_0(0)
    {
        Unk_10d9d3c0(Value);
        Unk_10d9d3a0(Other);
    }

    UnkType_10d7d980_Key(const UnkType_10d7d980_Key& Other) : unk_0(Other.unk_0) {}
    void Unk_10d9d3c0(int Value);
    void Unk_10d9d3a0(UnkType_10d7d980_Key Other);

    int unk_0;
};

// Unk_10d7d980
UnkType_10d7d980_Key Unk_10d7d980(UnkType_10d7d980_Key Id)
{
    UnkType_10d7d980_Key Key(GUnk_1131a698, Id);

    return Key;
}

// station.cpp -- free function at VA 0x10d7db50: passes its argument to the method
// at VA 0x10d7cfe0 of the global object at VA 0x1131a5f4. All names are invented.

// Unk_10d7db50
void Unk_10d7db50(int Value)
{
    GUnk_1131a5f4.Unk_10d7cfe0(Value);
}

// Thiscall at VA 0x10d7dbc0: passes its four-byte by-value argument to the method at VA 0x10d8ef70
// on the same object, and returns the object. All names are invented.

class UnkType_10d7dbc0_Param
{
public:
    UnkType_10d7dbc0_Param(const UnkType_10d7dbc0_Param& Other) : unk_00(Other.unk_00) {}

private:
    int unk_00;
};

class UnkType_10d7dbc0
{
public:
    void Unk_10d8ef70(UnkType_10d7dbc0_Param Value);
    UnkType_10d7dbc0& Unk_10d7dbc0(UnkType_10d7dbc0_Param Value);
};

// UnkType_10d7dbc0::Unk_10d7dbc0
UnkType_10d7dbc0& UnkType_10d7dbc0::Unk_10d7dbc0(UnkType_10d7dbc0_Param Value)
{
    Unk_10d8ef70(Value);
    return *this;
}

// Thiscall method at VA 0x10d7dbf0. With no object at 0x00 it calls the function at 0x10d977f0 with
// the code 0xa0030004 and returns false. Otherwise it looks up an object by the top ten bits of the
// word at 0x2c of the object at 0x00 (function at 0x10d83ac0) and calls its sixteenth virtual
// method with the global at 0x1131a698; when that fails it reports the code 0xe003000c the same way
// and returns false, else true. The class and method names are invented.

class UnkType_10d7dbf0_Lookup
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

struct UnkType_10d7dbf0_Item
{
    unsigned char unk_0[0x2c];
    unsigned int unk_2c;
};

void Unk_10d977f0(int First, int Second, unsigned int Code, int Fourth);

UnkType_10d7dbf0_Lookup* Unk_10d83ac0(unsigned int Index);

class UnkType_10d7dbf0
{
public:
    bool Unk_10d7dbf0();

private:
    UnkType_10d7dbf0_Item* unk_0;
};

// UnkType_10d7dbf0::Unk_10d7dbf0
bool UnkType_10d7dbf0::Unk_10d7dbf0()
{
    if ( unk_0 == 0 )
    {
        Unk_10d977f0(0, 0, 0xa0030004, 0);
        return false;
    }
    if ( !Unk_10d83ac0(unk_0->unk_2c >> 22)->VirtualSlot15(GUnk_1131a698) )
    {
        Unk_10d977f0(0, 0, 0xe003000c, 0);
        return false;
    }
    return true;
}

// Thiscall method at VA 0x10d7e050. It assigns (0x10d8ef20) its reference at 0x8c a temporary
// reference built from the key 0 (constructor at 0x10d8ef70, destructor at 0x10d8edb0). The class
// and method names are invented.

struct UnkType_10d7e050_Key
{
    UnkType_10d7e050_Key(unsigned int Value) : unk_0(Value) {}
    UnkType_10d7e050_Key(const UnkType_10d7e050_Key& Other) : unk_0(Other.unk_0) {}

    unsigned int unk_0;
};

class UnkType_10d7e050_Ref
{
public:
    UnkType_10d7e050_Ref(UnkType_10d7e050_Key Key);
    ~UnkType_10d7e050_Ref();
    UnkType_10d7e050_Ref& operator=(const UnkType_10d7e050_Ref& Other);

private:
    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10d7e050
{
public:
    void Unk_10d7e050();

private:
    unsigned char unk_0[0x8c];
    UnkType_10d7e050_Ref unk_8c;
};

// UnkType_10d7e050::Unk_10d7e050
void UnkType_10d7e050::Unk_10d7e050()
{
    unk_8c = UnkType_10d7e050_Key(0);
}

// Thiscall at VA 0x10d7e390: returns the pointer at offset 0 when the boolean method at VA
// 0x10d7dbf0 on the same object returns true, else null. All names are invented.

class UnkType_10d7e390
{
public:
    bool Unk_10d7dbf0();
    void* Unk_10d7e390();

private:
    void* unk_00;
};

// UnkType_10d7e390::Unk_10d7e390
void* UnkType_10d7e390::Unk_10d7e390()
{
    if (!Unk_10d7dbf0()) {
        return 0;
    }
    return unk_00;
}

// Thiscall at VA 0x10d7e3b0: returns the pointer at offset 0 when the boolean method at VA
// 0x10d7dbf0 on the same object returns true, else null. All names are invented.

class UnkType_10d7e3b0
{
public:
    bool Unk_10d7dbf0();
    void* Unk_10d7e3b0();

private:
    void* unk_00;
};

// UnkType_10d7e3b0::Unk_10d7e3b0
void* UnkType_10d7e3b0::Unk_10d7e3b0()
{
    if (!Unk_10d7dbf0()) {
        return 0;
    }
    return unk_00;
}

// station.cpp -- free function at VA 0x10d7eb70: calls the method at VA 0x10961930
// of the global object at VA 0x1131b110 with 6 and the result of the free function at
// VA 0x10d98f30. All names are invented.
int Unk_10d98f30();

// Unk_10d7eb70
void Unk_10d7eb70()
{
    GUnk_1131b110.Unk_10961930(6, Unk_10d98f30());
}
