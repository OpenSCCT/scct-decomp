// session_option_items.cpp -- functions at file offsets 0x2729d0 to 0x274020.

#include "../core/allocator_global.h"

// Method at VA 0x10b729d0 taking three arguments, of which it reads the first: stores it plus 2 at
// 0x0c when the word at 0x04 is zero, else stores 0 for 0 and the value plus 1 otherwise; copies
// that to 0x1c of the object at 0x10 and, when that object's pointer at 0x08 is set, passes the
// word reached through it to virtual slot 9 (vtable offset 0x24); finally calls the method at VA
// 0x10b762a0 on the object at 0x08 when it is set. The class, member and method names are invented;
// the offsets, the slot and the address are the binary's.

class UnkType_10b729d0_18
{
public:
    unsigned char unk_00[0x12c];
    int unk_12c;
};

class UnkType_10b729d0_08
{
public:
    unsigned char unk_00[0x18];
    UnkType_10b729d0_18* unk_18;
};

class UnkType_10b729d0_10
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
    virtual void VirtualSlot9(int Value);

    int unk_04;
    UnkType_10b729d0_08* unk_08;
    unsigned char unk_0c[0x1c - 0x0c];
    int unk_1c;
};

class UnkType_10b729d0_Other
{
public:
    void Unk_10b762a0();
};

class UnkType_10b729d0
{
public:
    void Unk_10b729d0(int Value, int Second, int Third);

private:
    int unk_00;
    int unk_04;
    UnkType_10b729d0_Other* unk_08;
    int unk_0c;
    UnkType_10b729d0_10* unk_10;
};

// UnkType_10b729d0::Unk_10b729d0
void UnkType_10b729d0::Unk_10b729d0(int Value, int Second, int Third)
{
    if ( unk_04 )
    {
        if ( Value == 0 )
        {
            unk_0c = 0;
        }
        else
        {
            unk_0c = Value + 1;
        }
    }
    else
    {
        unk_0c = Value + 2;
    }
    UnkType_10b729d0_10* Child = unk_10;
    if ( Child )
    {
        Child->unk_1c = unk_0c;
        if ( Child->unk_08 )
        {
            Child->VirtualSlot9(Child->unk_08->unk_18->unk_12c);
        }
    }
    if ( unk_08 )
    {
        unk_08->Unk_10b762a0();
    }
}

// Method at VA 0x10b733d0 taking an object: clears the word at 0x18, empties the word array at 0x0c
// (count at 0x10, capacity at 0x14; data shrunk to nothing through virtual slot 1 of the allocator
// at VA 0x111c88a0, tagged L"FArray::INT"), passes the word reached through the object at 0x08 to
// this object's virtual slot 9 (vtable offset 0x24) when that object is set, then stores at 0x18
// the index of the first element equal to the argument's word at 0x50. The class, member and method
// names are invented; the offsets, the slot and the string are the binary's.

class UnkType_10b733d0_18
{
public:
    unsigned char unk_00[0x12c];
    int unk_12c;
};

class UnkType_10b733d0_08
{
public:
    unsigned char unk_00[0x18];
    UnkType_10b733d0_18* unk_18;
};

class UnkType_10b733d0_Array
{
public:
    void UnkEmpty()
    {
        unk_04 = 0;
        unk_08 = 0;
        unk_00 = (int*)GUnk_111c88a0->Realloc(unk_00, 0, L"FArray::INT");
    }

    int* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b733d0_Other
{
public:
    unsigned char unk_00[0x50];
    int unk_50;
};

class UnkType_10b733d0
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
    virtual void VirtualSlot9(int Value);

    void Unk_10b733d0(UnkType_10b733d0_Other* Other);

private:
    int unk_04;
    UnkType_10b733d0_08* unk_08;
    UnkType_10b733d0_Array unk_0c;
    int unk_18;
};

// UnkType_10b733d0::Unk_10b733d0
void UnkType_10b733d0::Unk_10b733d0(UnkType_10b733d0_Other* Other)
{
    unk_18 = 0;
    unk_0c.UnkEmpty();
    if ( unk_08 )
    {
        VirtualSlot9(unk_08->unk_18->unk_12c);
    }
    for ( int Index = 0; Index < unk_0c.unk_04; Index++ )
    {
        if ( unk_0c.unk_00[Index] == Other->unk_50 )
        {
            unk_18 = Index;
            return;
        }
    }
}

// A member function at VA 0x10b735e0 that returns, by value, a string built from the wide-character
// array at 0x0c (constructor at VA 0x1090ba00). The destructor at VA 0x1090ba70 names the string
// class. The class, method and member names are invented; the offsets and addresses are the
// binary's.

class UnkType_1090ba00
{
public:
    UnkType_1090ba00(const unsigned short* Text);
    UnkType_1090ba00(const UnkType_1090ba00& Other);
    ~UnkType_1090ba00();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b735e0
{
public:
    UnkType_1090ba00 Unk_10b735e0();

private:
    int unk_00;
    int unk_04;
    int unk_08;
    unsigned short unk_0c[16];
};

// UnkType_10b735e0::Unk_10b735e0
UnkType_1090ba00 UnkType_10b735e0::Unk_10b735e0()
{
    return unk_0c;
}

// Destructor at VA 0x10b73640 of a class with a vtable (VA 0x110e7188): destroys the dynamic array
// at 0x0c (contents removed through the method at VA 0x10929170, element size 4; data freed through
// slot 2 of the allocator at VA 0x111c88a0; three words cleared); then its base class's inline
// destructor stores that class's vtable (VA 0x110e6f2c). The class, member and method names are
// invented; the offsets and the addresses are the binary's.

class UnkType_10b73640_Base
{
public:
    virtual ~UnkType_10b73640_Base()
    {
    }

private:
    int unk_04;
    int unk_08;
};

class UnkType_10b73640_Array
{
public:
    ~UnkType_10b73640_Array()
    {
        Unk_10929170(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10929170(int Index, int Count, int ElementSize);

    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b73640 : public UnkType_10b73640_Base
{
public:
    virtual ~UnkType_10b73640();

private:
    UnkType_10b73640_Array unk_0c;
};

// UnkType_10b73640::~UnkType_10b73640
UnkType_10b73640::~UnkType_10b73640()
{
}

// A member function at VA 0x10b74020 that returns, by value, a string built from the wide-character
// array at 0x0c (constructor at VA 0x1090ba00). The destructor at VA 0x1090ba70 names the string
// class. The class, method and member names are invented; the offsets and addresses are the
// binary's.

class UnkType_10b74020
{
public:
    UnkType_1090ba00 Unk_10b74020();

private:
    int unk_00;
    int unk_04;
    int unk_08;
    unsigned short unk_0c[16];
};

// UnkType_10b74020::Unk_10b74020
UnkType_1090ba00 UnkType_10b74020::Unk_10b74020()
{
    return unk_0c;
}
