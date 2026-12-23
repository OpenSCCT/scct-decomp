// hk_suspension_component.cpp -- functions at file offsets 0x59f250 to 0x59f3d0.

#include "memory_global.h"

// Thiscall method at VA 0x10e9f250: passes its argument to the method at VA 0x10ea3ff0, then to the
// method at VA 0x10e9ed70, both on the same object. The class and method names are invented.

class UnkType_10e9f250
{
public:
    void Unk_10ea3ff0(int Value);
    void Unk_10e9ed70(int Value);
    void Unk_10e9f250(int Value);
};

// UnkType_10e9f250::Unk_10e9f250
void UnkType_10e9f250::Unk_10e9f250(int Value)
{
    Unk_10ea3ff0(Value);
    Unk_10e9ed70(Value);
}

// Destructor at VA 0x10e9f3d0: destroys the arrays at 0x5c, 0x50, 0x44, each freeing its storage
// through the allocator (sixth virtual method) unless the top bit of its capacity word is set, then
// runs the base class destructor at VA 0x10e9f270. The class names are invented; the addresses are
// the binary's.

struct UnkType_10e9f3d0_Array4
{
    int* unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e9f3d0_Array4::~UnkType_10e9f3d0_Array4
    // guess: frees the storage unless the top bit of the capacity word marks it as not owned.
    ~UnkType_10e9f3d0_Array4()
    {
        if ( ( unk_08 & 0x80000000 ) == 0 )
        {
            GUnk_1131b3d8->VirtualSlot5(unk_00, ( unk_08 & 0x7fffffff ) * sizeof(int), 0x12);
        }
    }
};

class UnkType_10e9f3d0_10e9f270
{
public:
    ~UnkType_10e9f3d0_10e9f270();

private:
    int unk_00[0x44 / 4];
};

class UnkType_10e9f3d0 : public UnkType_10e9f3d0_10e9f270
{
public:
    ~UnkType_10e9f3d0();

private:
    UnkType_10e9f3d0_Array4 unk_44;
    UnkType_10e9f3d0_Array4 unk_50;
    UnkType_10e9f3d0_Array4 unk_5c;
};

// UnkType_10e9f3d0::~UnkType_10e9f3d0
UnkType_10e9f3d0::~UnkType_10e9f3d0()
{
}
