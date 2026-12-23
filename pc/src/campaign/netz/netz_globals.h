// netz_globals.h -- the globals of this folder that nobody has named yet.
#ifndef CAMPAIGN_NETZ_NETZ_GLOBALS_H
#define CAMPAIGN_NETZ_NETZ_GLOBALS_H

// The global at VA 0x110dc79c. Name and type invented from its uses.

extern int GUnk_110dc79c;

// The global at VA 0x111f5554. Name and type invented from its uses.

extern void* GUnk_111f5554;

// The global at VA 0x111f555c, a Win32 critical section. Name invented from its uses.

struct _RTL_CRITICAL_SECTION;
extern _RTL_CRITICAL_SECTION GUnk_111f555c;

// The global at VA 0x111f559c. Name and type invented from its uses.

extern void* GUnk_111f559c;

// The global at VA 0x111f55a8. Name and type invented from its uses.

extern void* GUnk_111f55a8;

// The global at VA 0x111f55ac. Name and type invented from its uses.

extern int GUnk_111f55ac;

// The global at VA 0x111f55c4: a pointer to a 0x68-byte object with a virtual destructor in slot 0,
// the constructor at VA 0x10aa3cf0 and the method at VA 0x10aa3d60. Names and types invented from
// its uses.

class UnkType_111f55c4
{
public:
    UnkType_111f55c4();
    virtual ~UnkType_111f55c4();
    void Unk_10aa3d60(int Value, int Flag);

private:
    unsigned char unk_04[0x64];
};

extern UnkType_111f55c4* GUnk_111f55c4;

// The global at VA 0x111f55cc. Name and type invented from its uses.

extern int GUnk_111f55cc;

// The global at VA 0x111f55d8, a pointer to an object. Name and type invented from its uses.

class UnkType_111f55d8;
extern UnkType_111f55d8* GUnk_111f55d8;

// The global at VA 0x111f55ec. Name and type invented from its uses.

extern int GUnk_111f55ec;

// The global at VA 0x111f55f0. Name and type invented from its uses.

extern int GUnk_111f55f0;

// The global at VA 0x111f5630. Name and type invented from its uses.

class UnkType_111f5630
{
public:
    void Unk_1095c6d0(void* Value);
};

extern UnkType_111f5630 GUnk_111f5630;

// The global at VA 0x111f5f08, an array of pointers to objects (data at 0x00, count at 0x04,
// capacity at 0x08). Names and types invented from its uses.

class UnkType_111f5f08_Item
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
};

class UnkType_111f5f08
{
public:
    UnkType_111f5f08_Item** unk_00;
    int unk_04;
    int unk_08;
};

extern UnkType_111f5f08 GUnk_111f5f08;

// The global at VA 0x111fa6d0. Name and type invented from its uses.

extern int GUnk_111fa6d0;

// The global at VA 0x111fa6d4. Name and type invented from its uses.

extern int GUnk_111fa6d4;

// The global at VA 0x111fa6d8. Name and type invented from its uses.

extern int GUnk_111fa6d8;

// The global at VA 0x112238a4, a Win32 critical section: it is passed to EnterCriticalSection and
// LeaveCriticalSection. The name is invented.

extern _RTL_CRITICAL_SECTION GUnk_112238a4;

#endif
