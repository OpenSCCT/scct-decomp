// hk_importer.cpp -- functions at file offsets 0x57dcf0 to 0x580e30.

#include "memory_global.h"

// Thiscall method at VA 0x10e7dcf0: formats Name, or "Name : Detail" when Detail is given and the
// two lengths add up to at most 190 characters, into a buffer of 256 characters (through VA
// 0x10dffbe0, with lengths from VA 0x10dffdb0), then raises the depth at 0x00 and records, for the
// new depth, the result of the method at VA 0x10e7dc90 for the buffer (words from 0x1c) and a
// cleared flag (bytes from 0x10). guess: pushes a named scope. All names are invented; the
// addresses and the strings are the binary's.

int Unk_10dffdb0(const char* Text);

int Unk_10dffbe0(char* Buffer, const char* Format, ...);

class UnkType_10e7dcf0
{
public:
    void Unk_10e7dcf0(const char* Name, const char* Detail);

private:
    int Unk_10e7dc90(const char* Text);

    int unk_00;
    int unk_04[3];
    unsigned char unk_10[12];
    int unk_1c[12];
};

// UnkType_10e7dcf0::Unk_10e7dcf0
void UnkType_10e7dcf0::Unk_10e7dcf0(const char* Name, const char* Detail)
{
    char Buffer[256];

    if ( Detail && Unk_10dffdb0(Name) + Unk_10dffdb0(Detail) <= 190 )
    {
        Unk_10dffbe0(Buffer, "%s : %s", Name, Detail);
    }
    else
    {
        Unk_10dffbe0(Buffer, "%s", Name);
    }
    unk_00++;
    unk_1c[unk_00] = Unk_10e7dc90(Buffer);
    unk_10[unk_00] = 0;
}

// Destructor at VA 0x10e7dfa0: frees every block in the pointer array at 0x04 through the allocator
// (second virtual method) and empties the array, whose own destructor then frees its storage (sixth
// virtual method) unless the top bit of its capacity word is set. The class names are invented; the
// addresses are the binary's.

struct UnkType_10e7dfa0_Array
{
    void** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e7dfa0_Array::Begin
    void** Begin()
    {
        return unk_00;
    }

    // UnkType_10e7dfa0_Array::End
    void** End()
    {
        return unk_00 + unk_04;
    }

    // UnkType_10e7dfa0_Array::~UnkType_10e7dfa0_Array
    // guess: frees the storage unless the top bit of the capacity word marks it as not owned.
    ~UnkType_10e7dfa0_Array()
    {
        if ( ( unk_08 & 0x80000000 ) == 0 )
        {
            GUnk_1131b3d8->VirtualSlot5(unk_00, ( unk_08 & 0x7fffffff ) * sizeof(void*), 0x12);
        }
    }
};

class UnkType_10e7dfa0
{
public:
    ~UnkType_10e7dfa0();

private:
    int unk_00;
    UnkType_10e7dfa0_Array unk_04;
};

// UnkType_10e7dfa0::~UnkType_10e7dfa0
UnkType_10e7dfa0::~UnkType_10e7dfa0()
{
    for ( void** Block = unk_04.Begin(); Block < unk_04.End(); Block++ )
    {
        GUnk_1131b3d8->VirtualSlot1(*Block);
    }
    unk_04.unk_04 = 0;
}

// Thiscall method at VA 0x10e7e120: reads a word through the object at 0x78, with the method at VA
// 0x10e00d60 when the mode byte at 0x0c is 0 or as four bytes with the method at VA 0x10e00f10 when
// it is 1, stores it through its argument and returns the object. guess: an archive's operator for
// a 32-bit value. All names are invented.

class UnkType_10e7e120_Stream
{
public:
    void Unk_10e00d60(int* Value);
    void Unk_10e00f10(void* Data, int Size);
};

class UnkType_10e7e120
{
public:
    UnkType_10e7e120& Unk_10e7e120(int* Value);

private:
    int unk_00[3];
    char unk_0c;
    int unk_10[26];
    UnkType_10e7e120_Stream* unk_78;
};

// UnkType_10e7e120::Unk_10e7e120
UnkType_10e7e120& UnkType_10e7e120::Unk_10e7e120(int* Value)
{
    int Read;
    switch ( unk_0c )
    {
    case 0:
        unk_78->Unk_10e00d60(&Read);
        break;
    case 1:
        unk_78->Unk_10e00f10(&Read, 4);
        break;
    }
    *Value = Read;
    return *this;
}

// Destructor at VA 0x10e7eeb0: installs this class's vtable (VA 0x1114ef14); for every 8-byte entry
// of the array at 0x08 deletes the entry's object and clears the pointer its second word points to;
// then destroys the array (storage freed through the allocator unless the top bit of its capacity
// word is set) and the base part, whose inline destructor installs the vtable at VA 0x110c1d60. The
// class names are invented; the addresses are the binary's.

class UnkType_10e7eeb0_Root
{
public:
    // UnkType_10e7eeb0_Root::~UnkType_10e7eeb0_Root
    virtual ~UnkType_10e7eeb0_Root()
    {
    }
};

class UnkType_10e7eeb0_Object
{
public:
    virtual ~UnkType_10e7eeb0_Object();
};

struct UnkType_10e7eeb0_Entry
{
    UnkType_10e7eeb0_Object* unk_00;
    UnkType_10e7eeb0_Object** unk_04;
};

struct UnkType_10e7eeb0_Array
{
    UnkType_10e7eeb0_Entry* unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e7eeb0_Array::~UnkType_10e7eeb0_Array
    // guess: frees the storage unless the top bit of the capacity
    // word marks it as not owned.
    ~UnkType_10e7eeb0_Array()
    {
        if ( ( unk_08 & 0x80000000 ) == 0 )
        {
            GUnk_1131b3d8->VirtualSlot5(
                unk_00, ( unk_08 & 0x7fffffff ) * sizeof(UnkType_10e7eeb0_Entry), 0x12);
        }
    }
};

class UnkType_10e7eeb0 : public UnkType_10e7eeb0_Root
{
public:
    ~UnkType_10e7eeb0();

private:
    int unk_04;
    UnkType_10e7eeb0_Array unk_08;
};

// UnkType_10e7eeb0::~UnkType_10e7eeb0
UnkType_10e7eeb0::~UnkType_10e7eeb0()
{
    for ( int Index = 0; Index < unk_08.unk_04; Index++ )
    {
        delete unk_08.unk_00[Index].unk_00;
        *unk_08.unk_00[Index].unk_04 = 0;
    }
}

// Thiscall method at VA 0x10e80e30: when the pointer at 0x00 is set, passes it to the second
// virtual method of the object the global at VA 0x1131b3d8 points to. The class, method and global
// names are invented.

class UnkType_10e80e30
{
public:
    void Unk_10e80e30();

private:
    void* unk_00;
};

// UnkType_10e80e30::Unk_10e80e30
void UnkType_10e80e30::Unk_10e80e30()
{
    if ( unk_00 )
    {
        GUnk_1131b3d8->VirtualSlot1(unk_00);
    }
}
