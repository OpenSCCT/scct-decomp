// object_globals.h -- the globals of this folder that nobody has named yet.
#ifndef CAMPAIGN_OBJECT_OBJECT_GLOBALS_H
#define CAMPAIGN_OBJECT_OBJECT_GLOBALS_H

// The global at VA 0x11230560, a pointer to an object whose virtual slot 0 takes a pointer. Name
// and type invented from its uses.

class UnkType_11230560
{
public:
    virtual void VirtualSlot0(void* Item);
};

extern UnkType_11230560* GUnk_11230560;

// The global object at VA 0x113120a8, whose member at VA 0x10cd9e20 takes a reference to a pointer.
// Name and type invented from its uses.

class UnkType_113120a8
{
public:
    void Unk_10cd9e20(void* const& Item);
};

extern UnkType_113120a8 GUnk_113120a8;

#endif
