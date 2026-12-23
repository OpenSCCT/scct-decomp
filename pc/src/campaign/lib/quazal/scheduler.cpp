// scheduler.cpp -- functions at file offsets 0x48b690 to 0x48e8a0.

#include "quazal_globals.h"

// Constructor at VA 0x10d8b690 of a polymorphic class whose vtable is at VA 0x1113cdec; runs the
// base constructor at VA 0x10dbf2c0 and sets the dword at offset 0x20 to 0. All names are invented.

class UnkType_10d8b690_Base
{
public:
    UnkType_10d8b690_Base();
    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x1c];
};

class UnkType_10d8b690 : public UnkType_10d8b690_Base
{
public:
    UnkType_10d8b690();
    virtual void VirtualSlot0();

private:
    int unk_20;
};

// UnkType_10d8b690::UnkType_10d8b690
UnkType_10d8b690::UnkType_10d8b690()
{
    unk_20 = 0;
}

// Thiscall at VA 0x10d8d040: passes its pointer argument by reference to the method at VA
// 0x10d8cdc0 of the member at offset 0x6c, then calls the third virtual method of the object it
// points to. All names are invented.

class UnkType_10d8d040_Obj
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
};

class UnkType_10d8cdc0
{
public:
    void Unk_10d8cdc0(UnkType_10d8d040_Obj* const& Object);
};

class UnkType_10d8d040
{
public:
    void Unk_10d8d040(UnkType_10d8d040_Obj* Object);

private:
    unsigned char unk_00[0x6c];
    UnkType_10d8cdc0 unk_6c;
};

// UnkType_10d8d040::Unk_10d8d040
void UnkType_10d8d040::Unk_10d8d040(UnkType_10d8d040_Obj* Object)
{
    unk_6c.Unk_10d8cdc0(Object);
    Object->VirtualSlot2();
}

// Thiscall method at VA 0x10d8e2c0. After a first call of its method at 0x10d8de20 it repeats,
// while holding its lock object at 0x20 (skipped while the flag at 0x1131a67c is set): take the
// next item from 0x10d8d180 and hand it with the address of the 64-bit argument to 0x10d8e090, or,
// with no item, stop once 0x10d8de20 returns false; stop also once 0x10d8bef0 returns 0 for the
// argument. The class, method and parameter names are invented.

class UnkType_10d8e2c0
{
public:
    void Unk_10d8e2c0(unsigned __int64 Time);
    bool Unk_10d8de20();
    void* Unk_10d8d180();
    void Unk_10d8e090(void* Item, unsigned __int64* Time);
    int Unk_10d8bef0(unsigned __int64 Time);

private:
    unsigned char unk_0[0x20];
    UnkType_1131a678 unk_20;
};

// UnkType_10d8e2c0::Unk_10d8e2c0
void UnkType_10d8e2c0::Unk_10d8e2c0(unsigned __int64 Time)
{
    bool bMore = true;
    void* Item;
    UnkType_1131a678* Lock;

    Unk_10d8de20();
    Lock = &unk_20;
    do
    {
        if ( !GUnk_1131a67c )
        {
            Lock->Unk_10d8b2f0();
        }
        Item = Unk_10d8d180();
        if ( Item )
        {
            Unk_10d8e090(Item, &Time);
        }
        else if ( !Unk_10d8de20() )
        {
            bMore = false;
        }
        if ( !Unk_10d8bef0(Time) )
        {
            bMore = false;
        }
        if ( !GUnk_1131a67c )
        {
            Lock->Unk_10d8b300();
        }
    }
    while ( bMore );
}

// Function at VA 0x10d8e8a0. While the flag at 0x111ca734 is clear it only passes its argument to
// the function at 0x10d8e7e0. Otherwise it saves the value returned by 0x10d98f30, and for every
// index from 0 to the count returned by 0x10d98d50 that 0x10d98e80 accepts, selects the index
// (0x10d98ef0) and calls 0x10d8e7e0 with its argument; it then selects the saved value again. The
// function and parameter names are invented.

void Unk_10d8e7e0(int Value);

unsigned int Unk_10d98f30();

unsigned int Unk_10d98d50();

bool Unk_10d98e80(unsigned int Index);

void Unk_10d98ef0(unsigned int Index);

// Unk_10d8e8a0
void Unk_10d8e8a0(int Value)
{
    unsigned int Saved;
    unsigned int Count;
    unsigned int Index;

    if ( !GUnk_111ca734 )
    {
        Unk_10d8e7e0(Value);
        return;
    }
    Saved = Unk_10d98f30();
    Count = Unk_10d98d50();
    for ( Index = 0; Index <= Count; Index++ )
    {
        if ( Unk_10d98e80(Index) )
        {
            Unk_10d98ef0(Index);
            Unk_10d8e7e0(Value);
        }
    }
    Unk_10d98ef0(Saved);
}
