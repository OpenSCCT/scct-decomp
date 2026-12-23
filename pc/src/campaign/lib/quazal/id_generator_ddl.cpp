// id_generator_ddl.cpp -- functions at file offsets 0x4d2d50 to 0x4d32d0.

#include "id_generator_member.h"

// File offset 0x4d2d50, VA 0x10dd2d50: it passes the address of each of the two ints Pair points to
// to the method at 0x10d9df90 of Target; the other three arguments are unused. The class, method
// and parameter names are invented; the offset and the bytes are the binary's.

class UnkType_10dd2d50_Target
{
public:
    void Unk_10d9df90(int* Value);
};

class UnkType_10dd2d50
{
public:
    void Unk_10dd2d50(int Unused1, int* Pair, int Unused2, UnkType_10dd2d50_Target* Target,
                      int Unused3);
};

// UnkType_10dd2d50::Unk_10dd2d50
void UnkType_10dd2d50::Unk_10dd2d50(int Unused1, int* Pair, int Unused2,
                                    UnkType_10dd2d50_Target* Target, int Unused3)
{
    Target->Unk_10d9df90(Pair);
    Target->Unk_10d9df90(Pair + 1);
}

// File offset 0x4d32d0, VA 0x10dd32d0: the virtual destructor destroys the member at offset 0x44
// (destructor at 0x10de99f0) and then runs the base destructor at 0x10da2740. The class and member
// names are invented; the offset and the bytes are the binary's.

class UnkType_10dd32d0_Base
{
public:
    unsigned char unk_4[0x40];

    virtual ~UnkType_10dd32d0_Base();
};

class UnkType_10dd32d0 : public UnkType_10dd32d0_Base
{
public:
    UnkType_10dd32d0_Member unk_44;

    virtual ~UnkType_10dd32d0();
};

// UnkType_10dd32d0::~UnkType_10dd32d0
UnkType_10dd32d0::~UnkType_10dd32d0()
{
}
