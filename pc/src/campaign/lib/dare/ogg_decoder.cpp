// ogg_decoder.cpp -- functions at file offsets 0x7734b0 to 0x774740.

#include "dare_globals.h"

// File offset 0x7734b0, VA 0x110734b0: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_110734b0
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
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual ~UnkType_110734b0();
};

// Unk_110734b0
void Unk_110734b0(UnkType_110734b0** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x773980, VA 0x11073980: it returns -1 when the count at 0xc is set; otherwise it has
// the source object's method at VA 0x1105ef80 copy four words into a local and passes the local to
// the fourth virtual method, returning -1 when that fails and otherwise storing the source at 0x24
// and incrementing the count (returning 0). The class, method and member names are invented; the
// offsets and the callee's address are the binary's.

struct UnkType_11073980_Block
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_11073980_Source
{
public:
    void Unk_1105ef80(UnkType_11073980_Block* Block);
};

class UnkType_11073980
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual int VirtualSlot3(UnkType_11073980_Block* Block);

    int Unk_11073980(UnkType_11073980_Source* Source);

    int unk_4;
    int unk_8;
    int unk_c;
    unsigned char unk_10[0x24 - 0x10];
    UnkType_11073980_Source* unk_24;
};

// UnkType_11073980::Unk_11073980
int UnkType_11073980::Unk_11073980(UnkType_11073980_Source* Source)
{
    UnkType_11073980_Block Block;

    if ( unk_c != 0 )
    {
        return -1;
    }
    Source->Unk_1105ef80(&Block);
    if ( VirtualSlot3(&Block) == 0 )
    {
        return -1;
    }
    unk_24 = Source;
    unk_c++;
    return 0;
}

// File offset 0x7746e0, VA 0x110746e0: it allocates a 0x318-byte object through the allocator at VA
// 0x1105ee10 and constructs it with the constructor at VA 0x110734d0; it returns -1 when that
// fails. It stores the third argument at 0x4 and returns -1 when the object's sixth virtual method
// rejects the second argument (deleting the object through its virtual destructor); otherwise it
// stores the object through the first argument, stores the result of the function at VA 0x1105a980
// in the global at VA 0x1132eb50 and returns 0. The class and function names are invented; the
// offsets and the addresses are the binary's.

int Unk_1105a980();

class UnkType_110746e0
{
public:
    static void* operator new(unsigned int Size);

    UnkType_110746e0();

    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5(int Value);
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual ~UnkType_110746e0();

    int unk_4;
    unsigned char unk_8[0x318 - 0x8];
};

// Unk_110746e0
int Unk_110746e0(UnkType_110746e0** Object, int Value, int Owner)
{
    UnkType_110746e0* Created;

    Created = new UnkType_110746e0;
    if ( Created == 0 )
    {
        return -1;
    }
    Created->unk_4 = Owner;
    if ( Created->VirtualSlot5(Value) == 0 )
    {
        delete Created;
        return -1;
    }
    *Object = Created;
    GUnk_1132eb50 = Unk_1105a980();
    return 0;
}

// File offset 0x774740, VA 0x11074740: a destructor: it installs the vtable at VA 0x11177260, calls
// the method at VA 0x11073a70 when the word at 0x28 is set, and runs the base destructor at VA
// 0x1106f8d0. The class, method and member names are invented; the offsets and the addresses are
// the binary's.

class UnkType_11074740_Root
{
public:
    UnkType_11074740_Root();
    virtual ~UnkType_11074740_Root();
};

class UnkType_11074740_Base : public UnkType_11074740_Root
{
public:
    UnkType_11074740_Base();
    virtual ~UnkType_11074740_Base();

    unsigned char unk_4[0x20 - 0x4];
    int unk_20;
};

class UnkType_11074740 : public UnkType_11074740_Base
{
public:
    virtual ~UnkType_11074740();
    void Unk_11073a70();

    int unk_24;
    int unk_28;
};

// UnkType_11074740::~UnkType_11074740
UnkType_11074740::~UnkType_11074740()
{
    if ( unk_28 != 0 )
    {
        Unk_11073a70();
    }
}
