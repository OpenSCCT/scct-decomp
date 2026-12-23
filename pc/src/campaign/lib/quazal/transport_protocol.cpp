// transport_protocol.cpp -- functions at file offsets 0x49cca0 to 0x4cd970.

// Thiscall at VA 0x10d9cca0: passes its by-value argument by reference to the method at VA
// 0x10d9cbd0 of the member at offset 0xa4. All names are invented.

class UnkType_10d9cbd0
{
public:
    void Unk_10d9cbd0(const int& Value);
};

class UnkType_10d9cca0
{
public:
    void Unk_10d9cca0(int Value);

private:
    unsigned char unk_00[0xa4];
    UnkType_10d9cbd0 unk_a4;
};

// UnkType_10d9cca0::Unk_10d9cca0
void UnkType_10d9cca0::Unk_10d9cca0(int Value)
{
    unk_a4.Unk_10d9cbd0(Value);
}

// Thiscall method at VA 0x10d9ccd0. When its method at 0x10d95310 refuses, it reports the code
// 0xe000000e through 0x10d977f0 and returns false. Otherwise it passes 0 and 0 to its part at 0xa4
// (0x10d9cad0), stores the given key in its part at 0x70 (0x10d8eee0) and the given 16-bit value at
// 0xa0, deletes its object at 0x9c (destructor at 0x10d9d610) and replaces it with the one returned
// by the method at 0x10da8bd0 of the result of 0x10da9120 for this object, and returns true. The
// class, method and parameter names are invented.

struct UnkType_10d9ccd0_Key
{
    int unk_0;
};

class UnkType_10d9ccd0_Object
{
public:
    ~UnkType_10d9ccd0_Object();
};

class UnkType_10d9ccd0_Factory
{
public:
    UnkType_10d9ccd0_Object* Unk_10da8bd0();
};

class UnkType_10d9ccd0_KeyPart
{
public:
    void Unk_10d8eee0(const UnkType_10d9ccd0_Key& Key);

private:
    int unk_0;
};

class UnkType_10d9ccd0_List
{
public:
    void Unk_10d9cad0(int First, int Second);

private:
    int unk_0;
};

class UnkType_10d9ccd0;

void Unk_10d977f0(int First, int Second, unsigned int Code, int Fourth);

UnkType_10d9ccd0_Factory* __stdcall Unk_10da9120(UnkType_10d9ccd0* Owner);

class UnkType_10d9ccd0
{
public:
    bool Unk_10d9ccd0(UnkType_10d9ccd0_Key Key, unsigned short Value);
    bool Unk_10d95310();

private:
    unsigned char unk_0[0x70];
    UnkType_10d9ccd0_KeyPart unk_70;
    unsigned char unk_74[0x28];
    UnkType_10d9ccd0_Object* unk_9c;
    unsigned short unk_a0;
    UnkType_10d9ccd0_List unk_a4;
};

// UnkType_10d9ccd0::Unk_10d9ccd0
bool UnkType_10d9ccd0::Unk_10d9ccd0(UnkType_10d9ccd0_Key Key, unsigned short Value)
{
    if ( !Unk_10d95310() )
    {
        Unk_10d977f0(0, 0, 0xe000000e, 0);
        return false;
    }
    unk_a4.Unk_10d9cad0(0, 0);
    unk_70.Unk_10d8eee0(Key);
    unk_a0 = Value;
    if ( unk_9c != 0 )
    {
        delete unk_9c;
        unk_9c = 0;
    }
    unk_9c = Unk_10da9120(this)->Unk_10da8bd0();
    return true;
}

// Constructor at VA 0x10d9cd60: runs the base constructor at VA 0x10dcd730 and clears the dwords at
// offsets 0x14 and 0x18. All names are invented.

class UnkType_10d9cd60_Base
{
public:
    UnkType_10d9cd60_Base();

private:
    unsigned char unk_00[0x14];
};

class UnkType_10d9cd60 : public UnkType_10d9cd60_Base
{
public:
    UnkType_10d9cd60();

private:
    int unk_14;
    int unk_18;
};

// UnkType_10d9cd60::UnkType_10d9cd60
UnkType_10d9cd60::UnkType_10d9cd60()
{
    unk_14 = 0;
    unk_18 = 0;
}

// Thiscall method at VA 0x10d9cde0, from TransportProtocol.cpp (the wide file name and line 82 it
// passes to the allocating operator new). It creates a 0x14-byte object with 0x400 (constructor at
// 0x10dcdff0), hands it the value the given object's method at 0x10d9d680 returns (0x10dce1e0) and
// 0 (0x10dce260), passes it to the method at 0x10dcdab0 of the object at 0x14 and to the second
// virtual method of the object at 0x18 when they exist, and returns it. The class, method and
// parameter names are invented.

void* operator new(unsigned int Size, const unsigned short* File, int Line);

class UnkType_10d9cde0_Source
{
public:
    int Unk_10d9d680();
};

class UnkType_10d9cde0_Buffer
{
public:
    UnkType_10d9cde0_Buffer(int Size);
    void Unk_10dce1e0(int Value);
    void Unk_10dce260(int Value);

private:
    unsigned char unk_0[0x14];
};

class UnkType_10d9cde0_First
{
public:
    void Unk_10dcdab0(UnkType_10d9cde0_Buffer* Buffer);
};

class UnkType_10d9cde0_Second
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(UnkType_10d9cde0_Buffer* Buffer);
};

class UnkType_10d9cde0
{
public:
    UnkType_10d9cde0_Buffer* Unk_10d9cde0(UnkType_10d9cde0_Source* Source);

private:
    unsigned char unk_0[0x14];
    UnkType_10d9cde0_First* unk_14;
    UnkType_10d9cde0_Second* unk_18;
};

// UnkType_10d9cde0::Unk_10d9cde0
UnkType_10d9cde0_Buffer* UnkType_10d9cde0::Unk_10d9cde0(UnkType_10d9cde0_Source* Source)
{
    UnkType_10d9cde0_Buffer* Buffer;

    Buffer = new(L"TransportProtocol.cpp", 0x52) UnkType_10d9cde0_Buffer(0x400);
    Buffer->Unk_10dce1e0(Source->Unk_10d9d680());
    Buffer->Unk_10dce260(0);
    if ( unk_14 )
    {
        unk_14->Unk_10dcdab0(Buffer);
    }
    if ( unk_18 )
    {
        unk_18->VirtualSlot1(Buffer);
    }
    return Buffer;
}

// Thiscall method at VA 0x10d9cf60. It passes the given source to the fourth virtual method of its
// object at 0x18 and to the method at 0x10dcdc10 of its object at 0x14, when present. When the
// source's method at 0x10dcde90 accepts 0, it calls the source's method at 0x10dcde80 and allocates
// a 0x30-byte object (tagged "TransportProtocol.cpp", line 0x3b) built from the source
// (0x10d9ec70). It returns the object when its method at 0x10d9e1b0 returns true, else deletes it
// (destructor at 0x10d9d610) and returns null, as it does when the source refuses. The class,
// method and parameter names are invented.

class UnkType_10d9cf60_Source
{
public:
    bool Unk_10dcde90(int Value);
    void Unk_10dcde80();
};

class UnkType_10d9cf60_Listener
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3(UnkType_10d9cf60_Source* Source);
};

class UnkType_10d9cf60_Notified
{
public:
    void Unk_10dcdc10(UnkType_10d9cf60_Source* Source);
};

class UnkType_10d9cf60_Object
{
public:
    UnkType_10d9cf60_Object(UnkType_10d9cf60_Source* Source);
    ~UnkType_10d9cf60_Object();
    bool Unk_10d9e1b0();

private:
    unsigned char unk_0[0x30];
};

class UnkType_10d9cf60
{
public:
    UnkType_10d9cf60_Object* Unk_10d9cf60(UnkType_10d9cf60_Source* Source);

private:
    unsigned char unk_0[0x14];
    UnkType_10d9cf60_Notified* unk_14;
    UnkType_10d9cf60_Listener* unk_18;
};

// UnkType_10d9cf60::Unk_10d9cf60
UnkType_10d9cf60_Object* UnkType_10d9cf60::Unk_10d9cf60(UnkType_10d9cf60_Source* Source)
{
    if ( unk_18 != 0 )
    {
        unk_18->VirtualSlot3(Source);
    }
    if ( unk_14 != 0 )
    {
        unk_14->Unk_10dcdc10(Source);
    }
    if ( Source->Unk_10dcde90(0) )
    {
        Source->Unk_10dcde80();

        UnkType_10d9cf60_Object* Object =
            new(L"TransportProtocol.cpp", 0x3b) UnkType_10d9cf60_Object(Source);

        if ( Object->Unk_10d9e1b0() )
        {
            return Object;
        }
        delete Object;
    }
    return 0;
}

// File offset 0x4cd730, VA 0x10dcd730: the constructor installs the vtable at 0x11144448 and builds
// the member at offset 4, whose inline constructor stores the result of its method at 0x10dcd270 at
// its offset 4 and clears its offset 8. The class, method and member names are invented; the offset
// and the bytes are the binary's.

class UnkType_10dcd270
{
public:
    int unk_0;
    int unk_4;
    int unk_8;

    UnkType_10dcd270()
    {
        unk_4 = Unk_10dcd270();
        unk_8 = 0;
    }

    int Unk_10dcd270();
};

class UnkType_10dcd730
{
public:
    UnkType_10dcd270 unk_4;

    UnkType_10dcd730();

    virtual void VirtualSlot0();
};

// UnkType_10dcd730::UnkType_10dcd730
UnkType_10dcd730::UnkType_10dcd730()
{
}

// File offset 0x4cd970, VA 0x10dcd970: the destructor destroys the members at offsets 0x4c and 0x14
// (destructor at 0x10ddd4f0) and the member at offset 0x10 (destructor at 0x10d8b2e0); the empty
// inline destructor of the base, whose vtable is at 0x11144480, then installs the base vtable. The
// class and member names are invented; the offset and the bytes are the binary's.

class UnkType_11144480
{
public:
    unsigned char unk_4[0xc];

    virtual ~UnkType_11144480()
    {
    }
};

class UnkType_10dcd970_Member
{
public:
    int unk_0;

    ~UnkType_10dcd970_Member();
};

class UnkType_10dcd970_Member2
{
public:
    unsigned char unk_0[0x38];

    ~UnkType_10dcd970_Member2();
};

class UnkType_10dcd970 : public UnkType_11144480
{
public:
    UnkType_10dcd970_Member unk_10;
    UnkType_10dcd970_Member2 unk_14;
    UnkType_10dcd970_Member2 unk_4c;

    virtual ~UnkType_10dcd970();
};

// UnkType_10dcd970::~UnkType_10dcd970
UnkType_10dcd970::~UnkType_10dcd970()
{
}
