// collision_mesh_actor.cpp -- functions at file offsets 0xc41e0 to 0xc4280.

// Virtual destructor at VA 0x109c41e0 (vtable at VA 0x110ce640): calls the method at VA 0x10cd7a30;
// then the inline destructor of base class 1 (vtable at VA 0x110ce3a8) calls the same method; it
// ends in the outermost base destructor at VA 0x1092ad20. The class, member and method names are
// invented; the offsets and the addresses are the binary's.

class UnkType_109c41e0_Base
{
public:
    virtual ~UnkType_109c41e0_Base();
    void Unk_10cd7a30();
};

class UnkType_109c41e0_Level1 : public UnkType_109c41e0_Base
{
public:
    virtual ~UnkType_109c41e0_Level1()
    {
        Unk_10cd7a30();
    }
};

class UnkType_109c41e0 : public UnkType_109c41e0_Level1
{
public:
    virtual ~UnkType_109c41e0();
};

// UnkType_109c41e0::~UnkType_109c41e0
UnkType_109c41e0::~UnkType_109c41e0()
{
    Unk_10cd7a30();
}

// Constructor at VA 0x109c4280 (vtable at VA 0x110ce8d8): runs the base class constructor at VA
// 0x10cd7930 and the inline constructor of the intermediate class, then zeroes the 16-byte record
// at 0x1cc except its float at 0x1d4, which it sets to 1e-8. The class and member names are
// invented; the offsets, the values and the addresses are the binary's.

struct UnkType_109c4280_Sub
{
    UnkType_109c4280_Sub() : unk_00(0), unk_04(0), unk_08(1e-8f), unk_0c(0)
    {
    }

    int unk_00;
    int unk_04;
    float unk_08;
    int unk_0c;
};

class UnkType_109c4280_Base
{
public:
    UnkType_109c4280_Base();
    virtual ~UnkType_109c4280_Base();

private:
    unsigned char unk_04[0x1cc - 0x04];
};

class UnkType_109c4280_Middle : public UnkType_109c4280_Base
{
public:
    virtual ~UnkType_109c4280_Middle();

private:
    UnkType_109c4280_Sub unk_1cc;
};

class UnkType_109c4280 : public UnkType_109c4280_Middle
{
public:
    UnkType_109c4280();
    virtual ~UnkType_109c4280();

private:
};

// UnkType_109c4280::UnkType_109c4280
UnkType_109c4280::UnkType_109c4280()
{
}
