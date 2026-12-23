// hk_import_name_table.cpp -- functions at file offsets 0x584e00 to 0x584f90.

#include "memory_global.h"

// Thiscall method at VA 0x10e84e00: looks Key up with the method at VA 0x10e84cf0; when it is
// found, frees the matching entry of the array at 0x14 through the allocator's second virtual
// method, calls the method at VA 0x10e07450 on the matching entry of the array at 0x08, and removes
// both entries by moving each array's last entry into their place. Removed is set to whether Key
// was found, and returned. All names are invented; the addresses are the binary's.

class UnkType_10e84e00_Entry
{
public:
    void Unk_10e07450();
};

class UnkType_10e84e00
{
public:
    bool* Unk_10e84e00(bool* Removed, int Key);

private:
    int Unk_10e84cf0(int Key);

    int unk_00;
    int unk_04;
    UnkType_10e84e00_Entry** unk_08;
    int unk_0c;
    int unk_10;
    void** unk_14;
    int unk_18;
};

// UnkType_10e84e00::Unk_10e84e00
bool* UnkType_10e84e00::Unk_10e84e00(bool* Removed, int Key)
{
    int Index = Unk_10e84cf0(Key);

    if ( Index == -1 )
    {
        *Removed = false;
        return Removed;
    }
    GUnk_1131b3d8->VirtualSlot1(unk_14[Index]);
    unk_08[Index]->Unk_10e07450();
    unk_18--;
    unk_14[Index] = unk_14[unk_18];
    unk_0c--;
    unk_08[Index] = unk_08[unk_0c];
    *Removed = true;
    return Removed;
}

// Thiscall method at VA 0x10e84ef0: for every entry, frees the matching entry of the array at 0x14
// through the allocator's second virtual method and calls the method at VA 0x10e07450 on the
// matching entry of the array at 0x08, then empties both arrays, freeing their storage (allocator
// tag 0x12) unless the top bit of the capacity word marks it as not owned. The companion of VA
// 0x10e84e00. All names are invented; the addresses are the binary's.

class UnkType_10e84ef0_Entry
{
public:
    void Unk_10e07450();
};

template<class T> struct UnkType_10e84ef0_Array
{
    T* unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e84ef0_Array::Empty
    // guess: frees owned storage and leaves the array empty, owning nothing.
    void Empty()
    {
        if ( ( unk_08 & 0x80000000 ) == 0 )
        {
            GUnk_1131b3d8->VirtualSlot5(unk_00, ( unk_08 & 0x7fffffff ) * sizeof(T), 0x12);
        }
        unk_00 = 0;
        unk_04 = 0;
        unk_08 = 0x80000000;
    }
};

class UnkType_10e84ef0
{
public:
    void Unk_10e84ef0();

private:
    int unk_00;
    int unk_04;
    UnkType_10e84ef0_Array<UnkType_10e84ef0_Entry*> unk_08;
    UnkType_10e84ef0_Array<void*> unk_14;
};

// UnkType_10e84ef0::Unk_10e84ef0
void UnkType_10e84ef0::Unk_10e84ef0()
{
    int Count = unk_08.unk_04;

    for ( int Index = 0; Index < Count; Index++ )
    {
        GUnk_1131b3d8->VirtualSlot1(unk_14.unk_00[Index]);
        unk_08.unk_00[Index]->Unk_10e07450();
    }
    unk_14.Empty();
    unk_08.Empty();
}

// Destructor at VA 0x10e84f90: installs this class's vtable (VA 0x1114f358), calls the method at VA
// 0x10e84ef0, then destroys the arrays at 0x14 and 0x08 (each freeing its storage through the
// allocator unless the top bit of its capacity word is set) and the base part, whose inline
// destructor installs the vtable at VA 0x110c1d60. The class names are invented; the addresses are
// the binary's.

class UnkType_10e84f90_Root
{
public:
    // UnkType_10e84f90_Root::~UnkType_10e84f90_Root
    virtual ~UnkType_10e84f90_Root()
    {
    }
};

struct UnkType_10e84f90_Array
{
    int* unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e84f90_Array::~UnkType_10e84f90_Array
    // guess: frees the storage unless the top bit of the capacity
    // word marks it as not owned.
    ~UnkType_10e84f90_Array()
    {
        if ( ( unk_08 & 0x80000000 ) == 0 )
        {
            GUnk_1131b3d8->VirtualSlot5(unk_00, ( unk_08 & 0x7fffffff ) * sizeof(int), 0x12);
        }
    }
};

class UnkType_10e84f90 : public UnkType_10e84f90_Root
{
public:
    ~UnkType_10e84f90();

    void Unk_10e84ef0();

private:
    int unk_04;
    UnkType_10e84f90_Array unk_08;
    UnkType_10e84f90_Array unk_14;
};

// UnkType_10e84f90::~UnkType_10e84f90
UnkType_10e84f90::~UnkType_10e84f90()
{
    Unk_10e84ef0();
}
