// lod_mesh_instance.cpp -- constructor or destructor of ULodMeshInstance.

// Virtual destructor at VA 0x109cd710 (vtable at VA 0x110cf6c8): calls the method at VA 0x10cd7a30;
// then the inline destructor of base class 1 (vtable at VA 0x110cf588) calls it; then the inline
// destructor of base class 2 (vtable at VA 0x110c0b98) calls it; it ends in the outermost base
// destructor at VA 0x10cdc460. The class, member and method names are invented; the offsets and the
// addresses are the binary's.

class UnkType_109cd710_Base
{
public:
    virtual ~UnkType_109cd710_Base();
    void Unk_10cd7a30();
};

class UnkType_109cd710_Level2 : public UnkType_109cd710_Base
{
public:
    virtual ~UnkType_109cd710_Level2()
    {
        Unk_10cd7a30();
    }
};

class UnkType_109cd710_Level1 : public UnkType_109cd710_Level2
{
public:
    virtual ~UnkType_109cd710_Level1()
    {
        Unk_10cd7a30();
    }
};

class UnkType_109cd710 : public UnkType_109cd710_Level1
{
public:
    virtual ~UnkType_109cd710();
};

// UnkType_109cd710::~UnkType_109cd710
UnkType_109cd710::~UnkType_109cd710()
{
    Unk_10cd7a30();
}

// File offset 0xcd770, VA 0x109cd770: it stores its argument in the word at offset 0x58. The class
// and method names are invented; the offset and the bytes are the binary's.

class UnkType_109cd770
{
public:
    void UnkSet58(int Value);

private:
    unsigned char unk_00[0x58];     // not read by this function
    int unk_58;
};

// UnkType_109cd770::UnkSet58
void UnkType_109cd770::UnkSet58(int Value)
{
    unk_58 = Value;
}

// File offset 0xcd780, VA 0x109cd780: it stores its argument in the word at offset 0x54. The class
// and method names are invented; the offset and the bytes are the binary's.

class UnkType_109cd780
{
public:
    void UnkSet54(int Value);

private:
    unsigned char unk_00[0x54];     // not read by this function
    int unk_54;
};

// UnkType_109cd780::UnkSet54
void UnkType_109cd780::UnkSet54(int Value)
{
    unk_54 = Value;
}
