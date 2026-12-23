// havok_globals.h -- the globals of this folder that nobody has named yet.
#ifndef CAMPAIGN_LIB_HAVOK_HAVOK_GLOBALS_H
#define CAMPAIGN_LIB_HAVOK_HAVOK_GLOBALS_H

// The global at VA 0x1116fe70: eight bytes copied as one value. Name and type invented from its
// uses.

struct UnkType_1116fe70
{
    int unk_0;
    int unk_4;
};

extern UnkType_1116fe70 GUnk_1116fe70;

// The global at VA 0x111cf3fc. Name and type invented from its uses.

extern int GUnk_111cf3fc;

// The global object at VA 0x111cf450. Only its address is used, passed by reference; its size is
// not recovered. Name and type invented.

class UnkType_111cf450
{
public:
    int unk_00;
};

extern UnkType_111cf450 GUnk_111cf450;

// The global at VA 0x111cf4cc. A count that a constructor increments; name and type invented.

extern int GUnk_111cf4cc;

// The global at VA 0x111cf4d0. A count that a constructor increments; name and type invented.

extern int GUnk_111cf4d0;

// The global at VA 0x111cf4e8. A count that a constructor increments; name and type invented.

extern int GUnk_111cf4e8;

// The global at VA 0x111cf4fc. A count that a constructor increments; name and type invented.

extern int GUnk_111cf4fc;

// The global at VA 0x1131b420: a flag that is set while the objects at VA 0x1131b424, 0x1131b438
// and 0x1131b43c are in use. Name and type invented from its uses.

extern bool GUnk_1131b420;

// The global at VA 0x1131b424: a pointer to a reference-counted object (count at 0x06, deleted
// through its virtual destructor when the count drops to zero). Name and type invented from its
// uses.

class UnkType_1131b424
{
public:
    virtual ~UnkType_1131b424();

    void Release()
    {
        if ( --unk_06 == 0 )
        {
            delete this;
        }
    }

    unsigned short unk_04;
    unsigned short unk_06;
};

extern UnkType_1131b424* GUnk_1131b424;

// The global at VA 0x1131b438: a pointer to a reference-counted object (count at 0x06, deleted
// through its virtual destructor when the count drops to zero). Name and type invented from its
// uses.

class UnkType_1131b438
{
public:
    virtual ~UnkType_1131b438();

    void Release()
    {
        if ( --unk_06 == 0 )
        {
            delete this;
        }
    }

    unsigned short unk_04;
    unsigned short unk_06;
};

extern UnkType_1131b438* GUnk_1131b438;

// The global at VA 0x1131b43c: a pointer to a reference-counted object (count at 0x06, deleted
// through its virtual destructor when the count drops to zero). Name and type invented from its
// uses.

class UnkType_1131b43c
{
public:
    virtual ~UnkType_1131b43c();

    void Release()
    {
        if ( --unk_06 == 0 )
        {
            delete this;
        }
    }

    unsigned short unk_04;
    unsigned short unk_06;
};

extern UnkType_1131b43c* GUnk_1131b43c;

// The global at VA 0x1131c09c. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c09c;
extern UnkType_1131c09c* GUnk_1131c09c;

// The global at VA 0x1131c0a4. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0a4;
extern UnkType_1131c0a4* GUnk_1131c0a4;

// The global at VA 0x1131c0ac. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0ac;
extern UnkType_1131c0ac* GUnk_1131c0ac;

// The global at VA 0x1131c0b4. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0b4;
extern UnkType_1131c0b4* GUnk_1131c0b4;

// The global at VA 0x1131c0b8. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0b8;
extern UnkType_1131c0b8* GUnk_1131c0b8;

// The global at VA 0x1131c0bc. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0bc;
extern UnkType_1131c0bc* GUnk_1131c0bc;

// The global at VA 0x1131c0c0. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0c0;
extern UnkType_1131c0c0* GUnk_1131c0c0;

// The global at VA 0x1131c0cc. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0cc;
extern UnkType_1131c0cc* GUnk_1131c0cc;

// The global at VA 0x1131c0d0. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0d0;
extern UnkType_1131c0d0* GUnk_1131c0d0;

// The global at VA 0x1131c0d4. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0d4;
extern UnkType_1131c0d4* GUnk_1131c0d4;

// The global at VA 0x1131c0d8. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0d8;
extern UnkType_1131c0d8* GUnk_1131c0d8;

// The global at VA 0x1131c0dc. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0dc;
extern UnkType_1131c0dc* GUnk_1131c0dc;

// The global at VA 0x1131c0e0. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0e0;
extern UnkType_1131c0e0* GUnk_1131c0e0;

// The global at VA 0x1131c0e4. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0e4;
extern UnkType_1131c0e4* GUnk_1131c0e4;

// The global at VA 0x1131c0e8. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0e8;
extern UnkType_1131c0e8* GUnk_1131c0e8;

// The global at VA 0x1131c0ec. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0ec;
extern UnkType_1131c0ec* GUnk_1131c0ec;

// The global at VA 0x1131c0f0. A pointer to the single instance of a class, created on first use;
// name and type invented.

class UnkType_1131c0f0;
extern UnkType_1131c0f0* GUnk_1131c0f0;

#endif
