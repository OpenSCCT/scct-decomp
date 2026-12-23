// track_mixer.cpp -- functions at file offsets 0x76c6e0 to 0x76c8f0.

// File offset 0x76c6e0, VA 0x1106c6e0: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_1106c6e0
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
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual ~UnkType_1106c6e0();
};

// Unk_1106c6e0
void Unk_1106c6e0(UnkType_1106c6e0** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x76c700, VA 0x1106c700: it releases the objects at 0x20, 0x34, 0x28, 0x2c, 0x24 and
// 0x30 that are set, passing the address of each member to the function at VA 0x1106eae0,
// 0x11062450, 0x11071590 (twice), 0x110710f0 and 0x1106cc10 respectively. The type and function
// names are invented; the offsets and the addresses are the binary's.

class UnkType_1106c700_A;
class UnkType_1106c700_B;
class UnkType_1106c700_C;
class UnkType_1106c700_D;
class UnkType_1106c700_E;

void Unk_1106eae0(UnkType_1106c700_A** Object);

void Unk_11062450(UnkType_1106c700_B** Object);

void Unk_11071590(UnkType_1106c700_C** Object);

void Unk_110710f0(UnkType_1106c700_D** Object);

void Unk_1106cc10(UnkType_1106c700_E** Object);

class UnkType_1106c700
{
public:
    void Unk_1106c700();

    unsigned char unk_0[0x20];
    UnkType_1106c700_A* unk_20;
    UnkType_1106c700_D* unk_24;
    UnkType_1106c700_C* unk_28;
    UnkType_1106c700_C* unk_2c;
    UnkType_1106c700_E* unk_30;
    UnkType_1106c700_B* unk_34;
};

// UnkType_1106c700::Unk_1106c700
void UnkType_1106c700::Unk_1106c700()
{
    if ( unk_20 != 0 )
    {
        Unk_1106eae0(&unk_20);
    }
    if ( unk_34 != 0 )
    {
        Unk_11062450(&unk_34);
    }
    if ( unk_28 != 0 )
    {
        Unk_11071590(&unk_28);
    }
    if ( unk_2c != 0 )
    {
        Unk_11071590(&unk_2c);
    }
    if ( unk_24 != 0 )
    {
        Unk_110710f0(&unk_24);
    }
    if ( unk_30 != 0 )
    {
        Unk_1106cc10(&unk_30);
    }
}

// File offset 0x76c780, VA 0x1106c780: a constructor: it runs the base constructor at VA
// 0x1105ee30, zeroes the words at 0x20 to 0x34 and installs the vtable at VA 0x11176b00. The class
// names are invented; the offsets and the addresses are the binary's.

class UnkType_1106c780_Base
{
public:
    UnkType_1106c780_Base();
    virtual ~UnkType_1106c780_Base();

    unsigned char unk_4[0x20 - 0x4];
};

class UnkType_1106c780 : public UnkType_1106c780_Base
{
public:
    UnkType_1106c780();
    virtual ~UnkType_1106c780();

    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
};

// UnkType_1106c780::UnkType_1106c780
UnkType_1106c780::UnkType_1106c780()
{
    unk_20 = 0;
    unk_24 = 0;
    unk_28 = 0;
    unk_2c = 0;
    unk_30 = 0;
    unk_34 = 0;
}

// File offset 0x76c7b0, VA 0x1106c7b0: a destructor: it installs the vtable at VA 0x11176b00, calls
// the method at VA 0x1106c700 and then runs the base destructor at VA 0x1105eee0. The class and
// method names are invented; the offset and the addresses are the binary's.

class UnkType_1105eee0
{
public:
    virtual ~UnkType_1105eee0();
};

class UnkType_1106c7b0 : public UnkType_1105eee0
{
public:
    virtual ~UnkType_1106c7b0();
    void Unk_1106c700();
};

// UnkType_1106c7b0::~UnkType_1106c7b0
UnkType_1106c7b0::~UnkType_1106c7b0()
{
    Unk_1106c700();
}

// Thiscall method at VA 0x1106c8f0: calls the method at VA 0x1106cdf0 on the object at 0x30, then
// the method at VA 0x110712d0 on the object at 0x24. All names are invented.

class UnkType_1106cdf0
{
public:
    void Unk_1106cdf0();
};

class UnkType_110712d0
{
public:
    void Unk_110712d0();
};

class UnkType_1106c8f0
{
public:
    void Unk_1106c8f0();

private:
    int unk_00[9];
    UnkType_110712d0* unk_24;
    int unk_28;
    int unk_2c;
    UnkType_1106cdf0* unk_30;
};

// UnkType_1106c8f0::Unk_1106c8f0
void UnkType_1106c8f0::Unk_1106c8f0()
{
    unk_30->Unk_1106cdf0();
    unk_24->Unk_110712d0();
}
