// occlusion_search.cpp -- functions at file offsets 0x4790c0 to 0x47abd0.

// Constructor at VA 0x10d790c0: runs the base constructor at VA 0x10d78e00, then constructs the
// member at offset 8 with the constructor at VA 0x10d79b20. All names are invented.

class UnkType_10d78e00
{
public:
    UnkType_10d78e00();

private:
    int unk_00;
    int unk_04;
};

class UnkType_10d79b20
{
public:
    UnkType_10d79b20();

private:
    int unk_00;
};

class UnkType_10d790c0 : public UnkType_10d78e00
{
public:
    UnkType_10d790c0();

private:
    UnkType_10d79b20 unk_08;
};

// UnkType_10d790c0::UnkType_10d790c0
UnkType_10d790c0::UnkType_10d790c0()
{
}

// Destructor at VA 0x10d7abd0. It deletes the arrays of polymorphic objects at 0x10 and 0x14; the
// inline destructor of its base class then restores the base vtable. The class and member names are
// invented.

class UnkType_10d7abd0_Element
{
public:
    virtual ~UnkType_10d7abd0_Element();
};

class UnkType_10d7abd0_Base
{
public:
    virtual ~UnkType_10d7abd0_Base() {}
};

class UnkType_10d7abd0 : public UnkType_10d7abd0_Base
{
public:
    virtual ~UnkType_10d7abd0();

private:
    unsigned char unk_4[0xc];
    UnkType_10d7abd0_Element* unk_10;
    UnkType_10d7abd0_Element* unk_14;
};

// UnkType_10d7abd0::~UnkType_10d7abd0
UnkType_10d7abd0::~UnkType_10d7abd0()
{
    delete[] unk_10;
    delete[] unk_14;
}
