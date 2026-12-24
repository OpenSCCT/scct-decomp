// session_info.cpp -- functions at file offsets 0x4b47e0 to 0x4b4d90.

#include "session_parts.h"
#include "root_object_partial.h"

// File offset 0x4b47e0, VA 0x10db47e0: the constructor runs the base constructor at 0x10d9d560 and
// clears the int at offset 0 and the short at offset 4. The class and member names are invented;
// the offset and the bytes are the binary's.

class UnkType_10db47e0_Base
{
public:
    UnkType_10db47e0_Base();
};

class UnkType_10db47e0 : public UnkType_10db47e0_Base
{
public:
    int unk_0;
    short unk_4;

    UnkType_10db47e0();
};

// UnkType_10db47e0::UnkType_10db47e0
UnkType_10db47e0::UnkType_10db47e0()
{
    unk_0 = 0;
    unk_4 = 0;
}

// Empty member destructor at VA 0x10db4810.

// Called by the destructor at VA 0x10d81cb0 for the member at offset 0xa44.
UnkType_10d81cb0_PartA44::~UnkType_10d81cb0_PartA44()
{
}

// File offset 0x4b4840, VA 0x10db4840: it copies Text into the wide string at offset 4 with the
// cdecl function at 0x10f331b9, or empties that string when Text is null. The class, function,
// method, member and parameter names are invented; the offset and the bytes are the binary's.

void Unk_10f331b9(unsigned short* Target, const unsigned short* Text);

class UnkType_10db4840
{
public:
    int unk_0;
    unsigned short unk_4[1];

    void Unk_10db4840(const unsigned short* Text);
};

// UnkType_10db4840::Unk_10db4840
void UnkType_10db4840::Unk_10db4840(const unsigned short* Text)
{
    if ( Text != 0 )
    {
        Unk_10f331b9(unk_4, Text);
    }
    else
    {
        unk_4[0] = 0;
    }
}

// File offset 0x4b4890, VA 0x10db4890: it stores the result of the cdecl function at 0x10d98200,
// called with -1, in the int at offset 0x104. The class, function, method and member names are
// invented; the offset and the bytes are the binary's.

int Unk_10d98200(int Value);

class UnkType_10db4890
{
public:
    unsigned char unk_0[0x104];
    int unk_104;

    void Unk_10db4890();
};

// UnkType_10db4890::Unk_10db4890
void UnkType_10db4890::Unk_10db4890()
{
    unk_104 = Unk_10d98200(-1);
}

// File offset 0x4b48d0, VA 0x10db48d0: the constructor runs the base constructor at 0x10d9d560 and
// clears the int at offset 0, the short at offset 4 and the int at offset 0x104. The class and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_10db48d0_Base
{
public:
    UnkType_10db48d0_Base();
};

class UnkType_10db48d0 : public UnkType_10db48d0_Base
{
public:
    int unk_0;
    short unk_4;
    unsigned char unk_6[0xfe];
    int unk_104;

    UnkType_10db48d0();
};

// UnkType_10db48d0::UnkType_10db48d0
UnkType_10db48d0::UnkType_10db48d0()
{
    unk_0 = 0;
    unk_4 = 0;
    unk_104 = 0;
}

// Constructor at VA 0x10db4be0: runs the empty base constructor at VA 0x10d9d560 and clears the
// dword at offset 0. All names are invented.

class UnkType_10db4be0 : public UnkType_10d9d560
{
public:
    UnkType_10db4be0();

private:
    int unk_00;
};

// UnkType_10db4be0::UnkType_10db4be0
UnkType_10db4be0::UnkType_10db4be0()
{
    unk_00 = 0;
}

// File offset 0x4b4c60, VA 0x10db4c60: the constructor runs the base constructor at 0x10d9d560 and
// empties the wide strings at offsets 0, 0x800 and 0x900. The class and member names are invented;
// the offset and the bytes are the binary's.

class UnkType_10db4c60_Base
{
public:
    UnkType_10db4c60_Base();
};

class UnkType_10db4c60 : public UnkType_10db4c60_Base
{
public:
    unsigned short unk_0[0x400];
    unsigned short unk_800[0x80];
    unsigned short unk_900[1];

    UnkType_10db4c60();
};

// UnkType_10db4c60::UnkType_10db4c60
UnkType_10db4c60::UnkType_10db4c60()
{
    unk_0[0] = 0;
    unk_800[0] = 0;
    unk_900[0] = 0;
}

// Empty member destructor at VA 0x10db4c90.

// Called by the destructor at VA 0x10d81cb0 for the member at offset 0x44.
UnkType_10d81cb0_Part44::~UnkType_10d81cb0_Part44()
{
}

// File offset 0x4b4d90, VA 0x10db4d90: the constructor runs the base constructor at 0x10d9d560 and
// empties the wide strings at offsets 0, 0x900 and 0x800. The class and member names are invented;
// the offset and the bytes are the binary's.

class UnkType_10db4d90_Base
{
public:
    UnkType_10db4d90_Base();
};

class UnkType_10db4d90 : public UnkType_10db4d90_Base
{
public:
    unsigned short unk_0[0x400];
    unsigned short unk_800[0x80];
    unsigned short unk_900[1];

    UnkType_10db4d90();
};

// UnkType_10db4d90::UnkType_10db4d90
UnkType_10db4d90::UnkType_10db4d90()
{
    unk_0[0] = 0;
    unk_900[0] = 0;
    unk_800[0] = 0;
}
