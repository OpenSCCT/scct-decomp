// hk_archives.cpp -- functions at file offsets 0x6ed4c0 to 0x6edfc0.

// Destructor at VA 0x10fed4c0 of a class whose vtable is at VA 0x1116fc7c: when the object at 0x08
// is set, decrements the 16-bit reference count at 0x06 of the object at 0x08 and deletes that
// object through its virtual destructor when the count reaches zero; the base class (vtable at VA
// 0x110c1d60) has an empty destructor. The class and member names are invented; the offsets and
// addresses are the binary's.

class UnkType_110c1d60_6ed4c0
{
public:
    virtual ~UnkType_110c1d60_6ed4c0()
    {
    }

    // guess: drops one reference and deletes the object when none remain.
    void Release()
    {
        if ( --unk_6 == 0 )
        {
            delete this;
        }
    }

    unsigned short unk_4;
    unsigned short unk_6;
};

class UnkType_10fed4c0 : public UnkType_110c1d60_6ed4c0
{
public:
    virtual ~UnkType_10fed4c0();

private:
    UnkType_110c1d60_6ed4c0* unk_8;
};

// UnkType_10fed4c0::~UnkType_10fed4c0
UnkType_10fed4c0::~UnkType_10fed4c0()
{
    if ( unk_8 )
    {
        unk_8->Release();
    }
}

// Thiscall method at VA 0x10fed5f0: passes its argument to the second virtual method of the object
// at 0x08 and returns the argument. The class and method names are invented.

class UnkType_10fed5f0_08
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(int Value);
};

class UnkType_10fed5f0
{
public:
    int Unk_10fed5f0(int Value);

private:
    int unk_00;
    int unk_04;
    UnkType_10fed5f0_08* unk_08;
};

// UnkType_10fed5f0::Unk_10fed5f0
int UnkType_10fed5f0::Unk_10fed5f0(int Value)
{
    unk_08->VirtualSlot1(Value);
    return Value;
}

// Destructor at VA 0x10fedbf0 of a class whose vtable is at VA 0x1116fc80: decrements the 16-bit
// reference count at 0x06 of the object at 0x08 and deletes that object through its virtual
// destructor when the count reaches zero; the base class (vtable at VA 0x110c1d60) has an empty
// destructor. The class and member names are invented; the offsets and addresses are the binary's.

class UnkType_110c1d60_6edbf0
{
public:
    virtual ~UnkType_110c1d60_6edbf0()
    {
    }

    // guess: drops one reference and deletes the object when none remain.
    void Release()
    {
        if ( --unk_6 == 0 )
        {
            delete this;
        }
    }

    unsigned short unk_4;
    unsigned short unk_6;
};

class UnkType_10fedbf0 : public UnkType_110c1d60_6edbf0
{
public:
    virtual ~UnkType_10fedbf0();

private:
    UnkType_110c1d60_6edbf0* unk_8;
};

// UnkType_10fedbf0::~UnkType_10fedbf0
UnkType_10fedbf0::~UnkType_10fedbf0()
{
    unk_8->Release();
}

// Thiscall method at VA 0x10fede30: passes its argument to the second virtual method of the object
// at 0x08 and returns the argument. The class and method names are invented.

class UnkType_10fede30_08
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(int Value);
};

class UnkType_10fede30
{
public:
    int Unk_10fede30(int Value);

private:
    int unk_00;
    int unk_04;
    UnkType_10fede30_08* unk_08;
};

// UnkType_10fede30::Unk_10fede30
int UnkType_10fede30::Unk_10fede30(int Value)
{
    unk_08->VirtualSlot1(Value);
    return Value;
}

// Thiscall method at VA 0x10fedfc0: passes the address of its 4-byte argument, the size 4 and the
// flag 1 to the method at VA 0x10fedc70 on the same object. The class, method and parameter names
// are invented.

class UnkType_10fedfc0
{
public:
    void Unk_10fedc70(void* Data, int Size, int Flag);
    void Unk_10fedfc0(int Value);
};

// UnkType_10fedfc0::Unk_10fedfc0
void UnkType_10fedfc0::Unk_10fedfc0(int Value)
{
    Unk_10fedc70(&Value, 4, 1);
}
