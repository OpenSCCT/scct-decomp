// quazal_globals.h -- the globals of this folder that nobody has named yet.
#ifndef CAMPAIGN_LIB_QUAZAL_QUAZAL_GLOBALS_H
#define CAMPAIGN_LIB_QUAZAL_QUAZAL_GLOBALS_H

#include "unidentified_globals.h"

// The global at VA 0x111ca734. A byte flag. Name and type invented from its uses.

extern bool GUnk_111ca734;

// The global at VA 0x111ca7c8: a count of slots, -1 until the function at VA 0x10974200 sets it.
// Name and type invented from its uses.

extern unsigned int GUnk_111ca7c8;

// The global at VA 0x111cdd60: an unsigned setting that starts at 2000, reset to 2000 by the setup
// at VA 0x10df08c0. Name and type invented from its uses.

extern unsigned int GUnk_111cdd60;

// The global at VA 0x111cdd64: an unsigned setting that starts at 10, reset to 10 by the setup at
// VA 0x10df08c0. Name and type invented from its uses.

extern unsigned int GUnk_111cdd64;

// The global at VA 0x111cdd68: an unsigned setting that starts at 10, reset to 10 by the setup at
// VA 0x10df08c0; the setter at VA 0x10df0900 refuses zero. Name and type invented from its uses.

extern unsigned int GUnk_111cdd68;

// The global object at VA 0x1131a5f4. Name and type invented from its uses.

class UnkType_10d7cfe0
{
public:
    void Unk_10d7cfe0(int Value);
};

extern UnkType_10d7cfe0 GUnk_1131a5f4;

// The global at VA 0x1131a678. An object whose two methods at 0x10d8b2f0 and 0x10d8b300 bracket
// short updates of shared state. Names and type invented from its uses.

class UnkType_1131a678
{
public:
    void Unk_10d8b2f0();
    void Unk_10d8b300();
};

extern UnkType_1131a678 GUnk_1131a678;

// The global at VA 0x1131a67c. A byte flag: while it is set, the callers skip the calls on the
// object at 0x1131a678. Name and type invented from its uses.

extern bool GUnk_1131a67c;

// The global at VA 0x1131a698. Name and type invented from its uses.

extern int GUnk_1131a698;

// The pointer at VA 0x1131a6b0, freed with operator delete. Name and type invented from its uses.

struct UnkType_1131a6b0
{
    int unk_00;
};

extern UnkType_1131a6b0* GUnk_1131a6b0;

// The object pointer at VA 0x1131a6b8. Name and type invented from its uses.

class UnkType_1131a6b8
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Value);
};

extern UnkType_1131a6b8* GUnk_1131a6b8;

// The global object at VA 0x1131a6cc. Name and type invented from its uses.

extern UnkType_10d976f0 GUnk_1131a6cc;

// The global at VA 0x1131a6d4. A lock object bracketing updates of the table at 0x1131a6d8. Name
// and type invented from its uses.

extern UnkType_1131a678 GUnk_1131a6d4;

// The global at VA 0x1131a6f0. A table whose method at 0x10d97620 returns the word stored for a
// key, keyed by the value of 0x10dbfa10. Name and type invented from its uses.

class UnkType_1131a6f0
{
public:
    unsigned int& Unk_10d97620(const unsigned int& Key);

private:
    int unk_0;
    int unk_4;
    int unk_8;
};

extern UnkType_1131a6f0 GUnk_1131a6f0;

// The global at VA 0x1131a6d8, a table of the same kind as the one at 0x1131a6f0. Name and type
// invented from its uses.

extern UnkType_1131a6f0 GUnk_1131a6d8;

// The global object at VA 0x1131a6e4. Name and type invented from its uses.

extern UnkType_10d976f0 GUnk_1131a6e4;

// The global at VA 0x1131a6ec. A lock object bracketing updates of the table at 0x1131a6f0. Name
// and type invented from its uses.

extern UnkType_1131a678 GUnk_1131a6ec;

// The global object at VA 0x1131a714. Name and type invented from its uses.

class UnkType_1131a714_Item
{
public:
    void Unk_10dc2140(int Value);
};

class UnkType_1131a714
{
public:
    UnkType_1131a714_Item* Unk_10d97e40();
};

extern UnkType_1131a714 GUnk_1131a714;

// The global object at VA 0x1131a730. Name and type invented from its uses.

class UnkType_1131a730
{
public:
    void Unk_10dc73d0(int Value);
    void Unk_10dc74f0(int Value);
};

extern UnkType_1131a730 GUnk_1131a730;

// The global at VA 0x1131b110. Name and type invented from its uses; the method at 0x10961930 takes
// a kind and a value and returns a pointer.

class UnkType_10961930
{
public:
    void* Unk_10961930(int Kind, int Value);
};

extern UnkType_10961930 GUnk_1131b110;

// The global at VA 0x1131b150. A flag; while it is set, the stream writers pass every value through
// 0x10d98170 before writing it. Name and type invented from its uses.

extern bool GUnk_1131b150;

// The global at VA 0x1131b154. Name and type invented from its uses.

extern int GUnk_1131b154;

// The global at VA 0x1131b17c. Name and type invented from its uses; it caches the performance
// counter frequency.

extern __int64 GUnk_1131b17c;

// The global at VA 0x1131b184. Name and type invented from its uses; it is set once the frequency
// at 0x1131b17c is read.

extern bool GUnk_1131b184;

// The global at VA 0x1131b194. Name and type invented from its uses.

extern int GUnk_1131b194;

// The global at VA 0x1131b198. Name and type invented from its uses; the class destructor is at
// 0x10db3b10.

class UnkType_1131b198
{
public:
    int unk_0;

    ~UnkType_1131b198();
};

extern UnkType_1131b198* GUnk_1131b198;

// The global at VA 0x1131b19c. Name and type invented from its uses.

extern int GUnk_1131b19c;

// The global at VA 0x1131b1a0. A 4-byte key, copied by value into the references built from it.
// Name and type invented from its uses.

struct UnkType_1131b1a0
{
    UnkType_1131b1a0(const UnkType_1131b1a0& Other) : unk_0(Other.unk_0) {}

    int unk_0;
};

extern UnkType_1131b1a0 GUnk_1131b1a0;

// The global at VA 0x1131b1e8. Name and type invented from its uses; it points to an array of
// object pointers.

extern void** GUnk_1131b1e8;

// The global at VA 0x1131b1ec. Name and type invented from its uses.

extern void* GUnk_1131b1ec;

// The global at VA 0x1131b1fc. Name and type invented from its uses.

extern int GUnk_1131b1fc;

// The global at VA 0x1131b278. Name and type invented from its uses; it holds the object built by
// the constructor at 0x10dc3340.

extern void* GUnk_1131b278;

// The global at VA 0x1131b2ac. Name and type invented from its uses.

extern int GUnk_1131b2ac;

// The global at VA 0x1131b2b8. Name and type invented from its uses.

extern void** GUnk_1131b2b8;

// The global at VA 0x1131b2bc. Name and type invented from its uses.

extern void* GUnk_1131b2bc;

// The global at VA 0x1131b384. Name and type invented from its uses.

class UnkType_1131b384;
extern UnkType_1131b384* GUnk_1131b384;

// The global at VA 0x1131b388. Name and type invented from its uses.

class UnkType_1131b388;
extern UnkType_1131b388* GUnk_1131b388;

// The global at VA 0x1131b3ac. Name and type invented from its uses.

class UnkType_1131b3ac;
extern UnkType_1131b3ac* GUnk_1131b3ac;

// The global at VA 0x1131b3b8: a pointer to an array of pointers, indexed by the value the function
// at VA 0x10d98f30 returns. Name and type invented from its uses.

extern void** GUnk_1131b3b8;

// The global at VA 0x1131b3bc: a pointer used in place of an entry of the array at VA 0x1131b3b8
// when the index is zero. Name and type invented from its uses.

extern void* GUnk_1131b3bc;

#endif
