// hk_xml_writer.cpp -- functions at file offsets 0x6eedf0 to 0x6efe70.

#include "havok_globals.h"
#include "memory_global.h"

// Destructor at VA 0x10feedf0 of a class whose vtable is at VA 0x1116fdd8: decrements the 16-bit
// reference counts at 0x06 of the objects at 0x08 and 0x0c and deletes each through its virtual
// destructor when its count reaches zero; the base class (vtable at VA 0x110c1d60) has an empty
// destructor. The class and member names are invented; the offsets and addresses are the binary's.

class UnkType_110c1d60_6eedf0
{
public:
    virtual ~UnkType_110c1d60_6eedf0()
    {
    }

    // guess: drops one reference and deletes the object when none remain.
    void Release()
    {
        if ( --unk_6 == 0 )
        {
            delete this;
        }
    }

    unsigned short unk_4;
    unsigned short unk_6;
};

class UnkType_10feedf0 : public UnkType_110c1d60_6eedf0
{
public:
    virtual ~UnkType_10feedf0();

private:
    UnkType_110c1d60_6eedf0* unk_8;
    UnkType_110c1d60_6eedf0* unk_c;
};

// UnkType_10feedf0::~UnkType_10feedf0
UnkType_10feedf0::~UnkType_10feedf0()
{
    unk_8->Release();
    unk_c->Release();
}

// Thiscall method at VA 0x10fef1e0: copies the XML declaration string into a local buffer and
// passes the buffer and its length without the terminator to virtual slot 2 (vtable offset 0x08) of
// the object at 0x08. guess: the object is an output stream and slot 2 writes bytes. The class,
// method and member names are invented; the offsets and the string are the binary's.

class UnkType_10fef1e0_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2(const char* Data, int Length);
};

class UnkType_10fef1e0
{
public:
    void Unk_10fef1e0();

private:
    unsigned char unk_0[0x8];
    UnkType_10fef1e0_Target* unk_8;
};

// UnkType_10fef1e0::Unk_10fef1e0
void UnkType_10fef1e0::Unk_10fef1e0()
{
    char Declaration[] = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>";

    unk_8->VirtualSlot2(Declaration, sizeof(Declaration) - 1);
}

// Thiscall method at VA 0x10fef280: copies the eight-byte global at VA 0x1116fe70 into a local and
// passes its address and 7 to virtual slot 2 of the object at 0x08. The class, method, member and
// global names are invented; the offsets and addresses are the binary's.

class UnkType_10fef280_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2(UnkType_1116fe70* Value, int Kind);
};

class UnkType_10fef280
{
public:
    void Unk_10fef280();

private:
    int unk_00;
    int unk_04;
    UnkType_10fef280_Target* unk_08;
};

// UnkType_10fef280::Unk_10fef280
void UnkType_10fef280::Unk_10fef280()
{
    UnkType_1116fe70 Value = GUnk_1116fe70;

    unk_08->VirtualSlot2(&Value, 7);
}

// Constructor at VA 0x10fefe70 of a class whose vtable is at VA 0x1116fdd8, derived from the
// reference-counted root class (vtable VA 0x110c1d60; size kept at 0x04, 16-bit count at 0x06,
// starting at one). It keeps its first argument at 0x08 and its third at 0x10, takes a reference to
// the first and, when the second is set, keeps it at 0x0c and takes a reference to it; otherwise it
// creates a 0x0c-byte object with the constructor at VA 0x10e06190, allocated with tag 5 from the
// allocator at VA 0x1131b3d8, and keeps that. The class, method and member names are invented; the
// offsets and addresses are the binary's.

class UnkType_110c1d60_6efe70
{
public:
    UnkType_110c1d60_6efe70()
    {
        unk_6 = 1;
    }

    virtual ~UnkType_110c1d60_6efe70()
    {
    }

    // guess: allocates the object with a tag and keeps its size at 0x04 for operator delete.
    void* operator new(unsigned int Size, int Tag)
    {
        UnkType_110c1d60_6efe70* Object;

        Object = (UnkType_110c1d60_6efe70*)GUnk_1131b3d8->VirtualSlot4(Size, Tag);
        Object->unk_4 = (unsigned short)Size;
        return Object;
    }

    // guess: takes one reference.
    void AddRef()
    {
        unk_6++;
    }

    unsigned short unk_4;
    unsigned short unk_6;
};

class UnkType_10fefe70_Member : public UnkType_110c1d60_6efe70
{
public:
    UnkType_10fefe70_Member();

private:
    int unk_8;
};

class UnkType_10fefe70 : public UnkType_110c1d60_6efe70
{
public:
    UnkType_10fefe70(UnkType_110c1d60_6efe70* First, UnkType_110c1d60_6efe70* Second, int Third);
    virtual ~UnkType_10fefe70();

private:
    UnkType_110c1d60_6efe70* unk_8;
    UnkType_110c1d60_6efe70* unk_c;
    int unk_10;
};

// UnkType_10fefe70::UnkType_10fefe70
UnkType_10fefe70::UnkType_10fefe70(UnkType_110c1d60_6efe70* First,
                                   UnkType_110c1d60_6efe70* Second, int Third)
    : unk_8(First), unk_10(Third)
{
    unk_8->AddRef();
    if ( Second )
    {
        unk_c = Second;
        unk_c->AddRef();
    }
    else
    {
        unk_c = new(5) UnkType_10fefe70_Member();
    }
}
