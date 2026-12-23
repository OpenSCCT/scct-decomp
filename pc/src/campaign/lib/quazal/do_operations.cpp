// do_operations.cpp -- functions at file offsets 0x4b90c0 to 0x4d38e0.

#include "quazal_globals.h"

// File offset 0x4b90c0, VA 0x10db90c0: the virtual destructor destroys the members at offsets 0x2c
// and 0x20 (destructor at 0x10d8edb0) and then runs the base destructor at 0x10dd38e0. The class
// and member names are invented; the offset and the bytes are the binary's.

class UnkType_10db90c0_Base
{
public:
    unsigned char unk_4[0x1c];

    virtual ~UnkType_10db90c0_Base();
};

class UnkType_10db90c0_Member
{
public:
    unsigned char unk_0[0xc];

    ~UnkType_10db90c0_Member();
};

class UnkType_10db90c0 : public UnkType_10db90c0_Base
{
public:
    UnkType_10db90c0_Member unk_20;
    UnkType_10db90c0_Member unk_2c;

    virtual ~UnkType_10db90c0();
};

// UnkType_10db90c0::~UnkType_10db90c0
UnkType_10db90c0::~UnkType_10db90c0()
{
}

// File offset 0x4bbbd0, VA 0x10dbbbd0: the virtual destructor destroys the member at offset 0x20
// (destructor at 0x10d8edb0) and then runs the base destructor at 0x10dd38e0. The class and member
// names are invented; the offset and the bytes are the binary's.

class UnkType_10dbbbd0_Base
{
public:
    unsigned char unk_4[0x1c];

    virtual ~UnkType_10dbbbd0_Base();
};

class UnkType_10dbbbd0_Member
{
public:
    int unk_0;

    ~UnkType_10dbbbd0_Member();
};

class UnkType_10dbbbd0 : public UnkType_10dbbbd0_Base
{
public:
    UnkType_10dbbbd0_Member unk_20;

    virtual ~UnkType_10dbbbd0();
};

// UnkType_10dbbbd0::~UnkType_10dbbbd0
UnkType_10dbbbd0::~UnkType_10dbbbd0()
{
}

// File offset 0x4bc1c0, VA 0x10dbc1c0: it returns the object the function at 0x10dbc160 returns for
// Value, after calling the method at 0x10d9d3c0 of its member at offset 0x2c with Value. The
// function, class, method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10dbc1c0_Member
{
public:
    void Unk_10d9d3c0(int Value);
};

class UnkType_10dbc1c0_Item
{
public:
    unsigned char unk_0[0x2c];
    UnkType_10dbc1c0_Member unk_2c;
};

UnkType_10dbc1c0_Item* Unk_10dbc160(int Value);

// Unk_10dbc1c0
UnkType_10dbc1c0_Item* Unk_10dbc1c0(int Value)
{
    UnkType_10dbc1c0_Item* Item = Unk_10dbc160(Value);

    Item->unk_2c.Unk_10d9d3c0(Value);
    return Item;
}

// do_operations.cpp -- free function at VA 0x10dbd420: calls the method at VA 0x10961930
// of the global object at VA 0x1131b110 with 5 and the result of the free function at
// VA 0x10d98f30. All names are invented.
int Unk_10d98f30();

// Unk_10dbd420
void Unk_10dbd420()
{
    GUnk_1131b110.Unk_10961930(5, Unk_10d98f30());
}

// File offset 0x4bd4e0, VA 0x10dbd4e0: the virtual destructor destroys the member at offset 0x20
// (destructor at 0x10d8edb0) and then runs the base destructor at 0x10dd38e0. The class and member
// names are invented; the offset and the bytes are the binary's.

class UnkType_10dbd4e0_Base
{
public:
    unsigned char unk_4[0x1c];

    virtual ~UnkType_10dbd4e0_Base();
};

class UnkType_10dbd4e0_Member
{
public:
    int unk_0;

    ~UnkType_10dbd4e0_Member();
};

class UnkType_10dbd4e0 : public UnkType_10dbd4e0_Base
{
public:
    UnkType_10dbd4e0_Member unk_20;

    virtual ~UnkType_10dbd4e0();
};

// UnkType_10dbd4e0::~UnkType_10dbd4e0
UnkType_10dbd4e0::~UnkType_10dbd4e0()
{
}

// File offset 0x4d3430, VA 0x10dd3430: it calls the method at 0x10d84fd0 with Flags when every bit
// of Flags is set in the int at offset 0x10 of the object the function at 0x10d97fe0 returns. The
// class, function, method, member and parameter names are invented; the offset and the bytes are
// the binary's.

struct UnkType_10dd3430_Settings
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
};

UnkType_10dd3430_Settings* Unk_10d97fe0();

class UnkType_10dd3430
{
public:
    void Unk_10d84fd0(int Flags);
    void Unk_10dd3430(int Flags);
};

// UnkType_10dd3430::Unk_10dd3430
void UnkType_10dd3430::Unk_10dd3430(int Flags)
{
    if ( (Unk_10d97fe0()->unk_10 & Flags) == Flags )
    {
        Unk_10d84fd0(Flags);
    }
}

// File offset 0x4d38e0, VA 0x10dd38e0: the virtual destructor destroys the member at offset 0x10
// (destructor at 0x10d8edb0); the empty inline destructor of the base, whose vtable is at
// 0x1113e7bc, then installs the base vtable. The class and member names are invented; the offset
// and the bytes are the binary's.

class UnkType_1113e7bc
{
public:
    unsigned char unk_4[0xc];

    virtual ~UnkType_1113e7bc()
    {
    }
};

class UnkType_10dd38e0_Member
{
public:
    int unk_0;

    ~UnkType_10dd38e0_Member();
};

class UnkType_10dd38e0 : public UnkType_1113e7bc
{
public:
    UnkType_10dd38e0_Member unk_10;

    virtual ~UnkType_10dd38e0();
};

// UnkType_10dd38e0::~UnkType_10dd38e0
UnkType_10dd38e0::~UnkType_10dd38e0()
{
}
