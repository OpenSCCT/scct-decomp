// hk_bv_agent.cpp -- functions at file offsets 0x53a130 to 0x53bb70.

// Cdecl function at VA 0x10e3a130: registers two sets of four handler functions with the object it
// is given (method at VA 0x10e38960), one for the pair of kinds (-1, 9) and one for (9, -1). guess:
// fills the pairwise dispatch tables. The handlers' signatures are not recovered; all names are
// invented.

typedef void (*UnkType_10e3a130_Handler)();

void Unk_10e39190();

void Unk_10e39470();

void Unk_10e39750();

void Unk_10e39930();

void Unk_10e39970();

void Unk_10e399e0();

void Unk_10e39ef0();

void Unk_10e3a0f0();

struct UnkType_10e3a130_Handlers
{
    UnkType_10e3a130_Handler unk_00;
    UnkType_10e3a130_Handler unk_04;
    UnkType_10e3a130_Handler unk_08;
    UnkType_10e3a130_Handler unk_0c;
};

class UnkType_10e3a130_Dispatcher
{
public:
    void Unk_10e38960(UnkType_10e3a130_Handlers* Handlers, int First, int Second);
};

// Unk_10e3a130
void Unk_10e3a130(UnkType_10e3a130_Dispatcher* Dispatcher)
{
    UnkType_10e3a130_Handlers Handlers;
    Handlers.unk_00 = Unk_10e3a0f0;
    Handlers.unk_04 = Unk_10e39930;
    Handlers.unk_08 = Unk_10e39970;
    Handlers.unk_0c = Unk_10e399e0;
    Dispatcher->Unk_10e38960(&Handlers, -1, 9);
    Handlers.unk_00 = Unk_10e39ef0;
    Handlers.unk_04 = Unk_10e39750;
    Handlers.unk_08 = Unk_10e39190;
    Handlers.unk_0c = Unk_10e39470;
    Dispatcher->Unk_10e38960(&Handlers, 9, -1);
}

// Cdecl function at VA 0x10e3b170: registers two sets of four handler functions with the object it
// is given (method at VA 0x10e38960), one for the pair of kinds (-1, 0x11) and one for (0x11, -1).
// guess: fills the pairwise dispatch tables. The handlers' signatures are not recovered; all names
// are invented.

typedef void (*UnkType_10e3b170_Handler)();

void Unk_10e3a330();

void Unk_10e3a670();

void Unk_10e3a930();

void Unk_10e3ab10();

void Unk_10e3ac50();

void Unk_10e3ac90();

void Unk_10e3af20();

void Unk_10e3af60();

struct UnkType_10e3b170_Handlers
{
    UnkType_10e3b170_Handler unk_00;
    UnkType_10e3b170_Handler unk_04;
    UnkType_10e3b170_Handler unk_08;
    UnkType_10e3b170_Handler unk_0c;
};

class UnkType_10e3b170_Dispatcher
{
public:
    void Unk_10e38960(UnkType_10e3b170_Handlers* Handlers, int First, int Second);
};

// Unk_10e3b170
void Unk_10e3b170(UnkType_10e3b170_Dispatcher* Dispatcher)
{
    UnkType_10e3b170_Handlers Handlers;
    Handlers.unk_00 = Unk_10e3af20;
    Handlers.unk_04 = Unk_10e3ac50;
    Handlers.unk_08 = Unk_10e3ac90;
    Handlers.unk_0c = Unk_10e3af60;
    Dispatcher->Unk_10e38960(&Handlers, -1, 0x11);
    Handlers.unk_00 = Unk_10e3a330;
    Handlers.unk_04 = Unk_10e3ab10;
    Handlers.unk_08 = Unk_10e3a930;
    Handlers.unk_0c = Unk_10e3a670;
    Dispatcher->Unk_10e38960(&Handlers, 0x11, -1);
}

// Thiscall method at VA 0x10e3b1e0: calls the sixth virtual method of the object at 0x0c, then
// deletes this object through its virtual destructor. The class and method names are invented.

class UnkType_10e3b1e0_0c
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
};

class UnkType_10e3b1e0
{
public:
    virtual ~UnkType_10e3b1e0();

    void Unk_10e3b1e0();

private:
    int unk_04;
    int unk_08;
    UnkType_10e3b1e0_0c* unk_0c;
};

// UnkType_10e3b1e0::Unk_10e3b1e0
void UnkType_10e3b1e0::Unk_10e3b1e0()
{
    unk_0c->VirtualSlot5();
    delete this;
}

// Cdecl function at VA 0x10e3b2f0: builds a four-word context from the record it is given (the
// object reached through its first member, its second and third members and the record itself) and
// calls the handler that the table at 0x118c of the dispatcher selects by the kinds (sixth virtual
// method) of that object and of the object its second argument holds, returning the handler's
// result. guess: a pairwise dispatch. All names are invented.

class UnkType_10e3b2f0_Object
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5();
};

struct UnkType_10e3b2f0_Holder
{
    UnkType_10e3b2f0_Object* unk_00;
};

struct UnkType_10e3b2f0_Owner
{
    int unk_00;
    int unk_04;
    int unk_08;
    UnkType_10e3b2f0_Object* unk_0c;
};

struct UnkType_10e3b2f0_Record
{
    UnkType_10e3b2f0_Owner* unk_00;
    int unk_04;
    int unk_08;
};

struct UnkType_10e3b2f0_Context
{
    UnkType_10e3b2f0_Object* unk_00;
    int unk_04;
    int unk_08;
    UnkType_10e3b2f0_Record* unk_0c;
};

struct UnkType_10e3b2f0_Dispatcher;

typedef int (*UnkType_10e3b2f0_Handler)(UnkType_10e3b2f0_Context* Context,
                                       UnkType_10e3b2f0_Holder* Holder,
                                       UnkType_10e3b2f0_Dispatcher* Dispatcher, int Value);

struct UnkType_10e3b2f0_Tables
{
    int unk_00[0x118c / 4];
    UnkType_10e3b2f0_Handler unk_118c[32][32];
};

struct UnkType_10e3b2f0_Dispatcher
{
    UnkType_10e3b2f0_Tables* unk_00;
};

// Unk_10e3b2f0
int Unk_10e3b2f0(UnkType_10e3b2f0_Record* Record, UnkType_10e3b2f0_Holder* Holder,
                 UnkType_10e3b2f0_Dispatcher* Dispatcher, int Value)
{
    UnkType_10e3b2f0_Context Context;
    Context.unk_08 = Record->unk_08;
    Context.unk_0c = Record;
    UnkType_10e3b2f0_Object* Object = Record->unk_00->unk_0c;
    Context.unk_04 = Record->unk_04;
    Context.unk_00 = Object;
    int Second = Holder->unk_00->VirtualSlot5();
    int First = Object->VirtualSlot5();
    return Dispatcher->unk_00->unk_118c[First][Second](&Context, Holder, Dispatcher, Value);
}

// Cdecl function at VA 0x10e3b3b0: builds a four-word context from the record it is given (the
// object reached through its first member, its second and third members and the record itself) and
// calls the handler that the table at 0x218c of the dispatcher selects by the kinds (sixth virtual
// method) of that object and of the object its second argument holds, returning the handler's
// result. guess: a pairwise dispatch. All names are invented.

class UnkType_10e3b3b0_Object
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5();
};

struct UnkType_10e3b3b0_Holder
{
    UnkType_10e3b3b0_Object* unk_00;
};

struct UnkType_10e3b3b0_Owner
{
    int unk_00;
    int unk_04;
    int unk_08;
    UnkType_10e3b3b0_Object* unk_0c;
};

struct UnkType_10e3b3b0_Record
{
    UnkType_10e3b3b0_Owner* unk_00;
    int unk_04;
    int unk_08;
};

struct UnkType_10e3b3b0_Context
{
    UnkType_10e3b3b0_Object* unk_00;
    int unk_04;
    int unk_08;
    UnkType_10e3b3b0_Record* unk_0c;
};

struct UnkType_10e3b3b0_Dispatcher;

typedef int (*UnkType_10e3b3b0_Handler)(UnkType_10e3b3b0_Context* Context,
                                       UnkType_10e3b3b0_Holder* Holder,
                                       UnkType_10e3b3b0_Dispatcher* Dispatcher, int Value);

struct UnkType_10e3b3b0_Tables
{
    int unk_00[0x218c / 4];
    UnkType_10e3b3b0_Handler unk_218c[32][32];
};

struct UnkType_10e3b3b0_Dispatcher
{
    UnkType_10e3b3b0_Tables* unk_00;
};

// Unk_10e3b3b0
int Unk_10e3b3b0(UnkType_10e3b3b0_Record* Record, UnkType_10e3b3b0_Holder* Holder,
                 UnkType_10e3b3b0_Dispatcher* Dispatcher, int Value)
{
    UnkType_10e3b3b0_Context Context;
    Context.unk_08 = Record->unk_08;
    Context.unk_0c = Record;
    UnkType_10e3b3b0_Object* Object = Record->unk_00->unk_0c;
    Context.unk_04 = Record->unk_04;
    Context.unk_00 = Object;
    int Second = Holder->unk_00->VirtualSlot5();
    int First = Object->VirtualSlot5();
    return Dispatcher->unk_00->unk_218c[First][Second](&Context, Holder, Dispatcher, Value);
}

// Cdecl function at VA 0x10e3b470: builds a four-word context from the record it is given (the
// object reached through its first member, its second and third members and the record itself) and
// calls the handler that the table at 0x318c of the dispatcher selects by the kinds (sixth virtual
// method) of that object and of the object its second argument holds, returning the handler's
// result. guess: a pairwise dispatch. All names are invented.

class UnkType_10e3b470_Object
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5();
};

struct UnkType_10e3b470_Holder
{
    UnkType_10e3b470_Object* unk_00;
};

struct UnkType_10e3b470_Owner
{
    int unk_00;
    int unk_04;
    int unk_08;
    UnkType_10e3b470_Object* unk_0c;
};

struct UnkType_10e3b470_Record
{
    UnkType_10e3b470_Owner* unk_00;
    int unk_04;
    int unk_08;
};

struct UnkType_10e3b470_Context
{
    UnkType_10e3b470_Object* unk_00;
    int unk_04;
    int unk_08;
    UnkType_10e3b470_Record* unk_0c;
};

struct UnkType_10e3b470_Dispatcher;

typedef int (*UnkType_10e3b470_Handler)(UnkType_10e3b470_Context* Context,
                                       UnkType_10e3b470_Holder* Holder,
                                       UnkType_10e3b470_Dispatcher* Dispatcher,
                                       int First, int Second);

struct UnkType_10e3b470_Tables
{
    int unk_00[0x318c / 4];
    UnkType_10e3b470_Handler unk_318c[32][32];
};

struct UnkType_10e3b470_Dispatcher
{
    UnkType_10e3b470_Tables* unk_00;
};

// Unk_10e3b470
int Unk_10e3b470(UnkType_10e3b470_Record* Record, UnkType_10e3b470_Holder* Holder,
                 UnkType_10e3b470_Dispatcher* Dispatcher, int First, int Second)
{
    UnkType_10e3b470_Context Context;
    Context.unk_08 = Record->unk_08;
    Context.unk_0c = Record;
    UnkType_10e3b470_Object* Object = Record->unk_00->unk_0c;
    Context.unk_04 = Record->unk_04;
    Context.unk_00 = Object;
    int HolderKind = Holder->unk_00->VirtualSlot5();
    int ObjectKind = Object->VirtualSlot5();
    return Dispatcher->unk_00->unk_318c[ObjectKind][HolderKind](&Context, Holder, Dispatcher,
                                                          First, Second);
}

// Cdecl function at VA 0x10e3bb70: registers two sets of four handler functions with the object it
// is given (method at VA 0x10e38960), one for the pair of kinds (-1, 0x14) and one for (0x14, -1).
// guess: fills the pairwise dispatch tables. The handlers' signatures are not recovered; all names
// are invented.

typedef void (*UnkType_10e3bb70_Handler)();

void Unk_10e3b2f0();

void Unk_10e3b3b0();

void Unk_10e3b470();

void Unk_10e3b530();

void Unk_10e3b5b0();

void Unk_10e3b5f0();

void Unk_10e3b8d0();

void Unk_10e3b910();

struct UnkType_10e3bb70_Handlers
{
    UnkType_10e3bb70_Handler unk_00;
    UnkType_10e3bb70_Handler unk_04;
    UnkType_10e3bb70_Handler unk_08;
    UnkType_10e3bb70_Handler unk_0c;
};

class UnkType_10e3bb70_Dispatcher
{
public:
    void Unk_10e38960(UnkType_10e3bb70_Handlers* Handlers, int First, int Second);
};

// Unk_10e3bb70
void Unk_10e3bb70(UnkType_10e3bb70_Dispatcher* Dispatcher)
{
    UnkType_10e3bb70_Handlers Handlers;
    Handlers.unk_00 = Unk_10e3b8d0;
    Handlers.unk_04 = Unk_10e3b5b0;
    Handlers.unk_08 = Unk_10e3b5f0;
    Handlers.unk_0c = Unk_10e3b910;
    Dispatcher->Unk_10e38960(&Handlers, -1, 0x14);
    Handlers.unk_00 = Unk_10e3b530;
    Handlers.unk_04 = Unk_10e3b2f0;
    Handlers.unk_08 = Unk_10e3b3b0;
    Handlers.unk_0c = Unk_10e3b470;
    Dispatcher->Unk_10e38960(&Handlers, 0x14, -1);
}
