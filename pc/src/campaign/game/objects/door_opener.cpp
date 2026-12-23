// door_opener.cpp -- functions at file offsets 0x2f1800 to 0x2f1ab0.

#include "../../core/allocator_global.h"

// Method at VA 0x10bf1800 taking a value and a flag by address: makes two function-local static
// names on first use (L"Activate" and L"Deactivate", through the name constructor at VA 0x10cd4790
// with 2), then for every set pointer of the array at 0x3fc (count at 0x400) calls its method at VA
// 0x1099a240 with this object, the value and the first name when the flag is set or the second
// otherwise. The class, member and method names are invented; the offsets, the strings and the
// addresses are the binary's.

class UnkType_10bf1800_Name
{
public:
    UnkType_10bf1800_Name(const unsigned short* Text, int FindType);

private:
    int unk_00;
};

class UnkType_10bf1800;

class UnkType_10bf1800_Item
{
public:
    void Unk_1099a240(UnkType_10bf1800* Owner, int Value, UnkType_10bf1800_Name Name);
};

class UnkType_10bf1800
{
public:
    void Unk_10bf1800(int Value, const int& Flag);

private:
    unsigned char unk_00[0x3fc];
    UnkType_10bf1800_Item** unk_3fc;
    int unk_400;
};

// UnkType_10bf1800::Unk_10bf1800
void UnkType_10bf1800::Unk_10bf1800(int Value, const int& Flag)
{
    static UnkType_10bf1800_Name Activate(L"Activate", 2);
    static UnkType_10bf1800_Name Deactivate(L"Deactivate", 2);
    for ( int Index = 0; Index < unk_400; Index++ )
    {
        if ( unk_3fc[Index] )
        {
            unk_3fc[Index]->Unk_1099a240(this, Value, Flag ? Activate : Deactivate);
        }
    }
}

// A member function at VA 0x10bf18b0 that calls the member at VA 0x10bf1800 with 0 and the address
// of a local int set to 0. The class, method and local names are invented; the addresses are the
// binary's.

class UnkType_10bf18b0
{
public:
    void Unk_10bf1800(int Value, int* Result);
    void Unk_10bf18b0();
};

// UnkType_10bf18b0::Unk_10bf18b0
void UnkType_10bf18b0::Unk_10bf18b0()
{
    int Result = 0;
    Unk_10bf1800(0, &Result);
}

// Destructor at VA 0x10bf1ab0 of a class with a vtable (VA 0x110eed90): calls the method at VA
// 0x10cd7a30, then destroys the dynamic arrays at 0x408 and 0x3fc (contents removed through the
// methods at VA 0x10be5ed0 and VA 0x10929a90, element size 4 and 4; data freed through virtual slot
// 2 of the allocator at VA 0x111c88a0; three words cleared), and runs the base class destructor at
// VA 0x10bee4f0. The class, member and method names are invented; the offsets and the addresses are
// the binary's.

class UnkType_10bf1ab0_Base
{
public:
    virtual ~UnkType_10bf1ab0_Base();

    void Unk_10cd7a30();

private:
    unsigned char unk_04[0x3fc - 0x04];
};

class UnkType_10bf1ab0_3fc
{
public:
    ~UnkType_10bf1ab0_3fc()
    {
        Unk_10929a90(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10929a90(int Index, int Count, int ElementSize);

    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10bf1ab0_408
{
public:
    ~UnkType_10bf1ab0_408()
    {
        Unk_10be5ed0(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10be5ed0(int Index, int Count, int ElementSize);

    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10bf1ab0 : public UnkType_10bf1ab0_Base
{
public:
    virtual ~UnkType_10bf1ab0();

private:
    UnkType_10bf1ab0_3fc unk_3fc;
    UnkType_10bf1ab0_408 unk_408;
};

// UnkType_10bf1ab0::~UnkType_10bf1ab0
UnkType_10bf1ab0::~UnkType_10bf1ab0()
{
    Unk_10cd7a30();
}
