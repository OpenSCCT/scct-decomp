// loadout.cpp -- functions at file offsets 0x22a040 to 0x22c260.

#include "../core/allocator_global.h"

// A member function at VA 0x10b2a040 that passes the narrow string "P_LoadOut" to the member at VA
// 0x10ad58d0 of the object the pointer at 0x10 refers to, sets the byte at 0x14 of that object and
// returns false. It does not read its two arguments. The class, method and member names are
// invented; the offsets, addresses and string are the binary's.

class UnkType_10ad58d0
{
public:
    void Unk_10ad58d0(const char* Name);

    unsigned char unk_00[0x14];
    bool unk_14;
};

class UnkType_10b2a040
{
public:
    bool Unk_10b2a040(int First, int Second);

private:
    unsigned char unk_00[0x10];
    UnkType_10ad58d0* unk_10;
};

// UnkType_10b2a040::Unk_10b2a040
bool UnkType_10b2a040::Unk_10b2a040(int First, int Second)
{
    unk_10->Unk_10ad58d0("P_LoadOut");
    unk_10->unk_14 = true;
    return false;
}

// A member function at VA 0x10b2bb60 that looks up an object through the pointer at 0x10 (the
// member at VA 0x10a0e220 of its pointer at 0x04 with its byte at 0x0c, then the member at VA
// 0x10a45b50 of the result's pointer at 0x64); when that object and its pointer at 0x5c0 are set it
// calls that pointer's members at VA 0x10c2a400 and VA 0x10c29c20 (with the address of the int at
// 0x1c and the int at 0x28). It then calls the member at VA 0x10b2b8b0 with the ints at 0x40 and
// 0x3c. The class, method and member names are invented; the offsets and addresses are the
// binary's.

class UnkType_10b2bb60_Child
{
public:
    void Unk_10c2a400();
    void Unk_10c29c20(int* Value, int Second);
};

class UnkType_10b2bb60_Owner
{
public:
    unsigned char unk_000[0x5c0];
    UnkType_10b2bb60_Child* unk_5c0;
};

class UnkType_10b2bb60_Lookup
{
public:
    UnkType_10b2bb60_Owner* Unk_10a45b50();
};

class UnkType_10b2bb60_Entry
{
public:
    unsigned char unk_00[0x64];
    UnkType_10b2bb60_Lookup* unk_64;
};

class UnkType_10b2bb60_Table
{
public:
    UnkType_10b2bb60_Entry* Unk_10a0e220(unsigned char Index);
};

class UnkType_10b2bb60_Item
{
public:
    int unk_00;
    UnkType_10b2bb60_Table* unk_04;
    int unk_08;
    unsigned char unk_0c;
};

class UnkType_10b2bb60
{
public:
    void Unk_10b2b8b0(int First, int Second);
    void Unk_10b2bb60();

private:
    unsigned char unk_00[0x10];
    UnkType_10b2bb60_Item* unk_10;
    unsigned char unk_14[0x1c - 0x14];
    int unk_1c;
    unsigned char unk_20[0x28 - 0x20];
    int unk_28;
    unsigned char unk_2c[0x3c - 0x2c];
    int unk_3c;
    int unk_40;
};

// UnkType_10b2bb60::Unk_10b2bb60
void UnkType_10b2bb60::Unk_10b2bb60()
{
    UnkType_10b2bb60_Owner* Owner =
        unk_10->unk_04->Unk_10a0e220(unk_10->unk_0c)->unk_64->Unk_10a45b50();
    if ( Owner && Owner->unk_5c0 )
    {
        Owner->unk_5c0->Unk_10c2a400();
        Owner->unk_5c0->Unk_10c29c20(&unk_1c, unk_28);
    }
    Unk_10b2b8b0(unk_40, unk_3c);
}

// The destructor at VA 0x10b2c260: it installs the class's virtual tables at 0x00 and 0x08 and
// calls the member at VA 0x10b2bc90; then the array at 0x74 is destroyed (its member at VA
// 0x1090d050 removes all elements, its block is freed through virtual slot 2 of the allocator the
// global at VA 0x111c88a0 points to and it is cleared), the string at 0x1c is destroyed with the
// destructor at VA 0x1090ba70, and the base destructor at VA 0x10b2a650 runs. The class, method and
// member names are invented; the offsets, addresses and slot are the binary's.

class UnkType_10b2c260_Face0
{
public:
    virtual void Malloc();

private:
    int unk_04;
};

class UnkType_10b2c260_Face8
{
public:
    virtual void Malloc();
};

class UnkType_10b2c260_Base : public UnkType_10b2c260_Face0, public UnkType_10b2c260_Face8
{
public:
    ~UnkType_10b2c260_Base();

    bool Unk_10b2bc90();

private:
    unsigned char unk_0c[0x1c - 0x0c];
};

class UnkType_10b2c260_String
{
public:
    ~UnkType_10b2c260_String();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b2c260_Array
{
public:
    void Unk_1090d050(int Index, int Count);

    // guess: removes the elements and frees the block (an inline destructor)
    ~UnkType_10b2c260_Array()
    {
        Unk_1090d050(0, unk_04);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_08 = 0;
        unk_04 = 0;
    }

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b2c260 : public UnkType_10b2c260_Base
{
public:
    ~UnkType_10b2c260();

private:
    UnkType_10b2c260_String unk_1c;
    unsigned char unk_28[0x74 - 0x28];
    UnkType_10b2c260_Array unk_74;
};

// UnkType_10b2c260::~UnkType_10b2c260
UnkType_10b2c260::~UnkType_10b2c260()
{
    Unk_10b2bc90();
}
