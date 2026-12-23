// coop_session.cpp -- functions at file offsets 0x5d7b0 to 0x62610.

#include "netz_globals.h"

// Free function at VA 0x1095d7b0: if its first argument is not null, passes it to the method at VA
// 0x1095c6d0 of the global object at VA 0x111f5630 and stores its second argument in the global at
// VA 0x111f55ac. The class, function and global names are invented; the addresses are the binary's.

// Unk_1095d7b0
void Unk_1095d7b0(void* Value, int Arg)
{
    if ( Value )
    {
        GUnk_111f5630.Unk_1095c6d0(Value);
        GUnk_111f55ac = Arg;
    }
}

// Method at VA 0x1095d7f0: passes 0 to the method at VA 0x10d87c80, then passes 0 to the method at
// VA 0x10d8eee0 of the member at 0x04 and calls that member's method at VA 0x10d8edb0. The class,
// member and method names are invented; the offset and the addresses are the binary's.

class UnkType_10d8eee0_05d7f0
{
public:
    void Unk_10d8eee0(const int& Value);
    void Unk_10d8edb0();
};

class UnkType_1095d7f0
{
public:
    void Unk_1095d7f0();
    void Unk_10d87c80(int Value);

private:
    int unk_00;
    UnkType_10d8eee0_05d7f0 unk_04;
};

// UnkType_1095d7f0::Unk_1095d7f0
void UnkType_1095d7f0::Unk_1095d7f0()
{
    Unk_10d87c80(0);
    unk_04.Unk_10d8eee0(0);
    unk_04.Unk_10d8edb0();
}

// Free function at VA 0x1095d820: when its argument is set and is not the object the global at VA
// 0x111f55d8 points to, calls virtual slot 3 (vtable offset 0x0c) of each object in the array
// global at VA 0x111f5f08. The function name is invented; the slot and the addresses are the
// binary's.

// Unk_1095d820
void Unk_1095d820(UnkType_111f55d8* Object)
{
    if ( Object && Object != GUnk_111f55d8 )
    {
        for ( int i = 0; i < GUnk_111f5f08.unk_04; i++ )
        {
            GUnk_111f5f08.unk_00[i]->VirtualSlot3();
        }
    }
}

// Free function at VA 0x1095d860: when its argument is set and is the object the global at VA
// 0x111f55a8 points to, calls virtual slot 4 (vtable offset 0x10) of each object in the array
// global at VA 0x111f5f08. The function name is invented; the slot and the addresses are the
// binary's.

// Unk_1095d860
void Unk_1095d860(void* Object)
{
    if ( Object && GUnk_111f55a8 && Object == GUnk_111f55a8 )
    {
        for ( int i = 0; i < GUnk_111f5f08.unk_04; i++ )
        {
            GUnk_111f5f08.unk_00[i]->VirtualSlot4();
        }
    }
}

// Method at VA 0x1095d8a0: passes 0 to the method at VA 0x10d87c80, then passes 0 to the method at
// VA 0x10d8eee0 of the member at 0x04 and calls that member's method at VA 0x10d8edb0. The class,
// member and method names are invented; the offset and the addresses are the binary's.

class UnkType_10d8eee0_05d8a0
{
public:
    void Unk_10d8eee0(const int& Value);
    void Unk_10d8edb0();
};

class UnkType_1095d8a0
{
public:
    void Unk_1095d8a0();
    void Unk_10d87c80(int Value);

private:
    int unk_00;
    UnkType_10d8eee0_05d8a0 unk_04;
};

// UnkType_1095d8a0::Unk_1095d8a0
void UnkType_1095d8a0::Unk_1095d8a0()
{
    Unk_10d87c80(0);
    unk_04.Unk_10d8eee0(0);
    unk_04.Unk_10d8edb0();
}

// Free function at VA 0x1095d8d0: returns 0 when its first argument is 0; otherwise passes it to
// the method at VA 0x10d7cfa0 of the member at 0xd0 of the object the global at VA 0x111f55a8
// points to, when there is one, and returns what the free function at VA 0x1095b950 returns when
// the second is set, otherwise 1. The class and function names are invented; the offset and the
// addresses are the binary's.

class UnkType_10d7cfa0_05d8d0
{
public:
    void Unk_10d7cfa0(int Value);
};

class UnkType_1095d8d0_111f55a8
{
public:
    unsigned char unk_00[0xd0];
    UnkType_10d7cfa0_05d8d0 unk_d0;
};

int Unk_1095b950();

// Unk_1095d8d0
int Unk_1095d8d0(int Value, int Flag)
{
    if ( !Value )
    {
        return 0;
    }
    if ( GUnk_111f55a8 )
    {
        static_cast<UnkType_1095d8d0_111f55a8*>(GUnk_111f55a8)->unk_d0.Unk_10d7cfa0(Value);
    }
    if ( Flag )
    {
        return Unk_1095b950();
    }
    return 1;
}

// Free function at VA 0x1095d910: returns 1 when its argument is 0; otherwise returns 0 when the
// global at VA 0x111f55a8 holds no object, and else sets the global at VA 0x111f55cc and returns,
// as an int, the byte result of the object's method at VA 0x10d85b70 when its method at VA
// 0x10d844e0 returns true, or of its method at VA 0x10d85c20 otherwise. The class and function
// names are invented; the addresses are the binary's.

class UnkType_1095d910_111f55a8
{
public:
    bool Unk_10d844e0();
    unsigned char Unk_10d85b70();
    unsigned char Unk_10d85c20();
};

// Unk_1095d910
int Unk_1095d910(int Flag)
{
    if ( Flag )
    {
        if ( !GUnk_111f55a8 )
        {
            return 0;
        }
        GUnk_111f55cc = 1;
        if ( static_cast<UnkType_1095d910_111f55a8*>(GUnk_111f55a8)->Unk_10d844e0() )
        {
            return static_cast<UnkType_1095d910_111f55a8*>(GUnk_111f55a8)->Unk_10d85b70();
        }
        return static_cast<UnkType_1095d910_111f55a8*>(GUnk_111f55a8)->Unk_10d85c20();
    }
    return 1;
}

// Free function at VA 0x1095dec0: when the global at VA 0x111f559c is set and the free function at
// VA 0x10d81890 returns an object, returns the value at 0x0c of the object it returns on a second
// call, otherwise 0. The class and function names are invented; the offsets and the addresses are
// the binary's.

class UnkType_1095dec0_Object
{
public:
    unsigned char unk_00[0x0c];
    int unk_0c;
};

UnkType_1095dec0_Object* Unk_10d81890();

// Unk_1095dec0
int Unk_1095dec0()
{
    if ( GUnk_111f559c && Unk_10d81890() )
    {
        return Unk_10d81890()->unk_0c;
    }
    return 0;
}

// Free function at VA 0x1095f100: deletes the object the global at VA 0x111f55c4 points to, if any,
// and clears the global; then allocates a new 0x68-byte object with the constructor at VA
// 0x10aa3cf0, stores it in the global and calls its method at VA 0x10aa3d60 with its argument and
// 0. The function names are invented; the size and the addresses are the binary's.

// Unk_1095f100
void Unk_1095f100(int Value)
{
    if ( GUnk_111f55c4 )
    {
        delete GUnk_111f55c4;
        GUnk_111f55c4 = 0;
    }
    GUnk_111f55c4 = new UnkType_111f55c4;
    GUnk_111f55c4->Unk_10aa3d60(Value, 0);
}

// Free function at VA 0x1095f160: calls the free function at VA 0x1095de00 with the pointer held by
// the global at VA 0x111f55a8 and its argument, and returns 1. The function and global names are
// invented; the addresses are the binary's.

void Unk_1095de00(void* Object, int Arg);

// Unk_1095f160
int Unk_1095f160(int Arg)
{
    Unk_1095de00(GUnk_111f55a8, Arg);
    return 1;
}

// Free function at VA 0x10962610 taking two values: when the object the global at VA 0x111f559c
// points to exists with its byte at 0x38 set, the free function at VA 0x109624d0 returns nonzero
// and the free function at VA 0x1095dee0 accepts the two values (with 0 and 1), calls the free
// function at VA 0x1095b910 with 0 and the method at VA 0x10a3d2b0 of the object the global at VA
// 0x111f5554 points to, and returns the free function at VA 0x1095f180; otherwise returns 0. The
// class and function names are invented; the offsets and the addresses are the binary's.

class UnkType_10962610_111f559c
{
public:
    unsigned char unk_00[0x38];
    unsigned char unk_38;
};

class UnkType_10962610_111f5554
{
public:
    void Unk_10a3d2b0();
};

int Unk_109624d0();

int Unk_1095dee0(int Arg0, int Arg1, int Arg2, int Arg3);

void Unk_1095b910(int Value);

int Unk_1095f180();

// Unk_10962610
int Unk_10962610(int Arg0, int Arg1)
{
    UnkType_10962610_111f559c* Info = static_cast<UnkType_10962610_111f559c*>(GUnk_111f559c);
    if ( Info && Info->unk_38 && Unk_109624d0() && Unk_1095dee0(Arg0, Arg1, 0, 1) )
    {
        Unk_1095b910(0);
        static_cast<UnkType_10962610_111f5554*>(GUnk_111f5554)->Unk_10a3d2b0();
        return Unk_1095f180();
    }
    return 0;
}
