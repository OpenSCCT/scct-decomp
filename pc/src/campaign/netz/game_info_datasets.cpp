// game_info_datasets.cpp -- functions at file offsets 0x73a670 to 0x73bc40.

#include "../lib/quazal/root_object_partial.h"

// File offset 0x73a670, VA 0x1103a670: a destructor: it installs the vtable at VA 0x111713a8,
// destroys the member at 0x44 (destructor at VA 0x1103b0d0) and runs the base destructor at VA
// 0x10da2740. The class names are invented; the offset and the addresses are the binary's.

class UnkType_10da2740
{
public:
    virtual ~UnkType_10da2740();

    unsigned char unk_4[0x44 - 0x4];
};

class UnkType_1103b0d0
{
public:
    ~UnkType_1103b0d0();
};

class UnkType_1103a670 : public UnkType_10da2740
{
public:
    virtual ~UnkType_1103a670();

    UnkType_1103b0d0 unk_44;
};

// UnkType_1103a670::~UnkType_1103a670
UnkType_1103a670::~UnkType_1103a670()
{
}

// File offset 0x73ba90, VA 0x1103ba90: a constructor: it runs the empty base's constructor at VA
// 0x10d9d560, then the constructor at VA 0x1103b1d0 on the 0x60-byte members at 0x0 and 0x60. The
// class names are invented; the offsets and the addresses are the binary's.

class UnkType_1103b1d0
{
public:
    UnkType_1103b1d0();

    unsigned char unk_0[0x60];
};

class UnkType_1103ba90 : public UnkType_10d9d560
{
public:
    UnkType_1103ba90();

    UnkType_1103b1d0 unk_0;
    UnkType_1103b1d0 unk_60;
};

// UnkType_1103ba90::UnkType_1103ba90
UnkType_1103ba90::UnkType_1103ba90()
{
}

// File offset 0x73bc40, VA 0x1103bc40: it stores 0x11 in the byte at 0x15 and the result of the
// method at VA 0x1103bc60 in the word at 0x18 of the record at 0x4, and returns the word at 0x0.
// The class, method and member names are invented; the offset and the callee's address are the
// binary's.

struct UnkType_1103bc40_Record
{
    unsigned char unk_0[0x15];
    unsigned char unk_15;
    unsigned char unk_16[0x18 - 0x16];
    int unk_18;
};

class UnkType_1103bc40
{
public:
    int Unk_1103bc40();
    int Unk_1103bc60();

    int unk_0;
    UnkType_1103bc40_Record* unk_4;
};

// UnkType_1103bc40::Unk_1103bc40
int UnkType_1103bc40::Unk_1103bc40()
{
    UnkType_1103bc40_Record* Record;
    int Value;

    Value = Unk_1103bc60();
    Record = unk_4;
    Record->unk_15 = 0x11;
    Record->unk_18 = Value;
    return unk_0;
}
