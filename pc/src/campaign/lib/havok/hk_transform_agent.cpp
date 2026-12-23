// hk_transform_agent.cpp -- functions at file offsets 0x532390 to 0x532720.

// Cdecl function at VA 0x10e32390: registers two sets of four handler functions with the object it
// is given (method at VA 0x10e38960), one for the pair of kinds (0xa, -1) and one for (-1, 0xa).
// guess: fills the pairwise dispatch tables. The handlers' signatures are not recovered; all names
// are invented.

typedef void (*UnkType_10e32390_Handler)();

void Unk_10e31b80();

void Unk_10e31bc0();

void Unk_10e31d10();

void Unk_10e32150();

void Unk_10e32350();

void Unk_10e338d0();

void Unk_10e33ab0();

void Unk_10e33c90();

struct UnkType_10e32390_Handlers
{
    UnkType_10e32390_Handler unk_00;
    UnkType_10e32390_Handler unk_04;
    UnkType_10e32390_Handler unk_08;
    UnkType_10e32390_Handler unk_0c;
};

class UnkType_10e32390_Dispatcher
{
public:
    void Unk_10e38960(UnkType_10e32390_Handlers* Handlers, int First, int Second);
};

// Unk_10e32390
void Unk_10e32390(UnkType_10e32390_Dispatcher* Dispatcher)
{
    UnkType_10e32390_Handlers Handlers;
    Handlers.unk_00 = Unk_10e32150;
    Handlers.unk_04 = Unk_10e33c90;
    Handlers.unk_08 = Unk_10e338d0;
    Handlers.unk_0c = Unk_10e33ab0;
    Dispatcher->Unk_10e38960(&Handlers, 0xa, -1);
    Handlers.unk_00 = Unk_10e32350;
    Handlers.unk_04 = Unk_10e31b80;
    Handlers.unk_08 = Unk_10e31bc0;
    Handlers.unk_0c = Unk_10e31d10;
    Dispatcher->Unk_10e38960(&Handlers, -1, 0xa);
}

// Cdecl function at VA 0x10e326a0: registers one set of four handler functions with the object it
// is given (method at VA 0x10e38960) for both orders of the pair of kinds (0x16, -1). guess: fills
// the pairwise dispatch tables. The handlers' signatures are not recovered; all names are invented.

typedef void (*UnkType_10e326a0_Handler)();

void Unk_10e32470();

void Unk_10e324a0();

void Unk_10e324c0();

void Unk_10e32540();

struct UnkType_10e326a0_Handlers
{
    UnkType_10e326a0_Handler unk_00;
    UnkType_10e326a0_Handler unk_04;
    UnkType_10e326a0_Handler unk_08;
    UnkType_10e326a0_Handler unk_0c;
};

class UnkType_10e326a0_Dispatcher
{
public:
    void Unk_10e38960(UnkType_10e326a0_Handlers* Handlers, int First, int Second);
};

// Unk_10e326a0
void Unk_10e326a0(UnkType_10e326a0_Dispatcher* Dispatcher)
{
    UnkType_10e326a0_Handlers Handlers;
    Handlers.unk_00 = Unk_10e32540;
    Handlers.unk_04 = Unk_10e32470;
    Handlers.unk_08 = Unk_10e324a0;
    Handlers.unk_0c = Unk_10e324c0;
    Dispatcher->Unk_10e38960(&Handlers, 0x16, -1);
    Dispatcher->Unk_10e38960(&Handlers, -1, 0x16);
}

// Thiscall method at VA 0x10e32720: calls the sixth virtual method of the object at 0x0c, then
// deletes this object through its virtual destructor. The class and method names are invented.

class UnkType_10e32720_0c
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
};

class UnkType_10e32720
{
public:
    virtual ~UnkType_10e32720();

    void Unk_10e32720();

private:
    int unk_04;
    int unk_08;
    UnkType_10e32720_0c* unk_0c;
};

// UnkType_10e32720::Unk_10e32720
void UnkType_10e32720::Unk_10e32720()
{
    unk_0c->VirtualSlot5();
    delete this;
}
