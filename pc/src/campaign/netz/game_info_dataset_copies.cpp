// game_info_dataset_copies.cpp -- functions at file offsets 0x73a6b0 to 0x73bab0.

#include "../lib/quazal/root_object_partial.h"

// File offset 0x73a6b0, VA 0x1103a6b0: a destructor with the same body as the one at 0x73a670: it
// installs the vtable at VA 0x111713a8, destroys the member at 0x44 (destructor at VA 0x1103b0d0)
// and runs the base destructor at VA 0x10da2740. The class names are invented; the offset and the
// addresses are the binary's.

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

class UnkType_1103a6b0 : public UnkType_10da2740
{
public:
    virtual ~UnkType_1103a6b0();

    UnkType_1103b0d0 unk_44;
};

// UnkType_1103a6b0::~UnkType_1103a6b0
UnkType_1103a6b0::~UnkType_1103a6b0()
{
}

// File offset 0x73bab0, VA 0x1103bab0: a constructor with the same body as the one at 0x73ba90: it
// runs the empty base's constructor at VA 0x10d9d560, then the constructor at VA 0x1103b1d0 on the
// 0x60-byte members at 0x0 and 0x60. The class names are invented; the offsets and the addresses
// are the binary's.

class UnkType_1103b1d0
{
public:
    UnkType_1103b1d0();

    unsigned char unk_0[0x60];
};

class UnkType_1103bab0 : public UnkType_10d9d560
{
public:
    UnkType_1103bab0();

    UnkType_1103b1d0 unk_0;
    UnkType_1103b1d0 unk_60;
};

// UnkType_1103bab0::UnkType_1103bab0
UnkType_1103bab0::UnkType_1103bab0()
{
}
