// pseudo_global_variable.cpp -- functions at file offsets 0x480a10 to 0x4f7720.

#include "quazal_globals.h"

// Thiscall at VA 0x10d80a10: returns the address of element n of the array the pointer at offset 8
// points to, n being the result of the free function at VA 0x10d98f30, or of the element at offset
// 0x0c when n is zero. All names are invented.

struct UnkType_10d80a10_Element
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
};

int Unk_10d98f30();

class UnkType_10d80a10
{
public:
    UnkType_10d80a10_Element* Unk_10d80a10();

private:
    int unk_00;
    int unk_04;
    UnkType_10d80a10_Element* unk_08;
    UnkType_10d80a10_Element unk_0c;
};

// UnkType_10d80a10::Unk_10d80a10
UnkType_10d80a10_Element* UnkType_10d80a10::Unk_10d80a10()
{
    int Index = Unk_10d98f30();
    if (!Index) {
        return &unk_0c;
    }
    return &unk_08[Index];
}

// File offset 0x4b49c0, VA 0x10db49c0: when the pointer at offset 8 is set it passes the result of
// the function at 0x10d8b460, called with that pointer and 10, to the function at 0x10d8b550 and
// clears the pointer. The class, function and member names are invented; the offset and the bytes
// are the binary's.

void* Unk_10d8b460(void* Block, int Kind);

void Unk_10d8b550(void* Block);

class UnkType_10db49c0
{
public:
    int unk_0;
    int unk_4;
    void* unk_8;

    void Unk_10db49c0();
};

// UnkType_10db49c0::Unk_10db49c0
void UnkType_10db49c0::Unk_10db49c0()
{
    if ( unk_8 != 0 )
    {
        Unk_10d8b550(Unk_10d8b460(unk_8, 10));
        unk_8 = 0;
    }
}

// File offset 0x4b4e40, VA 0x10db4e40: when the pointer at offset 8 is set it passes the result of
// the function at 0x10d8b460, called with that pointer and 10, to the function at 0x10d8b550 and
// clears the pointer; the same bytes as 0x4b49c0. The class, function and member names are
// invented; the offset and the bytes are the binary's.

class UnkType_10db4e40
{
public:
    int unk_0;
    int unk_4;
    void* unk_8;

    void Unk_10db4e40();
};

// UnkType_10db4e40::Unk_10db4e40
void UnkType_10db4e40::Unk_10db4e40()
{
    if ( unk_8 != 0 )
    {
        Unk_10d8b550(Unk_10d8b460(unk_8, 10));
        unk_8 = 0;
    }
}

// File offset 0x4b4e70, VA 0x10db4e70: the constructor installs the vtable at 0x1113fe54 and
// registers the new object: in the global at 0x1131b1ec when the function at 0x10d98f30 returns 0,
// and otherwise at that index of the array the global at 0x1131b1e8 points to. The class, function
// and global names are invented; the offset and the bytes are the binary's.

class UnkType_10db4e70
{
public:
    UnkType_10db4e70();

    virtual void VirtualSlot0();
};

// UnkType_10db4e70::UnkType_10db4e70
UnkType_10db4e70::UnkType_10db4e70()
{
    int Index = Unk_10d98f30();

    if ( Index == 0 )
    {
        GUnk_1131b1ec = this;
    }
    else
    {
        GUnk_1131b1e8[Index] = this;
    }
}

// File offset 0x4d6c70, VA 0x10dd6c70: when the pointer at offset 8 is set it passes the result of
// the function at 0x10d8b460, called with that pointer and 10, to the function at 0x10d8b550 and
// clears the pointer; the same bytes as 0x4b49c0. The class, function and member names are
// invented; the offset and the bytes are the binary's.

class UnkType_10dd6c70
{
public:
    int unk_0;
    int unk_4;
    void* unk_8;

    void Unk_10dd6c70();
};

// UnkType_10dd6c70::Unk_10dd6c70
void UnkType_10dd6c70::Unk_10dd6c70()
{
    if ( unk_8 != 0 )
    {
        Unk_10d8b550(Unk_10d8b460(unk_8, 10));
        unk_8 = 0;
    }
}

// File offset 0x4d6ca0, VA 0x10dd6ca0: the constructor installs the vtable at 0x11145220 and
// registers the new object: in the global at 0x1131b2bc when the function at 0x10d98f30 returns 0,
// and otherwise at that index of the array the global at 0x1131b2b8 points to. The class, function
// and global names are invented; the offset and the bytes are the binary's.

class UnkType_10dd6ca0
{
public:
    UnkType_10dd6ca0();

    virtual void VirtualSlot0();
};

// UnkType_10dd6ca0::UnkType_10dd6ca0
UnkType_10dd6ca0::UnkType_10dd6ca0()
{
    int Index = Unk_10d98f30();

    if ( Index == 0 )
    {
        GUnk_1131b2bc = this;
    }
    else
    {
        GUnk_1131b2b8[Index] = this;
    }
}

// Method at VA 0x10df0a40: stores its argument in the word at 0x0c when the function at VA
// 0x10d98f30 returns zero, else in that entry of the array at 0x08, and returns this object. The
// class and method names are invented; the offsets and the address are the binary's.

class UnkType_10df0a40
{
public:
    UnkType_10df0a40& Unk_10df0a40(const int& Value);

    int unk_00;
    int unk_04;
    int* unk_08;
    int unk_0c;
};

// UnkType_10df0a40::Unk_10df0a40
UnkType_10df0a40& UnkType_10df0a40::Unk_10df0a40(const int& Value)
{
    int Index = Unk_10d98f30();
    if ( Index == 0 )
    {
        unk_0c = Value;
    }
    else
    {
        unk_08[Index] = Value;
    }
    return *this;
}

// Method at VA 0x10df0a70: returns the address of the word at 0x0c when the function at VA
// 0x10d98f30 returns zero, else of that entry of the array at 0x08. The class and method names are
// invented; the offsets and the address are the binary's.

class UnkType_10df0a70
{
public:
    int* Unk_10df0a70();

    int unk_00;
    int unk_04;
    int* unk_08;
    int unk_0c;
};

// UnkType_10df0a70::Unk_10df0a70
int* UnkType_10df0a70::Unk_10df0a70()
{
    int Index = Unk_10d98f30();
    if ( Index == 0 )
    {
        return &unk_0c;
    }
    return &unk_08[Index];
}

// Method at VA 0x10df2800: returns the word at 0x0c when the function at VA 0x10d98f30 returns
// zero, else that entry of the array at 0x08. The class and method names are invented; the offsets
// and the address are the binary's.

class UnkType_10df2800
{
public:
    int Unk_10df2800();

    int unk_00;
    int unk_04;
    int* unk_08;
    int unk_0c;
};

// UnkType_10df2800::Unk_10df2800
int UnkType_10df2800::Unk_10df2800()
{
    int Index = Unk_10d98f30();
    return *( Index == 0 ? &unk_0c : &unk_08[Index] );
}

// Method at VA 0x10df7340: once the slot count at VA 0x111ca7c8 is set (the function at VA
// 0x10974200 sets it when it is still -1), allocates an array of that many words (functions at VA
// 0x10d8b460 and 0x10d8b4e0, tagged with the file name "src\\Core/PseudoGlobalVariable.h" and line
// 119), stores it at 0x08 and fills every slot with the value at 0x10. The class, method and member
// names are invented; the strings, the offsets and the addresses are the binary's.

inline void* operator new(unsigned int Size, void* Where)
{
    return Where;
}

void Unk_10974200(int Value);

void* Unk_10d8b460(unsigned int Size, const unsigned short* File, int Line, int Tag);

void* Unk_10d8b4e0(void* Data);

class UnkType_10df7340
{
public:
    void Unk_10df7340();

    unsigned char unk_00[0x08];
    int* unk_08;
    unsigned char unk_0c[0x04];
    int unk_10;
};

// UnkType_10df7340::Unk_10df7340
void UnkType_10df7340::Unk_10df7340()
{
    if ( GUnk_111ca7c8 == (unsigned int)-1 )
    {
        Unk_10974200(-4);
    }
    unsigned int Size = GUnk_111ca7c8 * sizeof(int);
    unk_08 = (int*)Unk_10d8b4e0(Unk_10d8b460(Size, L"../../.././src\\Core/PseudoGlobalVariable.h",
                                             119, 10));
    for ( unsigned int i = 0; i < GUnk_111ca7c8; i++ )
    {
        new (&unk_08[i]) int(unk_10);
    }
}

// Method at VA 0x10df7720: stores its argument in the word at 0x0c when the function at VA
// 0x10d98f30 returns zero, else in that entry of the array at 0x08, and returns this object. The
// class and method names are invented; the offsets and the address are the binary's.

class UnkType_10df7720
{
public:
    UnkType_10df7720& Unk_10df7720(const int& Value);

    int unk_00;
    int unk_04;
    int* unk_08;
    int unk_0c;
};

// UnkType_10df7720::Unk_10df7720
UnkType_10df7720& UnkType_10df7720::Unk_10df7720(const int& Value)
{
    int Index = Unk_10d98f30();
    if ( Index == 0 )
    {
        unk_0c = Value;
    }
    else
    {
        unk_08[Index] = Value;
    }
    return *this;
}
