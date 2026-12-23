// session_settings.cpp -- functions at file offsets 0x5d960 to 0x5dda0.

#include "netz_globals.h"

// Free function at VA 0x1095d960: stores its first argument in the byte at 0x8b of the object the
// global at VA 0x111f55a8 points to, if any; when its second argument is 0 returns 1; otherwise,
// with no object returns 0, and else sets the global at VA 0x111f55cc and returns, as an int, the
// byte result of the object's method at VA 0x10d85b70 when its method at VA 0x10d844e0 returns
// true, or of its method at VA 0x10d85c20 otherwise. The class, member and function names are
// invented; the offsets and the addresses are the binary's.

class UnkType_1095d960_111f55a8
{
public:
    bool Unk_10d844e0();
    unsigned char Unk_10d85b70();
    unsigned char Unk_10d85c20();

    unsigned char unk_00[0x8b];
    unsigned char unk_8b;
};

// Unk_1095d960
int Unk_1095d960(unsigned char Value, int Flag)
{
    if ( GUnk_111f55a8 )
    {
        static_cast<UnkType_1095d960_111f55a8*>(GUnk_111f55a8)->unk_8b = Value;
    }
    if ( Flag )
    {
        if ( !GUnk_111f55a8 )
        {
            return 0;
        }
        GUnk_111f55cc = 1;
        if ( static_cast<UnkType_1095d960_111f55a8*>(GUnk_111f55a8)->Unk_10d844e0() )
        {
            return static_cast<UnkType_1095d960_111f55a8*>(GUnk_111f55a8)->Unk_10d85b70();
        }
        return static_cast<UnkType_1095d960_111f55a8*>(GUnk_111f55a8)->Unk_10d85c20();
    }
    return 1;
}

// Free function at VA 0x1095da20: stores its first argument in the byte at 0x8f of the object the
// global at VA 0x111f55a8 points to, if any; when its second argument is 0 returns 1; otherwise,
// with no object returns 0, and else sets the global at VA 0x111f55cc and returns, as an int, the
// byte result of the object's method at VA 0x10d85b70 when its method at VA 0x10d844e0 returns
// true, or of its method at VA 0x10d85c20 otherwise. The class, member and function names are
// invented; the offsets and the addresses are the binary's.

class UnkType_1095da20_111f55a8
{
public:
    bool Unk_10d844e0();
    unsigned char Unk_10d85b70();
    unsigned char Unk_10d85c20();

    unsigned char unk_00[0x8f];
    unsigned char unk_8f;
};

// Unk_1095da20
int Unk_1095da20(unsigned char Value, int Flag)
{
    if ( GUnk_111f55a8 )
    {
        static_cast<UnkType_1095da20_111f55a8*>(GUnk_111f55a8)->unk_8f = Value;
    }
    if ( Flag )
    {
        if ( !GUnk_111f55a8 )
        {
            return 0;
        }
        GUnk_111f55cc = 1;
        if ( static_cast<UnkType_1095da20_111f55a8*>(GUnk_111f55a8)->Unk_10d844e0() )
        {
            return static_cast<UnkType_1095da20_111f55a8*>(GUnk_111f55a8)->Unk_10d85b70();
        }
        return static_cast<UnkType_1095da20_111f55a8*>(GUnk_111f55a8)->Unk_10d85c20();
    }
    return 1;
}

// Free function at VA 0x1095da80: stores its first argument in the byte at 0x8c of the object the
// global at VA 0x111f55a8 points to, if any; when its second argument is 0 returns 1; otherwise,
// with no object returns 0, and else sets the global at VA 0x111f55cc and returns, as an int, the
// byte result of the object's method at VA 0x10d85b70 when its method at VA 0x10d844e0 returns
// true, or of its method at VA 0x10d85c20 otherwise. The class, member and function names are
// invented; the offsets and the addresses are the binary's.

class UnkType_1095da80_111f55a8
{
public:
    bool Unk_10d844e0();
    unsigned char Unk_10d85b70();
    unsigned char Unk_10d85c20();

    unsigned char unk_00[0x8c];
    unsigned char unk_8c;
};

// Unk_1095da80
int Unk_1095da80(unsigned char Value, int Flag)
{
    if ( GUnk_111f55a8 )
    {
        static_cast<UnkType_1095da80_111f55a8*>(GUnk_111f55a8)->unk_8c = Value;
    }
    if ( Flag )
    {
        if ( !GUnk_111f55a8 )
        {
            return 0;
        }
        GUnk_111f55cc = 1;
        if ( static_cast<UnkType_1095da80_111f55a8*>(GUnk_111f55a8)->Unk_10d844e0() )
        {
            return static_cast<UnkType_1095da80_111f55a8*>(GUnk_111f55a8)->Unk_10d85b70();
        }
        return static_cast<UnkType_1095da80_111f55a8*>(GUnk_111f55a8)->Unk_10d85c20();
    }
    return 1;
}

// Free function at VA 0x1095dae0: stores its first argument in the byte at 0xb5 of the object the
// global at VA 0x111f55a8 points to, if any; when its second argument is 0 returns 1; otherwise,
// with no object returns 0, and else sets the global at VA 0x111f55cc and returns, as an int, the
// byte result of the object's method at VA 0x10d85b70 when its method at VA 0x10d844e0 returns
// true, or of its method at VA 0x10d85c20 otherwise. The class, member and function names are
// invented; the offsets and the addresses are the binary's.

class UnkType_1095dae0_111f55a8
{
public:
    bool Unk_10d844e0();
    unsigned char Unk_10d85b70();
    unsigned char Unk_10d85c20();

    unsigned char unk_00[0xb5];
    unsigned char unk_b5;
};

// Unk_1095dae0
int Unk_1095dae0(unsigned char Value, int Flag)
{
    if ( GUnk_111f55a8 )
    {
        static_cast<UnkType_1095dae0_111f55a8*>(GUnk_111f55a8)->unk_b5 = Value;
    }
    if ( Flag )
    {
        if ( !GUnk_111f55a8 )
        {
            return 0;
        }
        GUnk_111f55cc = 1;
        if ( static_cast<UnkType_1095dae0_111f55a8*>(GUnk_111f55a8)->Unk_10d844e0() )
        {
            return static_cast<UnkType_1095dae0_111f55a8*>(GUnk_111f55a8)->Unk_10d85b70();
        }
        return static_cast<UnkType_1095dae0_111f55a8*>(GUnk_111f55a8)->Unk_10d85c20();
    }
    return 1;
}

// Free function at VA 0x1095db40: stores its first argument in the byte at 0x8b of the object the
// global at VA 0x111f55a8 points to, if any; when its second argument is 0 returns 1; otherwise,
// with no object returns 0, and else sets the global at VA 0x111f55cc and returns, as an int, the
// byte result of the object's method at VA 0x10d85b70 when its method at VA 0x10d844e0 returns
// true, or of its method at VA 0x10d85c20 otherwise. The class, member and function names are
// invented; the offsets and the addresses are the binary's.

class UnkType_1095db40_111f55a8
{
public:
    bool Unk_10d844e0();
    unsigned char Unk_10d85b70();
    unsigned char Unk_10d85c20();

    unsigned char unk_00[0x88];
    unsigned char unk_88;
};

// Unk_1095db40
int Unk_1095db40(unsigned char Value, unsigned char Apply, int Flag)
{
    if ( Apply && GUnk_111f55a8 )
    {
        static_cast<UnkType_1095db40_111f55a8*>(GUnk_111f55a8)->unk_88 = Value;
    }
    if ( Flag )
    {
        if ( !GUnk_111f55a8 )
        {
            return 0;
        }
        GUnk_111f55cc = 1;
        if ( static_cast<UnkType_1095db40_111f55a8*>(GUnk_111f55a8)->Unk_10d844e0() )
        {
            return static_cast<UnkType_1095db40_111f55a8*>(GUnk_111f55a8)->Unk_10d85b70();
        }
        return static_cast<UnkType_1095db40_111f55a8*>(GUnk_111f55a8)->Unk_10d85c20();
    }
    return 1;
}

// Free function at VA 0x1095dc10: stores its first argument in the byte at 0xb4 of the object the
// global at VA 0x111f55a8 points to, if any; when its second argument is 0 returns 1; otherwise,
// with no object returns 0, and else sets the global at VA 0x111f55cc and returns, as an int, the
// byte result of the object's method at VA 0x10d85b70 when its method at VA 0x10d844e0 returns
// true, or of its method at VA 0x10d85c20 otherwise. The class, member and function names are
// invented; the offsets and the addresses are the binary's.

class UnkType_1095dc10_111f55a8
{
public:
    bool Unk_10d844e0();
    unsigned char Unk_10d85b70();
    unsigned char Unk_10d85c20();

    unsigned char unk_00[0xb4];
    unsigned char unk_b4;
};

// Unk_1095dc10
int Unk_1095dc10(unsigned char Value, int Flag)
{
    if ( GUnk_111f55a8 )
    {
        static_cast<UnkType_1095dc10_111f55a8*>(GUnk_111f55a8)->unk_b4 = Value;
    }
    if ( Flag )
    {
        if ( !GUnk_111f55a8 )
        {
            return 0;
        }
        GUnk_111f55cc = 1;
        if ( static_cast<UnkType_1095dc10_111f55a8*>(GUnk_111f55a8)->Unk_10d844e0() )
        {
            return static_cast<UnkType_1095dc10_111f55a8*>(GUnk_111f55a8)->Unk_10d85b70();
        }
        return static_cast<UnkType_1095dc10_111f55a8*>(GUnk_111f55a8)->Unk_10d85c20();
    }
    return 1;
}

// Free function at VA 0x1095dcc0: returns 0 when the global at VA 0x111f55a8 holds no object;
// otherwise copies up to seventeen values from the array its first argument refers to (data at
// 0x00, count at 0x04) into the values from 0x44 of that object, and then, unless its second
// argument is 0 (which returns 1), sets the global at VA 0x111f55cc and returns, as an int, the
// byte result of the object's method at VA 0x10d85b70 when its method at VA 0x10d844e0 returns
// true, or of its method at VA 0x10d85c20 otherwise. The class, member and function names are
// invented; the offsets, the count and the addresses are the binary's.

class UnkType_1095dcc0_Array
{
public:
    int* unk_00;
    int unk_04;
};

class UnkType_1095dcc0_111f55a8
{
public:
    bool Unk_10d844e0();
    unsigned char Unk_10d85b70();
    unsigned char Unk_10d85c20();

    unsigned char unk_00[0x44];
    int unk_44[17];
};

// Unk_1095dcc0
int Unk_1095dcc0(const UnkType_1095dcc0_Array& Values, int Flag)
{
    if ( !GUnk_111f55a8 )
    {
        return 0;
    }
    for ( int i = 0; i < 17; i++ )
    {
        if ( i >= Values.unk_04 )
        {
            break;
        }
        static_cast<UnkType_1095dcc0_111f55a8*>(GUnk_111f55a8)->unk_44[i] = Values.unk_00[i];
    }
    if ( Flag )
    {
        if ( !GUnk_111f55a8 )
        {
            return 0;
        }
        GUnk_111f55cc = 1;
        if ( static_cast<UnkType_1095dcc0_111f55a8*>(GUnk_111f55a8)->Unk_10d844e0() )
        {
            return static_cast<UnkType_1095dcc0_111f55a8*>(GUnk_111f55a8)->Unk_10d85b70();
        }
        return static_cast<UnkType_1095dcc0_111f55a8*>(GUnk_111f55a8)->Unk_10d85c20();
    }
    return 1;
}

// Free function at VA 0x1095dda0: stores its first argument in the value at 0xbc of the object the
// global at VA 0x111f55a8 points to, if any; when its second argument is 0 returns 1; otherwise,
// with no object returns 0, and else sets the global at VA 0x111f55cc and returns, as an int, the
// byte result of the object's method at VA 0x10d85b70 when its method at VA 0x10d844e0 returns
// true, or of its method at VA 0x10d85c20 otherwise. The class, member and function names are
// invented; the offsets and the addresses are the binary's.

class UnkType_1095dda0_111f55a8
{
public:
    bool Unk_10d844e0();
    unsigned char Unk_10d85b70();
    unsigned char Unk_10d85c20();

    unsigned char unk_00[0xbc];
    int unk_bc;
};

// Unk_1095dda0
int Unk_1095dda0(int Value, int Flag)
{
    if ( GUnk_111f55a8 )
    {
        static_cast<UnkType_1095dda0_111f55a8*>(GUnk_111f55a8)->unk_bc = Value;
    }
    if ( Flag )
    {
        if ( !GUnk_111f55a8 )
        {
            return 0;
        }
        GUnk_111f55cc = 1;
        if ( static_cast<UnkType_1095dda0_111f55a8*>(GUnk_111f55a8)->Unk_10d844e0() )
        {
            return static_cast<UnkType_1095dda0_111f55a8*>(GUnk_111f55a8)->Unk_10d85b70();
        }
        return static_cast<UnkType_1095dda0_111f55a8*>(GUnk_111f55a8)->Unk_10d85c20();
    }
    return 1;
}
