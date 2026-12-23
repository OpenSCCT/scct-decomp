// message_box.cpp -- functions at file offsets 0x1d6aa0 to 0x1d9d80.

#include "../core/allocator_global.h"

// Thiscall method at VA 0x10ad6aa0 taking eleven arguments. It stores the first word at 0x00,
// assigns the strings at 0x04, 0x10, 0x28 and 0x34 (assignment at VA 0x1090b9a0), stores three
// words at 0x1c, 0x20 and 0x24 and three bytes at 0x40, 0x41 and 0x42, and returns this. The class,
// method and member names are invented.

class UnkType_10ad6aa0_String
{
public:
    UnkType_10ad6aa0_String& operator=(const UnkType_10ad6aa0_String& Other);

private:
    unsigned short* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10ad6aa0
{
public:
    UnkType_10ad6aa0& Unk_10ad6aa0(int Value, const UnkType_10ad6aa0_String& First,
                                   const UnkType_10ad6aa0_String& Second, int Third, int Fourth,
                                   int Fifth, const UnkType_10ad6aa0_String& Sixth,
                                   const UnkType_10ad6aa0_String& Seventh, bool bFirst,
                                   bool bSecond, bool bThird);

private:
    int unk_00;
    UnkType_10ad6aa0_String unk_04;
    UnkType_10ad6aa0_String unk_10;
    int unk_1c;
    int unk_20;
    int unk_24;
    UnkType_10ad6aa0_String unk_28;
    UnkType_10ad6aa0_String unk_34;
    bool unk_40;
    bool unk_41;
    bool unk_42;
};

// UnkType_10ad6aa0::Unk_10ad6aa0
UnkType_10ad6aa0& UnkType_10ad6aa0::Unk_10ad6aa0(int Value, const UnkType_10ad6aa0_String& First,
                                                 const UnkType_10ad6aa0_String& Second, int Third,
                                                 int Fourth, int Fifth,
                                                 const UnkType_10ad6aa0_String& Sixth,
                                                 const UnkType_10ad6aa0_String& Seventh,
                                                 bool bFirst, bool bSecond, bool bThird)
{
    unk_00 = Value;
    unk_04 = First;
    unk_10 = Second;
    unk_1c = Third;
    unk_20 = Fourth;
    unk_24 = Fifth;
    unk_28 = Sixth;
    unk_34 = Seventh;
    unk_40 = bFirst;
    unk_41 = bSecond;
    unk_42 = bThird;
    return *this;
}

// Destructor at VA 0x10ad8790. It calls the class's method at VA 0x10ad8360, then destroys the
// strings at 0x4c, 0x40 and 0x34 (destructor at VA 0x1090ba70) and the array of 4-byte elements at
// 0x24: its method at VA 0x10ad6600 removes all elements, its data is freed through slot 2 of the
// allocator at VA 0x111c88a0, and its three words are cleared. The class, method and member names
// are invented.

class UnkType_10ad8790_String
{
public:
    ~UnkType_10ad8790_String();

private:
    unsigned short* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10ad6600
{
public:
    // UnkType_10ad6600::~UnkType_10ad6600
    ~UnkType_10ad6600()
    {
        Unk_10ad6600(0, unk_4, 4);
        if ( unk_0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_4 = unk_8 = 0;
    }

    void Unk_10ad6600(int Index, int Count, int ElementSize);

private:
    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10ad8790
{
public:
    ~UnkType_10ad8790();

    void Unk_10ad8360();

private:
    char unk_00[0x24];
    UnkType_10ad6600 unk_24;
    int unk_30;
    UnkType_10ad8790_String unk_34;
    UnkType_10ad8790_String unk_40;
    UnkType_10ad8790_String unk_4c;
};

// UnkType_10ad8790::~UnkType_10ad8790
UnkType_10ad8790::~UnkType_10ad8790()
{
    Unk_10ad8360();
}

// Thiscall method at VA 0x10ad9d80 taking a flag, a value and an unused word. When the object at
// 0xd0 is set: with the flag, it first passes the value (through the function at VA 0x10cccd20) to
// the method at VA 0x10ad8c90 of the object at 0xd4 when that is set, then calls the method at VA
// 0x10ad5820 with the object at 0xd0, 1, 0 and 0 unless the method at VA 0x10ad58d0 finds
// "P_Progress"; without it, it makes that call with 0 instead of 1 only when "P_Progress" is found.
// The class, method and member names are invented.

const char* Unk_10cccd20(const char* Value);

class UnkType_10ad9d80_Item
{
public:
    void Unk_10ad8c90(const char* Value);
};

class UnkType_10ad9d80_Target;

class UnkType_10ad9d80
{
public:
    void Unk_10ad9d80(bool Flag, const char* Value, int Unused);
    bool Unk_10ad58d0(const char* Name);
    void Unk_10ad5820(UnkType_10ad9d80_Target* Target, int Show, int First, int Second);

private:
    char unk_00[0xd0];
    UnkType_10ad9d80_Target* unk_d0;
    UnkType_10ad9d80_Item* unk_d4;
};

// UnkType_10ad9d80::Unk_10ad9d80
void UnkType_10ad9d80::Unk_10ad9d80(bool Flag, const char* Value, int Unused)
{
    if ( !unk_d0 )
    {
        return;
    }
    if ( Flag )
    {
        if ( unk_d4 )
        {
            unk_d4->Unk_10ad8c90(Unk_10cccd20(Value));
        }
        if ( !Unk_10ad58d0("P_Progress") )
        {
            Unk_10ad5820(unk_d0, 1, 0, 0);
        }
    }
    else
    {
        if ( Unk_10ad58d0("P_Progress") )
        {
            Unk_10ad5820(unk_d0, 0, 0, 0);
        }
    }
}
