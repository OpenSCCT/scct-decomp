// constant_materials.cpp -- virtual function 53 of UFadeColor.

// File offset 0x06a2b0, VA 0x1096a2b0: it stores the word at offset 0x48 of this object through its
// pointer argument, and returns that pointer. The class, method and parameter names are invented;
// the offset and the bytes are the binary's.

class UnkType_1096a2b0
{
public:
    int *GetUnk48(int *Out) const;

private:
    unsigned char unk_00[0x48];     // not read by this function
    int unk_48;
};

// UnkType_1096a2b0::GetUnk48
int *UnkType_1096a2b0::GetUnk48(int *Out) const
{
    *Out = unk_48;
    return Out;
}

// Destructor at VA 0x1096b1e0 of a class whose vtable is at VA 0x110c0158: calls the method at VA
// 0x10cd7a30, then runs the destructors of the base classes whose vtables are at VA 0x110bf398,
// 0x110bf2a8, each of which calls that method again, before the base destructor at VA 0x10cdc460.
// The class and method names are invented; the addresses are the binary's.

class UnkType_1096b1e0_Base
{
public:
    virtual ~UnkType_1096b1e0_Base();
    void Unk_10cd7a30();
};

class UnkType_110bf2a8 : public UnkType_1096b1e0_Base
{
public:
    virtual ~UnkType_110bf2a8()
    {
        Unk_10cd7a30();
    }
};

class UnkType_110bf398 : public UnkType_110bf2a8
{
public:
    virtual ~UnkType_110bf398()
    {
        Unk_10cd7a30();
    }
};

class UnkType_1096b1e0 : public UnkType_110bf398
{
public:
    virtual ~UnkType_1096b1e0();
};

// UnkType_1096b1e0::~UnkType_1096b1e0
UnkType_1096b1e0::~UnkType_1096b1e0()
{
    Unk_10cd7a30();
}

// File offset 0x6b210, VA 0x1096b210: it sets the four bytes that its pointer argument points to to
// zero. The class and method names are invented; the offset and the bytes are the binary's.

class UnkType_1096b210
{
public:
    void ClearFourBytes(unsigned char *Out);
};

// UnkType_1096b210::ClearFourBytes
void UnkType_1096b210::ClearFourBytes(unsigned char *Out)
{
    Out[0] = 0;
    Out[1] = 0;
    Out[2] = 0;
    Out[3] = 0;
}

// File offset 0x06b2d0, VA 0x1096b2d0: it stores the word at offset 0x48 of this object through its
// pointer argument, and returns that pointer. The class, method and parameter names are invented;
// the offset and the bytes are the binary's.

class UnkType_1096b2d0
{
public:
    int *GetUnk48(int *Out) const;

private:
    unsigned char unk_00[0x48];     // not read by this function
    int unk_48;
};

// UnkType_1096b2d0::GetUnk48
int *UnkType_1096b2d0::GetUnk48(int *Out) const
{
    *Out = unk_48;
    return Out;
}

// Method at VA 0x1096f1c0: passes this object, by reference, to the method at VA 0x1096f1e0 of the
// object its argument points to (that method searches an array of pointers for the referenced
// value) and returns its result. The class and method names are invented; the addresses are the
// binary's.

class UnkType_1096f1c0;

class UnkType_1096f1c0_1096f1e0
{
public:
    int Unk_1096f1e0(UnkType_1096f1c0* const& Item);
};

class UnkType_1096f1c0
{
public:
    int Unk_1096f1c0(UnkType_1096f1c0_1096f1e0* Array);
};

// UnkType_1096f1c0::Unk_1096f1c0
int UnkType_1096f1c0::Unk_1096f1c0(UnkType_1096f1c0_1096f1e0* Array)
{
    return Array->Unk_1096f1e0(this);
}
