// game_engine.cpp -- functions at file offsets 0x140480 to 0x1431c0.

#include "../core/allocator_global.h"

// File offset 0x140480, VA 0x10a40480: guess: adds a pointer to an array unless the array already
// holds it, growing the array through the allocator at VA 0x111c88a0 (tag "FArray") when it is
// full. The class, function, parameter and member names are invented; the offset and the bytes are
// the binary's.

class UnkType_10a40480_Item;

class UnkType_10a40480
{
public:
    UnkType_10a40480_Item** Data;
    int ArrayNum;
    int ArrayMax;
};

// Unk_10a40480
void Unk_10a40480(UnkType_10a40480_Item* Item, UnkType_10a40480& Array)
{
    for ( int i = 0; i < Array.ArrayNum; i++ )
    {
        if ( Array.Data[i] == Item )
        {
            return;
        }
    }
    int Index = Array.ArrayNum++;
    if ( Array.ArrayNum > Array.ArrayMax )
    {
        Array.ArrayMax = Array.ArrayNum + 3 * Array.ArrayNum / 8 + 2;
        Array.Data = (UnkType_10a40480_Item**)GUnk_111c88a0->Realloc(Array.Data,
            Array.ArrayMax * sizeof(UnkType_10a40480_Item*), L"FArray");
    }
    Array.Data[Index] = Item;
}

// File offset 0x1404f0, VA 0x10a404f0: it takes the object at offset 0x6c of its first argument;
// unless that object is missing, is the first entry of its third argument, has bit 0x1 set at
// offset 0x28 or is already in the pointer array its second argument refers to, it recurses on that
// object and then passes it and the array to the function at VA 0x10a40480. It has no this pointer.
// The function and member names are invented; the offset and the bytes are the binary's.

class UnkType_10a404f0_Node
{
public:
    unsigned char unk_0[0x28];
    int unk_28;
    unsigned char unk_2c[0x6c - 0x2c];
    UnkType_10a404f0_Node* unk_6c;
};

struct UnkType_10a404f0_Array
{
    UnkType_10a404f0_Node** Data;
    int ArrayNum;
};

void Unk_10a40480(UnkType_10a404f0_Node* Node, UnkType_10a404f0_Array& Array);

// Unk_10a404f0
void Unk_10a404f0(UnkType_10a404f0_Node* Node, UnkType_10a404f0_Array& Array,
    UnkType_10a404f0_Array& Stop)
{
    UnkType_10a404f0_Node* Next = Node->unk_6c;
    if ( Next && Next != Stop.Data[0] && !( Next->unk_28 & 1 ) )
    {
        for ( int i = 0; i < Array.ArrayNum; i++ )
        {
            if ( Array.Data[i] == Next )
            {
                return;
            }
        }
        Unk_10a404f0(Next, Array, Stop);
        Unk_10a40480(Next, Array);
    }
}

// File offset 0x143120, VA 0x10a43120: a constructor: it runs the middle class's constructor at VA
// 0x10a3b0d0, installs its virtual tables at offsets 0 and 0x28, constructs the member at offset
// 0x184 from an empty string (constructor at VA 0x10ad2120), clears three flags at 0x1cc, creates
// the helper at 0x1d4 (allocated through the allocator at VA 0x111c88a0 with the tag "ProfileMgr",
// constructor at VA 0x10ae9780) for itself, and sets the members at 0x1d8 to -1 and 0xb4 to zero.
// Its class is the one destroyed by the destructor at VA 0x10a431c0. The class and member names are
// invented; the offset and the bytes are the binary's.

inline void* operator new(unsigned int Size, const unsigned short* Tag)
{
    return GUnk_111c88a0->Malloc(Size, Tag);
}

class UnkType_10a43120_Object
{
public:
    virtual ~UnkType_10a43120_Object();

    unsigned char unk_4[0x28 - 0x4];
};

class UnkType_10a43120_Interface
{
public:
    virtual void Malloc();
};

class UnkType_10a43120_Middle : public UnkType_10a43120_Object, public UnkType_10a43120_Interface
{
public:
    unsigned char unk_2c[0xb4 - 0x2c];
    int unk_b4;
    unsigned char unk_b8[0x184 - 0xb8];

    UnkType_10a43120_Middle();
    virtual ~UnkType_10a43120_Middle();
};

class UnkType_10a43120_Member
{
public:
    unsigned char unk_0[0x48];

    UnkType_10a43120_Member(const unsigned short* Text);
    ~UnkType_10a43120_Member();
};

class UnkType_10a43120;

class UnkType_10a43120_Helper
{
public:
    void* unk_0;

    UnkType_10a43120_Helper(UnkType_10a43120* Owner);
};

class UnkType_10a43120 : public UnkType_10a43120_Middle
{
public:
    UnkType_10a43120_Member unk_184;
    unsigned int unk_1cc_0 : 4;
    unsigned int unk_1cc_4 : 1;
    unsigned int unk_1cc_5 : 1;
    unsigned int unk_1cc_6 : 1;
    unsigned char unk_1d0[0x1d4 - 0x1d0];
    UnkType_10a43120_Helper* unk_1d4;
    int unk_1d8;

    UnkType_10a43120();
    virtual ~UnkType_10a43120();
};

// UnkType_10a43120::UnkType_10a43120
UnkType_10a43120::UnkType_10a43120()
    : unk_184(L"")
{
    unk_1cc_4 = 0;
    unk_1cc_5 = 0;
    unk_1cc_6 = 0;
    unk_1d4 = new(L"ProfileMgr") UnkType_10a43120_Helper(this);
    unk_1d8 = -1;
    unk_b4 = 0;
}

// File offset 0x1431c0, VA 0x10a431c0: a destructor of a class three levels above the object base:
// each level installs its virtual tables at offsets 0 and 0x28 and calls the base's method at VA
// 0x10cd7a30. The most derived level destroys its member at offset 0x184 (destructor at VA
// 0x10a064f0), the middle level its strings at offsets 0xe0 and 0xd4 (destructor at VA 0x1090ba70),
// and the last runs the base destructor at VA 0x10cdc460. The class and member names are invented;
// the offset and the bytes are the binary's.

class UnkType_10a431c0_Object
{
public:
    virtual ~UnkType_10a431c0_Object();

    void Unk_10cd7a30();

    unsigned char unk_4[0x28 - 0x4];
};

class UnkType_10a431c0_Interface
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10a431c0_Base : public UnkType_10a431c0_Object, public UnkType_10a431c0_Interface
{
public:
    unsigned char unk_2c[0xd4 - 0x2c];

    virtual ~UnkType_10a431c0_Base()
    {
        Unk_10cd7a30();
    }
};

class UnkType_10a431c0_String
{
public:
    void* unk_0;
    int unk_4;
    int unk_8;

    ~UnkType_10a431c0_String();
};

class UnkType_10a431c0_Middle : public UnkType_10a431c0_Base
{
public:
    UnkType_10a431c0_String unk_d4;
    UnkType_10a431c0_String unk_e0;
    unsigned char unk_ec[0x184 - 0xec];

    virtual ~UnkType_10a431c0_Middle()
    {
        Unk_10cd7a30();
    }
};

class UnkType_10a431c0_Member
{
public:
    int unk_0;

    ~UnkType_10a431c0_Member();
};

class UnkType_10a431c0 : public UnkType_10a431c0_Middle
{
public:
    UnkType_10a431c0_Member unk_184;

    virtual ~UnkType_10a431c0();
};

// UnkType_10a431c0::~UnkType_10a431c0
UnkType_10a431c0::~UnkType_10a431c0()
{
    Unk_10cd7a30();
}
