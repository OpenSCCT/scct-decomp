// havok_streams.cpp -- functions at file offsets 0x8a050 to 0x8ae20.

// Method at VA 0x1098a050: passes its two arguments to virtual slot 1 of the archive at 0x08, adds
// to the value at 0x0c how far that moved the position its virtual slot 10 (vtable offset 0x28)
// returns, and returns that distance. The class, member and method names are invented; the offsets
// and the slots are the binary's.

class UnkType_1098a050_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual int VirtualSlot10();
};

class UnkType_1098a050
{
public:
    int Unk_1098a050(void* Data, int Size);

private:
    int unk_00;
    int unk_04;
    UnkType_1098a050_Archive* unk_08;
    int unk_0c;
};

// UnkType_1098a050::Unk_1098a050
int UnkType_1098a050::Unk_1098a050(void* Data, int Size)
{
    int Start = unk_08->VirtualSlot10();
    unk_08->VirtualSlot1(Data, Size);
    int End = unk_08->VirtualSlot10();
    unk_0c += End - Start;
    return End - Start;
}

// Method at VA 0x1098a0f0: passes its two arguments to virtual slot 1 of the archive at 0x08, adds
// to the value at 0x0c how far that moved the position its virtual slot 10 (vtable offset 0x28)
// returns, and returns that distance. The class, member and method names are invented; the offsets
// and the slots are the binary's.

class UnkType_1098a0f0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual int VirtualSlot10();
};

class UnkType_1098a0f0
{
public:
    int Unk_1098a0f0(void* Data, int Size);

private:
    int unk_00;
    int unk_04;
    UnkType_1098a0f0_Archive* unk_08;
    int unk_0c;
};

// UnkType_1098a0f0::Unk_1098a0f0
int UnkType_1098a0f0::Unk_1098a0f0(void* Data, int Size)
{
    int Start = unk_08->VirtualSlot10();
    unk_08->VirtualSlot1(Data, Size);
    int End = unk_08->VirtualSlot10();
    unk_0c += End - Start;
    return End - Start;
}

// Destructor at VA 0x1098adc0 of a class whose vtable is at VA 0x110c1d90: deletes the object at
// 0x08 through its virtual destructor (slot 0) when it is set and clears the pointer, then runs the
// inline destructor of the base class whose vtable is at VA 0x110c1d60. The class and member names
// are invented; the offsets and the addresses are the binary's.

class UnkType_1098adc0_Object
{
public:
    virtual ~UnkType_1098adc0_Object();
};

class UnkType_110c1d60
{
public:
    virtual ~UnkType_110c1d60()
    {
    }

private:
    int unk_04;
};

class UnkType_1098adc0 : public UnkType_110c1d60
{
public:
    virtual ~UnkType_1098adc0();

private:
    UnkType_1098adc0_Object* unk_08;
};

// UnkType_1098adc0::~UnkType_1098adc0
UnkType_1098adc0::~UnkType_1098adc0()
{
    delete unk_08;
    unk_08 = 0;
}

// Destructor at VA 0x1098ae20 of a class whose vtable is at VA 0x110c1dac: deletes the object at
// 0x08 through its virtual destructor (slot 0) when it is set and clears the pointer, then runs the
// inline destructor of the base class whose vtable is at VA 0x110c1d60. The class and member names
// are invented; the offsets and the addresses are the binary's.

class UnkType_1098ae20_Object
{
public:
    virtual ~UnkType_1098ae20_Object();
};

class UnkType_1098ae20 : public UnkType_110c1d60
{
public:
    virtual ~UnkType_1098ae20();

private:
    UnkType_1098ae20_Object* unk_08;
};

// UnkType_1098ae20::~UnkType_1098ae20
UnkType_1098ae20::~UnkType_1098ae20()
{
    delete unk_08;
    unk_08 = 0;
}
