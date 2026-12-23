// crypto_api.cpp -- functions at file offsets 0x5eb980 to 0x5ec260.

#include "ubi_globals.h"

// Free function at VA 0x10eeb980: when the global at VA 0x11321b2c is set, deletes the object it
// points to through its virtual destructor and clears the global. All names are invented.

// Unk_10eeb980
void Unk_10eeb980()
{
    if ( GUnk_11321b2c )
    {
        delete GUnk_11321b2c;
        GUnk_11321b2c = 0;
    }
}

// Stdcall function at VA 0x10eeba40: returns false for a null argument; otherwise calls the second
// virtual method of the argument and returns true. All names are invented.

class UnkType_10eeba40
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
};

// Unk_10eeba40
bool __stdcall Unk_10eeba40(UnkType_10eeba40* Object)
{
    if ( !Object )
    {
        return false;
    }
    Object->VirtualSlot1();
    return true;
}

// Free function at VA 0x10eebc10: when the global at VA 0x11321b30 is set, deletes the object it
// points to through its virtual destructor and clears the global. All names are invented.

// Unk_10eebc10
void Unk_10eebc10()
{
    if ( GUnk_11321b30 )
    {
        delete GUnk_11321b30;
        GUnk_11321b30 = 0;
    }
}

// Free function at VA 0x10eebeb0: when the global at VA 0x11321b34 is set, deletes the object it
// points to through its virtual destructor and clears the global. All names are invented.

// Unk_10eebeb0
void Unk_10eebeb0()
{
    if ( GUnk_11321b34 )
    {
        delete GUnk_11321b34;
        GUnk_11321b34 = 0;
    }
}

// Free function at VA 0x10eec0f0: when the global at VA 0x11321b38 is set, deletes the object it
// points to through its virtual destructor and clears the global. All names are invented.

// Unk_10eec0f0
void Unk_10eec0f0()
{
    if ( GUnk_11321b38 )
    {
        delete GUnk_11321b38;
        GUnk_11321b38 = 0;
    }
}

// Stdcall function at VA 0x10eec210: returns false for a null object; otherwise passes its second
// argument to the seventh virtual method of the object and returns that method's result. All names
// are invented.

class UnkType_10eec210
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual bool VirtualSlot6(int Value);
};

// Unk_10eec210
bool __stdcall Unk_10eec210(UnkType_10eec210* Object, int Value)
{
    if ( !Object )
    {
        return false;
    }
    return Object->VirtualSlot6(Value);
}

// Stdcall function at VA 0x10eec260: returns false for a null object; otherwise passes its second
// argument to the ninth virtual method of the object and returns true. All names are invented.

class UnkType_10eec260
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8(int Value);
};

// Unk_10eec260
bool __stdcall Unk_10eec260(UnkType_10eec260* Object, int Value)
{
    if ( !Object )
    {
        return false;
    }
    Object->VirtualSlot8(Value);
    return true;
}
