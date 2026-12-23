// mesh.cpp -- functions at file offsets 0xcd020 to 0xd8ad0.

// Virtual destructor at VA 0x109cd020 (vtable at VA 0x110cf500): calls the method at VA 0x10cd7a30;
// then the inline destructor of base class 1 (vtable at VA 0x110c0b98) calls the same method; it
// ends in the outermost base destructor at VA 0x10cdc460. The class, member and method names are
// invented; the offsets and the addresses are the binary's.

class UnkType_109cd020_Base
{
public:
    virtual ~UnkType_109cd020_Base();
    void Unk_10cd7a30();
};

class UnkType_109cd020_Level1 : public UnkType_109cd020_Base
{
public:
    virtual ~UnkType_109cd020_Level1()
    {
        Unk_10cd7a30();
    }
};

class UnkType_109cd020 : public UnkType_109cd020_Level1
{
public:
    virtual ~UnkType_109cd020();
};

// UnkType_109cd020::~UnkType_109cd020
UnkType_109cd020::~UnkType_109cd020()
{
    Unk_10cd7a30();
}

// Constructor at VA 0x109d8ad0 (vtable at VA 0x110cf500): runs the base class constructor at VA
// 0x109732b0, then zeroes the word at 0x54 and the bytes at 0x58, 0x59 and 0x5a. The class and
// member names are invented; the offsets and the addresses are the binary's.

class UnkType_109d8ad0_Base
{
public:
    UnkType_109d8ad0_Base();
    virtual ~UnkType_109d8ad0_Base();

protected:
    unsigned char unk_04[0x54 - 0x04];
};

class UnkType_109d8ad0 : public UnkType_109d8ad0_Base
{
public:
    UnkType_109d8ad0();
    virtual ~UnkType_109d8ad0();

private:
    int unk_54;
    unsigned char unk_58;
    unsigned char unk_59;
    unsigned char unk_5a;
};

// UnkType_109d8ad0::UnkType_109d8ad0
UnkType_109d8ad0::UnkType_109d8ad0() : unk_54(0), unk_58(0), unk_59(0), unk_5a(0)
{
}
