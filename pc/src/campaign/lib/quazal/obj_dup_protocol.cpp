// obj_dup_protocol.cpp -- functions at file offsets 0x4a73f0 to 0x4a7ed0.

#include "root_object_partial.h"

// Constructor at VA 0x10da73f0: runs the empty base constructor at VA 0x10d9d560 and clears the
// dword at offset 0. All names are invented.

class UnkType_10da73f0 : public UnkType_10d9d560
{
public:
    UnkType_10da73f0();

private:
    int unk_00;
};

// UnkType_10da73f0::UnkType_10da73f0
UnkType_10da73f0::UnkType_10da73f0()
{
    unk_00 = 0;
}

// File offset 0x4a7450, VA 0x10da7450: the constructor runs the base constructor at 0x10d9d560 and
// clears the ints at offsets 0 and 4. The class and member names are invented; the offset and the
// bytes are the binary's.

class UnkType_10da7450_Base
{
public:
    UnkType_10da7450_Base();
};

class UnkType_10da7450 : public UnkType_10da7450_Base
{
public:
    int unk_0;
    int unk_4;

    UnkType_10da7450();
};

// UnkType_10da7450::UnkType_10da7450
UnkType_10da7450::UnkType_10da7450()
{
    unk_0 = 0;
    unk_4 = 0;
}

// File offset 0x4a7620, VA 0x10da7620: the virtual destructor destroys the member at offset 0x2c
// (destructor at 0x10dd6770) and the member at offset 8 (destructor at 0x10da7330) and then runs
// the base destructor at 0x10dd6b70. The class and member names are invented; the offset and the
// bytes are the binary's.

class UnkType_10da7620_Base
{
public:
    int unk_4;

    virtual ~UnkType_10da7620_Base();
};

class UnkType_10da7620_Member
{
public:
    unsigned char unk_0[0x24];

    ~UnkType_10da7620_Member();
};

class UnkType_10da7620_Member2
{
public:
    int unk_0;

    ~UnkType_10da7620_Member2();
};

class UnkType_10da7620 : public UnkType_10da7620_Base
{
public:
    UnkType_10da7620_Member unk_8;
    UnkType_10da7620_Member2 unk_2c;

    virtual ~UnkType_10da7620();
};

// UnkType_10da7620::~UnkType_10da7620
UnkType_10da7620::~UnkType_10da7620()
{
}

// File offset 0x4a76c0, VA 0x10da76c0: it passes the int at offset 0x40 to the cdecl function at
// 0x10d98f20 and then Value to the method at 0x10dd65c0 of the member at offset 0x2c. The class,
// function, method and member names are invented; the offset and the bytes are the binary's.

void Unk_10d98f20(int Value);

class UnkType_10da76c0_Member
{
public:
    void Unk_10dd65c0(int Value);
};

class UnkType_10da76c0
{
public:
    unsigned char unk_0[0x2c];
    UnkType_10da76c0_Member unk_2c;
    unsigned char unk_2d[0x13];
    int unk_40;

    void Unk_10da76c0(int Value);
};

// UnkType_10da76c0::Unk_10da76c0
void UnkType_10da76c0::Unk_10da76c0(int Value)
{
    Unk_10d98f20(unk_40);
    unk_2c.Unk_10dd65c0(Value);
}

// Thiscall at VA 0x10da7ed0: returns the pointer at offset 0 when the boolean method at VA
// 0x10d88810 on the same object returns true, else null. All names are invented.

class UnkType_10da7ed0
{
public:
    bool Unk_10d88810();
    void* Unk_10da7ed0();

private:
    void* unk_00;
};

// UnkType_10da7ed0::Unk_10da7ed0
void* UnkType_10da7ed0::Unk_10da7ed0()
{
    if (!Unk_10d88810()) {
        return 0;
    }
    return unk_00;
}
