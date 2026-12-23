// list_item_handler_array.cpp -- functions at file offsets 0x276120 to 0x2762d0.

#include "../core/allocator_global.h"

// Method at VA 0x10b76120: deletes every object in the pointer array at 0x04 (count at 0x08)
// through its virtual destructor, then clears the count and capacity and shrinks the array to
// nothing through the allocator at VA 0x111c88a0, tagged L"FArray". The class, member and method
// names are invented; the offsets are the binary's.

class UnkType_10b76120_Item
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual ~UnkType_10b76120_Item();
};

class UnkType_10b76120_Owner
{
public:
    void Unk_10b76120();

private:
    int unk_00;
    UnkType_10b76120_Item** unk_04;
    int unk_08;
    int unk_0c;
};

// UnkType_10b76120_Owner::Unk_10b76120
void UnkType_10b76120_Owner::Unk_10b76120()
{
    for ( int Index = 0; Index < unk_08; Index++ )
    {
        delete unk_04[Index];
    }
    unk_08 = 0;
    unk_0c = 0;
    unk_04 = (UnkType_10b76120_Item**)GUnk_111c88a0->Realloc(unk_04, 0, L"FArray");
}

// Destructor at VA 0x10b76250 of a class with a vtable (VA 0x110e74cc): calls the method at VA
// 0x10b76120, then destroys the dynamic array at 0x04 (contents removed through the method at VA
// 0x10b75d00, element size 4; data freed through slot 2 of the allocator at VA 0x111c88a0; three
// words cleared). The class, member and method names are invented; the offsets and the addresses
// are the binary's.

class UnkType_10b76250_Array
{
public:
    ~UnkType_10b76250_Array()
    {
        Unk_10b75d00(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10b75d00(int Index, int Count, int ElementSize);

    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b76250
{
public:
    virtual ~UnkType_10b76250();

    void Unk_10b76120();

private:
    UnkType_10b76250_Array unk_04;
};

// UnkType_10b76250::~UnkType_10b76250
UnkType_10b76250::~UnkType_10b76250()
{
    Unk_10b76120();
}

// A member function at VA 0x10b762d0 that stores this in the pointer at 0x08 of the object its
// argument points to and passes a reference to the argument to the member at VA 0x10b761c0 of the
// object at 0x04. The class, method and member names are invented; the offsets and addresses are
// the binary's.

class UnkType_10b762d0;

class UnkType_10b762d0_Item
{
public:
    int unk_00;
    int unk_04;
    UnkType_10b762d0* unk_08;
};

class UnkType_10b761c0
{
public:
    void Unk_10b761c0(UnkType_10b762d0_Item* const& Item);
};

class UnkType_10b762d0
{
public:
    void Unk_10b762d0(UnkType_10b762d0_Item* Item);

private:
    int unk_00;
    UnkType_10b761c0 unk_04;
};

// UnkType_10b762d0::Unk_10b762d0
void UnkType_10b762d0::Unk_10b762d0(UnkType_10b762d0_Item* Item)
{
    Item->unk_08 = this;
    unk_04.Unk_10b761c0(Item);
}
