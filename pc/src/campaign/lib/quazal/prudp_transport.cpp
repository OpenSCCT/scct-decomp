// prudp_transport.cpp -- functions at file offsets 0x4ce520 to 0x4d9cf0.

// Thiscall at VA 0x10dce520: passes its argument to the method at VA 0x10dd9cf0 on the same object
// and returns the argument. All names are invented.

class UnkType_10dce520
{
public:
    void Unk_10dd9cf0(void* Value);
    void* Unk_10dce520(void* Value);
};

// UnkType_10dce520::Unk_10dce520
void* UnkType_10dce520::Unk_10dce520(void* Value)
{
    Unk_10dd9cf0(Value);
    return Value;
}

// File offset 0x4cee20, VA 0x10dcee20: it deletes Item, if any, through its destructor at
// 0x10d91520 and the operator delete at 0x10d87b90. The class, method and parameter names are
// invented; the offset and the bytes are the binary's.

class UnkType_10dcee20_Item
{
public:
    int unk_0;

    ~UnkType_10dcee20_Item();
};

class UnkType_10dcee20
{
public:
    void Unk_10dcee20(UnkType_10dcee20_Item* Item);
};

// UnkType_10dcee20::Unk_10dcee20
void UnkType_10dcee20::Unk_10dcee20(UnkType_10dcee20_Item* Item)
{
    if ( Item != 0 )
    {
        delete Item;
    }
}

// File offset 0x4d9ca0, VA 0x10dd9ca0: the destructor calls the method at 0x10d9b4a0; the empty
// inline destructor of the base, whose vtable is at 0x111437bc, then installs the base vtable. The
// class and method names are invented; the offset and the bytes are the binary's.

class UnkType_111437bc
{
public:
    virtual ~UnkType_111437bc()
    {
    }
};

class UnkType_10dd9ca0 : public UnkType_111437bc
{
public:
    virtual ~UnkType_10dd9ca0();

    void Unk_10d9b4a0();
};

// UnkType_10dd9ca0::~UnkType_10dd9ca0
UnkType_10dd9ca0::~UnkType_10dd9ca0()
{
    Unk_10d9b4a0();
}

// File offset 0x4d9cc0, VA 0x10dd9cc0: it passes the address of a local int holding 0x10001 to the
// method at 0x10dab010 of Target and returns Target. The class, method and parameter names are
// invented; the offset and the bytes are the binary's.

class UnkType_10dd9cc0_Target
{
public:
    void Unk_10dab010(int* Value);
};

class UnkType_10dd9cc0
{
public:
    UnkType_10dd9cc0_Target& Unk_10dd9cc0(UnkType_10dd9cc0_Target& Target);
};

// UnkType_10dd9cc0::Unk_10dd9cc0
UnkType_10dd9cc0_Target& UnkType_10dd9cc0::Unk_10dd9cc0(UnkType_10dd9cc0_Target& Target)
{
    int Value = 0x10001;

    Target.Unk_10dab010(&Value);
    return Target;
}

// File offset 0x4d9cf0, VA 0x10dd9cf0: it passes the address of a local int holding 0x10001 to the
// method at 0x10dab010 of Target and returns Target; the same bytes as 0x4d9cc0. The class, method
// and parameter names are invented; the offset and the bytes are the binary's.

class UnkType_10dd9cf0_Target
{
public:
    void Unk_10dab010(int* Value);
};

class UnkType_10dd9cf0
{
public:
    UnkType_10dd9cf0_Target& Unk_10dd9cf0(UnkType_10dd9cf0_Target& Target);
};

// UnkType_10dd9cf0::Unk_10dd9cf0
UnkType_10dd9cf0_Target& UnkType_10dd9cf0::Unk_10dd9cf0(UnkType_10dd9cf0_Target& Target)
{
    int Value = 0x10001;

    Target.Unk_10dab010(&Value);
    return Target;
}
