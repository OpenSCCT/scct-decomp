// hk_brake_component.cpp -- functions at file offsets 0x5a00f0 to 0x5a03a0.

#include "memory_global.h"

// Thiscall method at VA 0x10ea00f0: passes its argument to the method at VA 0x10ea42a0, then to the
// method at VA 0x10e9fca0, both on the same object. The class and method names are invented.

class UnkType_10ea00f0
{
public:
    void Unk_10ea42a0(int Value);
    void Unk_10e9fca0(int Value);
    void Unk_10ea00f0(int Value);
};

// UnkType_10ea00f0::Unk_10ea00f0
void UnkType_10ea00f0::Unk_10ea00f0(int Value)
{
    Unk_10ea42a0(Value);
    Unk_10e9fca0(Value);
}

// Destructor at VA 0x10ea02b0: destroys the arrays at 0x40, 0x34, 0x28, each freeing its storage
// through the allocator (sixth virtual method) unless the top bit of its capacity word is set, then
// runs the base class destructor at VA 0x10ea0110. The class names are invented; the addresses are
// the binary's.

struct UnkType_10ea02b0_Array1
{
    char* unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10ea02b0_Array1::~UnkType_10ea02b0_Array1
    // guess: frees the storage unless the top bit of the capacity word marks it as not owned.
    ~UnkType_10ea02b0_Array1()
    {
        if ( ( unk_08 & 0x80000000 ) == 0 )
        {
            GUnk_1131b3d8->VirtualSlot5(unk_00, ( unk_08 & 0x7fffffff ) * sizeof(char), 0x12);
        }
    }
};

struct UnkType_10ea02b0_Array4
{
    int* unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10ea02b0_Array4::~UnkType_10ea02b0_Array4
    // guess: frees the storage unless the top bit of the capacity word marks it as not owned.
    ~UnkType_10ea02b0_Array4()
    {
        if ( ( unk_08 & 0x80000000 ) == 0 )
        {
            GUnk_1131b3d8->VirtualSlot5(unk_00, ( unk_08 & 0x7fffffff ) * sizeof(int), 0x12);
        }
    }
};

class UnkType_10ea02b0_10ea0110
{
public:
    ~UnkType_10ea02b0_10ea0110();

private:
    int unk_00[0x28 / 4];
};

class UnkType_10ea02b0 : public UnkType_10ea02b0_10ea0110
{
public:
    ~UnkType_10ea02b0();

private:
    UnkType_10ea02b0_Array4 unk_28;
    UnkType_10ea02b0_Array4 unk_34;
    UnkType_10ea02b0_Array1 unk_40;
};

// UnkType_10ea02b0::~UnkType_10ea02b0
UnkType_10ea02b0::~UnkType_10ea02b0()
{
}

// Free function at VA 0x10ea03a0: when its argument is not null, calls the method at VA 0x10e9a2a0
// on it and clears its first byte. All names are invented.

class UnkType_10e9a2a0
{
public:
    void Unk_10e9a2a0();

    char unk_00;
};

// Unk_10ea03a0
void Unk_10ea03a0(UnkType_10e9a2a0* Object)
{
    if ( Object )
    {
        Object->Unk_10e9a2a0();
        Object->unk_00 = 0;
    }
}
