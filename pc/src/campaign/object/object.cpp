// object.cpp -- functions at file offsets 0x3d7a00 to 0x3d92b0.

#include "object_globals.h"

// File offset 0x3d7a00, VA 0x10cd7a00: it clears the word at 0x1c of the entry the old pair (0x10,
// 0x14) names, a pointer and an index into its 0x24-byte table at 0x88, then stores the new pair.
// The class, method, structure and member names are invented; the offsets and the bytes are the
// binary's.

struct UnkType_10cd7a00_Entry
{
    unsigned char unk_0[0x1c];
    int unk_1c;
    int unk_20;
};

struct UnkType_10cd7a00_Owner
{
    unsigned char unk_0[0x88];
    UnkType_10cd7a00_Entry* unk_88;
};

class UnkType_10cd7a00
{
public:
    void Unk_10cd7a00(UnkType_10cd7a00_Owner* Owner, int Index);

    unsigned char unk_0[0x10];
    UnkType_10cd7a00_Owner* unk_10;
    int unk_14;
};

// UnkType_10cd7a00::Unk_10cd7a00
void UnkType_10cd7a00::Unk_10cd7a00(UnkType_10cd7a00_Owner* Owner, int Index)
{
    if ( unk_10 != 0 )
    {
        unk_10->unk_88[unk_14].unk_1c = 0;
    }
    unk_10 = Owner;
    unk_14 = Index;
}

// A member function at VA 0x10cd7ac0: when the global pointer at VA 0x11230560 is not null and bit
// 0 of the flags at 0x1c is set, it calls virtual slot 0 of the global's object with this. The
// class, method, member and global names are invented; the offsets, addresses and slot are the
// binary's.

class UnkType_10cd7ac0
{
public:
    void Unk_10cd7ac0();

private:
    unsigned char unk_00[0x1c];
    unsigned int unk_1c;
};

// UnkType_10cd7ac0::Unk_10cd7ac0
void UnkType_10cd7ac0::Unk_10cd7ac0()
{
    if ( GUnk_11230560 && ( unk_1c & 1 ) )
    {
        GUnk_11230560->VirtualSlot0(this);
    }
}

// File offset 0x3d8f20, VA 0x10cd8f20: it writes this object's dotted path up to Stop into Out (a
// buffer from the function at 0x10ccb530 when Out is null) and returns Out: the retail "None" when
// this object is Stop; otherwise the path of the object at 0x18 (unless that is Stop) and ".",
// followed by the name from the method at 0x10907eb0, appended through the function at 0x10ccae10.
// The class, function, method, member and parameter names are invented; the offsets, the strings
// and the bytes are the binary's.

unsigned short* Unk_10ccb530();

unsigned short* Unk_10ccae10(unsigned short* Out, const unsigned short* Text);

int Unk_10ccb0d0(unsigned short* Out, const unsigned short* Format, ...);

class UnkType_10cd8f20
{
public:
    const unsigned short* Unk_10907eb0() const;
    unsigned short* Unk_10cd8f20(const UnkType_10cd8f20* Stop, unsigned short* Out) const;

    unsigned char unk_0[0x18];
    UnkType_10cd8f20* unk_18;
};

// UnkType_10cd8f20::Unk_10cd8f20
unsigned short* UnkType_10cd8f20::Unk_10cd8f20(const UnkType_10cd8f20* Stop,
                                               unsigned short* Out) const
{
    if ( Out == 0 )
    {
        Out = Unk_10ccb530();
    }
    if ( this != Stop )
    {
        *Out = 0;
        if ( unk_18 != Stop )
        {
            unk_18->Unk_10cd8f20(Stop, Out);
            Unk_10ccae10(Out, L".");
        }
        Unk_10ccae10(Out, Unk_10907eb0());
    }
    else
    {
        Unk_10ccb0d0(Out, L"None");
    }
    return Out;
}

// A member function at VA 0x10cd92b0 that passes its two arguments to the member at VA 0x10cd7b30
// and the result to the free function at VA 0x10cd8a10. The class, method and parameter names are
// invented; the addresses are the binary's.

int Unk_10cd8a10(int Value);

class UnkType_10cd92b0
{
public:
    int Unk_10cd7b30(int First, int Second);
    int Unk_10cd92b0(int First, int Second);
};

// UnkType_10cd92b0::Unk_10cd92b0
int UnkType_10cd92b0::Unk_10cd92b0(int First, int Second)
{
    return Unk_10cd8a10(Unk_10cd7b30(First, Second));
}
