// sync_object_ddl.cpp -- functions at file offsets 0x4f4290 to 0x4f4d00.

#include "simulation_checksum_value.h"
#include "root_object_partial.h"

// Empty value destructor at VA 0x10df4290.

// UnkType_10df9e50_Value::~UnkType_10df9e50_Value
UnkType_10df9e50_Value::~UnkType_10df9e50_Value()
{
}

// Method at VA 0x10df4480: when the member at 0x08 of its second argument matches the name
// L"m_dsSyncObjectInfo" (method at VA 0x10d7d020), returns the method at VA 0x10df9390 of the first
// argument's member at 0x44 called with the last two arguments; otherwise returns the method at VA
// 0x10da0850 called with all four. The class, method and member names are invented; the string and
// addresses are the binary's.

class UnkType_10df4480_Name
{
public:
    UnkType_10df4480_Name(const unsigned short* Text);
    ~UnkType_10df4480_Name();

    int unk_00;
};

class UnkType_10df4480_Key
{
public:
    bool Unk_10d7d020(const UnkType_10df4480_Name& Name);
};

class UnkType_10df4480_Arg
{
public:
    unsigned char unk_00[0x08];
    UnkType_10df4480_Key unk_08;
};

class UnkType_10df4480_Info
{
public:
    bool Unk_10df9390(int Arg, int Out);
};

class UnkType_10df4480_Owner
{
public:
    unsigned char unk_00[0x44];
    UnkType_10df4480_Info unk_44;
};

class UnkType_10df4480
{
public:
    bool Unk_10df4480(UnkType_10df4480_Owner* Owner, UnkType_10df4480_Arg* Arg, int Arg2, int Out);
    bool Unk_10da0850(UnkType_10df4480_Owner* Owner, UnkType_10df4480_Arg* Arg, int Arg2, int Out);
};

// UnkType_10df4480::Unk_10df4480
bool UnkType_10df4480::Unk_10df4480(UnkType_10df4480_Owner* Owner, UnkType_10df4480_Arg* Arg,
                                    int Arg2, int Out)
{
    if ( Arg->unk_08.Unk_10d7d020(UnkType_10df4480_Name(L"m_dsSyncObjectInfo")) )
    {
        return Owner->unk_44.Unk_10df9390(Arg2, Out);
    }
    return Unk_10da0850(Owner, Arg, Arg2, Out);
}

// Method at VA 0x10df45e0: when the mode is 0 or 1, calls virtual slot 7 of the object with 1; then
// passes the object and the mode to the method at VA 0x10da0960. The class, method and parameter
// names are invented; the slot and the address are the binary's.

class UnkType_10df45e0_Object
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7(int Value);
};

class UnkType_10df45e0
{
public:
    void Unk_10df45e0(UnkType_10df45e0_Object* Object, int Mode);
    void Unk_10da0960(UnkType_10df45e0_Object* Object, int Mode);
};

// UnkType_10df45e0::Unk_10df45e0
void UnkType_10df45e0::Unk_10df45e0(UnkType_10df45e0_Object* Object, int Mode)
{
    if ( Mode == 0 )
    {
        Object->VirtualSlot7(1);
    }
    else if ( Mode == 1 )
    {
        Object->VirtualSlot7(1);
    }
    Unk_10da0960(Object, Mode);
}

// Method at VA 0x10df4630: calls the method at VA 0x10d9d5c0 of the member at 0x44 when the target
// is null, then again and returns when the target is that member, else passes both arguments to the
// method at VA 0x10da0990. The class, method and member names are invented; the offsets and the
// addresses are the binary's.

class UnkType_10df4630_Target
{
public:
    void Unk_10d9d5c0(int Arg);
};

class UnkType_10df4630
{
public:
    void Unk_10df4630(UnkType_10df4630_Target* Target, int Arg);
    void Unk_10da0990(UnkType_10df4630_Target* Target, int Arg);

    unsigned char unk_00[0x44];
    UnkType_10df4630_Target unk_44;
};

// UnkType_10df4630::Unk_10df4630
void UnkType_10df4630::Unk_10df4630(UnkType_10df4630_Target* Target, int Arg)
{
    if ( Target == 0 )
    {
        unk_44.Unk_10d9d5c0(Arg);
    }
    if ( Target == &unk_44 )
    {
        unk_44.Unk_10d9d5c0(Arg);
        return;
    }
    Unk_10da0990(Target, Arg);
}

// File offset 0x4f46e0, VA 0x10df46e0: the constructor runs the base constructor at 0x10d9d560 and
// copies the short at offset 0x48 of the object the cdecl function at 0x10df2d30 returns into the
// short at offset 0. The class, function and member names are invented; the offset and the bytes
// are the binary's.

class UnkType_10df46e0_Base
{
public:
    UnkType_10df46e0_Base();
};

struct UnkType_10df46e0_Result
{
    unsigned char unk_0[0x48];
    short unk_48;
};

UnkType_10df46e0_Result* Unk_10df2d30();

class UnkType_10df46e0 : public UnkType_10df46e0_Base
{
public:
    short unk_0;

    UnkType_10df46e0();
};

// UnkType_10df46e0::UnkType_10df46e0
UnkType_10df46e0::UnkType_10df46e0()
{
    unk_0 = Unk_10df2d30()->unk_48;
}

// Stdcall function at VA 0x10df47c0: for the object it is given, calls the method at VA 0x10d9d5c0
// of the object's member at 0x44 when the target is null, then again and returns when the target is
// that member, else passes the target and the last argument to the object's method at VA
// 0x10da0990. The class, function and member names are invented; the offsets and the addresses are
// the binary's.

class UnkType_10df47c0_Target
{
public:
    void Unk_10d9d5c0(int Arg);
};

class UnkType_10df47c0
{
public:
    void Unk_10da0990(UnkType_10df47c0_Target* Target, int Arg);

    unsigned char unk_00[0x44];
    UnkType_10df47c0_Target unk_44;
};

// Unk_10df47c0
void __stdcall Unk_10df47c0(UnkType_10df47c0* Object, UnkType_10df47c0_Target* Target, int Arg)
{
    if ( Target == 0 )
    {
        Object->unk_44.Unk_10d9d5c0(Arg);
    }
    if ( Target == &Object->unk_44 )
    {
        Object->unk_44.Unk_10d9d5c0(Arg);
        return;
    }
    Object->Unk_10da0990(Target, Arg);
}

// Constructor at VA 0x10df4d00: runs the empty base constructor at VA 0x10d9d560 and clears the
// byte at offset 6. All names are invented.

class UnkType_10df4d00 : public UnkType_10d9d560
{
public:
    UnkType_10df4d00();

private:
    int unk_00;
    short unk_04;
    unsigned char unk_06;
};

// UnkType_10df4d00::UnkType_10df4d00
UnkType_10df4d00::UnkType_10df4d00()
{
    unk_06 = 0;
}
