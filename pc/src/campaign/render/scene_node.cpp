// scene_node.cpp -- functions at file offsets 0x85d10 to 0x1c2ed0.

// Method at VA 0x10985d10: stores its argument at 0x74; then stores the results of its virtual
// slots 12, 13 and 14 (vtable offsets 0x30-0x38) in the bytes at 0x48-0x4a, of slot 8 (offset 0x20)
// at 0x54 and 0x5c, and of slot 9 (offset 0x24) at 0x58 and 0x60; finally stores in the bytes at
// 0x50 and 0x51 what the free function at VA 0x10ccb8b0 returns for the values at 0x5c and 0x60.
// The class, member and method names are invented; the offsets, the slots and the address are the
// binary's.

class UnkType_10985d10_Arg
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
    virtual int VirtualSlot8();
    virtual int VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual unsigned char VirtualSlot12();
    virtual unsigned char VirtualSlot13();
    virtual unsigned char VirtualSlot14();
};

unsigned char Unk_10ccb8b0(int Value);

class UnkType_10985d10
{
public:
    void Unk_10985d10(UnkType_10985d10_Arg* Arg);

private:
    unsigned char unk_00[0x48];
    unsigned char unk_48;
    unsigned char unk_49;
    unsigned char unk_4a;
    unsigned char unk_4b[5];
    unsigned char unk_50;
    unsigned char unk_51;
    unsigned char unk_52[2];
    int unk_54;
    int unk_58;
    int unk_5c;
    int unk_60;
    unsigned char unk_64[0x74 - 0x64];
    UnkType_10985d10_Arg* unk_74;
};

// UnkType_10985d10::Unk_10985d10
void UnkType_10985d10::Unk_10985d10(UnkType_10985d10_Arg* Arg)
{
    unk_74 = Arg;
    unk_48 = Arg->VirtualSlot12();
    unk_49 = unk_74->VirtualSlot13();
    unk_4a = unk_74->VirtualSlot14();
    unk_5c = unk_54 = unk_74->VirtualSlot8();
    unk_60 = unk_58 = unk_74->VirtualSlot9();
    unk_50 = Unk_10ccb8b0(unk_5c);
    unk_51 = Unk_10ccb8b0(unk_60);
}

// Method at VA 0x10abd4d0: transforms the point Point, with W 1, through the method at VA
// 0x10943d00 of the object at 0x10c and returns the result divided by its W, keeping W. The class,
// member, method and parameter names are invented; the offset, the constant and the address are the
// binary's.

class UnkType_10abd4d0_Point
{
public:
    float unk_0;
    float unk_4;
    float unk_8;
};

class UnkType_10abd4d0_Plane
{
public:
    UnkType_10abd4d0_Plane()
    {
    }
    UnkType_10abd4d0_Plane(float X, float Y, float Z, float W)
        : unk_0(X), unk_4(Y), unk_8(Z), unk_c(W)
    {
    }

    float unk_0;
    float unk_4;
    float unk_8;
    float unk_c;
};

class UnkType_10abd4d0_Transform
{
public:
    UnkType_10abd4d0_Plane Unk_10943d00(const UnkType_10abd4d0_Plane& Plane);
};

class UnkType_10abd4d0
{
public:
    UnkType_10abd4d0_Plane Unk_10abd4d0(UnkType_10abd4d0_Point Point);

private:
    char unk_0[0x10c];
    UnkType_10abd4d0_Transform unk_10c;
};

// UnkType_10abd4d0::Unk_10abd4d0
UnkType_10abd4d0_Plane UnkType_10abd4d0::Unk_10abd4d0(UnkType_10abd4d0_Point Point)
{
    UnkType_10abd4d0_Plane Result
        = unk_10c.Unk_10943d00(UnkType_10abd4d0_Plane(Point.unk_0, Point.unk_4, Point.unk_8, 1.0f));
    float Scale = 1.0f / Result.unk_c;

    return UnkType_10abd4d0_Plane(Result.unk_0 * Scale, Result.unk_4 * Scale, Result.unk_8 * Scale,
        Result.unk_c);
}

// Method at VA 0x10abdf30: transforms the point Point, with W 1, through the method at VA
// 0x10943d00 of the object at 0x23c and returns the result divided by its W, keeping W. The class,
// member, method and parameter names are invented; the offset, the constant and the address are the
// binary's.

class UnkType_10abdf30_Point
{
public:
    float unk_0;
    float unk_4;
    float unk_8;
};

class UnkType_10abdf30_Plane
{
public:
    UnkType_10abdf30_Plane()
    {
    }
    UnkType_10abdf30_Plane(float X, float Y, float Z, float W)
        : unk_0(X), unk_4(Y), unk_8(Z), unk_c(W)
    {
    }

    float unk_0;
    float unk_4;
    float unk_8;
    float unk_c;
};

class UnkType_10abdf30_Transform
{
public:
    UnkType_10abdf30_Plane Unk_10943d00(const UnkType_10abdf30_Plane& Plane);
};

class UnkType_10abdf30
{
public:
    UnkType_10abdf30_Plane Unk_10abdf30(UnkType_10abdf30_Point Point);

private:
    char unk_0[0x23c];
    UnkType_10abdf30_Transform unk_23c;
};

// UnkType_10abdf30::Unk_10abdf30
UnkType_10abdf30_Plane UnkType_10abdf30::Unk_10abdf30(UnkType_10abdf30_Point Point)
{
    UnkType_10abdf30_Plane Result
        = unk_23c.Unk_10943d00(UnkType_10abdf30_Plane(Point.unk_0, Point.unk_4, Point.unk_8, 1.0f));
    float Scale = 1.0f / Result.unk_c;

    return UnkType_10abdf30_Plane(Result.unk_0 * Scale, Result.unk_4 * Scale, Result.unk_8 * Scale,
        Result.unk_c);
}

// Method at VA 0x10abe080: transforms the point Point, with W 1, through the method at VA
// 0x10943d00 of the object at 0x27c and returns the result divided by its W, keeping W. The class,
// member, method and parameter names are invented; the offset, the constant and the address are the
// binary's.

class UnkType_10abe080_Point
{
public:
    float unk_0;
    float unk_4;
    float unk_8;
};

class UnkType_10abe080_Plane
{
public:
    UnkType_10abe080_Plane()
    {
    }
    UnkType_10abe080_Plane(float X, float Y, float Z, float W)
        : unk_0(X), unk_4(Y), unk_8(Z), unk_c(W)
    {
    }

    float unk_0;
    float unk_4;
    float unk_8;
    float unk_c;
};

class UnkType_10abe080_Transform
{
public:
    UnkType_10abe080_Plane Unk_10943d00(const UnkType_10abe080_Plane& Plane);
};

class UnkType_10abe080
{
public:
    UnkType_10abe080_Plane Unk_10abe080(UnkType_10abe080_Point Point);

private:
    char unk_0[0x27c];
    UnkType_10abe080_Transform unk_27c;
};

// UnkType_10abe080::Unk_10abe080
UnkType_10abe080_Plane UnkType_10abe080::Unk_10abe080(UnkType_10abe080_Point Point)
{
    UnkType_10abe080_Plane Result
        = unk_27c.Unk_10943d00(UnkType_10abe080_Plane(Point.unk_0, Point.unk_4, Point.unk_8, 1.0f));
    float Scale = 1.0f / Result.unk_c;

    return UnkType_10abe080_Plane(Result.unk_0 * Scale, Result.unk_4 * Scale, Result.unk_8 * Scale,
        Result.unk_c);
}

// File offset 0x1c2ed0, VA 0x10ac2ed0: it returns 0 when its first argument has bit 0x400000 set in
// the flags at offset 0x34 or its pointer array at offset 0x1f0 (count at 0x1f4) contains the
// second argument; otherwise 1. It has no this pointer. The class, method and member names are
// invented; the offset and the bytes are the binary's.

class UnkType_10ac2ed0
{
public:
    unsigned char unk_0[0x34];
    int unk_34;
    unsigned char unk_38[0x1f0 - 0x38];
    void** unk_1f0;
    int unk_1f4;

    static int Unk_10ac2ed0(UnkType_10ac2ed0* Object, void* Item);
};

// UnkType_10ac2ed0::Unk_10ac2ed0
int UnkType_10ac2ed0::Unk_10ac2ed0(UnkType_10ac2ed0* Object, void* Item)
{
    if ( Object->unk_34 & 0x400000 )
    {
        return 0;
    }
    for ( int i = 0; i < Object->unk_1f4; i++ )
    {
        if ( Object->unk_1f0[i] == Item )
        {
            return 0;
        }
    }
    return 1;
}
