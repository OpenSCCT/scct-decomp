// rdsound3d.cpp -- functions at file offsets 0x753c40 to 0x75ece0.

#include "dare_globals.h"

// File offset 0x753c40, VA 0x11053c40: it returns 0xffff unless both of its first two arguments are
// set. It allocates a 0x64-byte object through the allocator at VA 0x10901480 and constructs it
// with the constructor at VA 0x1105f360, and passes all three arguments to the object's method at
// VA 0x11060ad0; it returns 0xffff when either fails, and otherwise adds the object to the global
// object at VA 0x1132e9e0 and returns that method's result. The class and function names are
// invented; the offsets and the addresses are the binary's.

class UnkType_11053c40
{
public:
    static void* operator new(unsigned int Size);

    UnkType_11053c40();

    int Unk_11060ad0(int First, int Second, int Third);

    unsigned char unk_0[0x64];
};

// Unk_11053c40
int Unk_11053c40(int First, int Second, int Third)
{
    UnkType_11053c40* Created;
    int Result;

    if ( First == 0 || Second == 0 )
    {
        return 0xffff;
    }
    Created = new UnkType_11053c40;
    if ( Created == 0 )
    {
        return 0xffff;
    }
    Result = Created->Unk_11060ad0(First, Second, Third);
    if ( Result == 0xffff )
    {
        return 0xffff;
    }
    GUnk_1132e9e0.Unk_110533e0(Created);
    return Result;
}

// File offset 0x75ece0, VA 0x1105ece0: when the 16-byte record its argument points to has a
// non-zero word at 0x0, 0x10 at 0x4 and 1 or 2 at 0x8, it copies the record to 0xc of this object
// and returns 1; otherwise it returns 0. The class, method and member names are invented; the
// offset and the bytes are the binary's.

struct UnkType_1105ece0_Record
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_1105ece0
{
public:
    int Unk_1105ece0(const UnkType_1105ece0_Record* Record);

    unsigned char unk_0[0xc];
    UnkType_1105ece0_Record unk_c;
};

// UnkType_1105ece0::Unk_1105ece0
int UnkType_1105ece0::Unk_1105ece0(const UnkType_1105ece0_Record* Record)
{
    int Valid;

    Valid = Record->unk_0 != 0 && Record->unk_4 == 0x10 && ( Record->unk_8 == 1 || Record->unk_8 == 2 );
    if ( !Valid )
    {
        return 0;
    }
    unk_c = *Record;
    return 1;
}
