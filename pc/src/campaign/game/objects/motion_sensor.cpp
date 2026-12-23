// motion_sensor.cpp -- functions at file offsets 0x35d740 to 0x35dfb0.

#include "../../level/level_globals.h"

// A member function at VA 0x10c5d740 that calls the member at VA 0x10be9960 and then, when the
// global at VA 0x11232794 is not zero, the member at VA 0x10c5d5b0. The class, method and global
// names are invented; the addresses are the binary's.

class UnkType_10c5d740
{
public:
    void Unk_10be9960();
    void Unk_10c5d5b0();
    void Unk_10c5d740();
};

// UnkType_10c5d740::Unk_10c5d740
void UnkType_10c5d740::Unk_10c5d740()
{
    Unk_10be9960();
    if ( GUnk_11232794 )
    {
        Unk_10c5d5b0();
    }
}

// A member function at VA 0x10c5d9e0 that passes the address of its member at 0x3fc to the member
// at VA 0x10ab5970 of the object its first argument points to. It does not read its second
// argument. The class, method and member names are invented; the offsets and addresses are the
// binary's.

class UnkType_10ab5970
{
public:
    void Unk_10ab5970(void* Data);
};

class UnkType_10c5d9e0
{
public:
    void Unk_10c5d9e0(UnkType_10ab5970* Target, int Unused);

private:
    unsigned char unk_000[0x3fc];
    int unk_3fc;
};

// UnkType_10c5d9e0::Unk_10c5d9e0
void UnkType_10c5d9e0::Unk_10c5d9e0(UnkType_10ab5970* Target, int Unused)
{
    Target->Unk_10ab5970(&unk_3fc);
}

// Method at VA 0x10c5dab0: calls the method at VA 0x10c5d910, then stores at 0x418 the result of
// the free function at VA 0x10ccab60 applied to that of the free function at VA 0x10cf8470 for half
// the integer at 0x414. The class, member and function names are invented; the offsets, the
// constant and the addresses are the binary's.

float Unk_10cf8470(float Value);

double Unk_10ccab60(double Value);

class UnkType_10c5dab0
{
public:
    void Unk_10c5d910();
    void Unk_10c5dab0();

private:
    char unk_0[0x414];
    int unk_414;
    float unk_418;
};

// UnkType_10c5dab0::Unk_10c5dab0
void UnkType_10c5dab0::Unk_10c5dab0()
{
    Unk_10c5d910();
    unk_418 = Unk_10ccab60(Unk_10cf8470(unk_414 * 0.5));
}

// File offset 0x35dc90, VA 0x10c5dc90: By the byte at 0x428 it either copies the words at 0x414,
// 0x41c and 0x420 from the object at 0x29c of the object at 0x24 (kind 0) or sets them to 180,
// 175.0 and 0.1 (kind 1); it then passes the float at 0x41c twice and 0 to the method at
// 0x10995a00. The class, method, member and local names are invented; the offsets, the constants
// and the bytes are the binary's.

class UnkType_10c5dc90_Defaults
{
public:
    unsigned char unk_0[0x414];
    int unk_414;
    unsigned char unk_418[0x4];
    float unk_41c;
    float unk_420;
};

class UnkType_10c5dc90_Owner
{
public:
    unsigned char unk_0[0x29c];
    UnkType_10c5dc90_Defaults* unk_29c;
};

class UnkType_10c5dc90
{
public:
    void Unk_10995a00(float First, float Second, int Third);
    void Unk_10c5dc90();

    unsigned char unk_0[0x24];
    UnkType_10c5dc90_Owner* unk_24;
    unsigned char unk_28[0x3ec];
    int unk_414;
    unsigned char unk_418[0x4];
    float unk_41c;
    float unk_420;
    unsigned char unk_424[0x4];
    unsigned char unk_428;
};

// UnkType_10c5dc90::Unk_10c5dc90
void UnkType_10c5dc90::Unk_10c5dc90()
{
    UnkType_10c5dc90_Defaults* Defaults = unk_24->unk_29c;

    switch ( unk_428 )
    {
    case 0:
        unk_414 = Defaults->unk_414;
        unk_41c = Defaults->unk_41c;
        unk_420 = Defaults->unk_420;
        break;
    case 1:
        unk_414 = 180;
        unk_41c = 175.0f;
        unk_420 = 0.1f;
        break;
    }
    Unk_10995a00(unk_41c, unk_41c, 0);
}

// File offset 0x35dd00, VA 0x10c5dd00: it calls the method at 0x10c5d760 with Name, then, when Name
// equals a function-local static built once from the retail string "MotionType" and 2 (constructor
// at 0x10cd4790), calls the method at 0x10c5dc90. The class, method, member, local and parameter
// names are invented; the offsets, the string and the bytes are the binary's.

class UnkType_10c5dd00_Name
{
public:
    UnkType_10c5dd00_Name(const unsigned short* Text, int Flags);

    int unk_0;
};

class UnkType_10c5dd00
{
public:
    void Unk_10c5d760(int Name);
    void Unk_10c5dc90();
    void Unk_10c5dd00(int Name);
};

// UnkType_10c5dd00::Unk_10c5dd00
void UnkType_10c5dd00::Unk_10c5dd00(int Name)
{
    Unk_10c5d760(Name);
    static UnkType_10c5dd00_Name MotionTypeName(L"MotionType", 2);
    if ( Name == MotionTypeName.unk_0 )
    {
        Unk_10c5dc90();
    }
}

// A member function at VA 0x10c5dfb0 that calls two other members on the same object, at VA
// 0x10bea460 and VA 0x10c5dc90. The class and method names are invented; the addresses are the
// binary's.

class UnkType_10c5dfb0
{
public:
    void Unk_10bea460();
    void Unk_10c5dc90();
    void Unk_10c5dfb0();
};

// UnkType_10c5dfb0::Unk_10c5dfb0
void UnkType_10c5dfb0::Unk_10c5dfb0()
{
    Unk_10bea460();
    Unk_10c5dc90();
}
