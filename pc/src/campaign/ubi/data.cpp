// data.cpp -- functions at file offsets 0x727bd0 to 0x72fdf0.

#include "ubi_globals.h"

// File offset 0x727bd0, VA 0x11027bd0: it passes the format string at VA 0x111e12c8 and the word at
// 0xc to the variadic runtime function at VA 0x10f364f2. The class, method and member names are
// invented; the offset and the addresses are the binary's.

extern "C" int __cdecl Unk_10f364f2(const char* Format, ...);

class UnkType_11027bd0
{
public:
    void Unk_11027bd0();

    unsigned char unk_0[0xc];
    int unk_c;
};

// UnkType_11027bd0::Unk_11027bd0
void UnkType_11027bd0::Unk_11027bd0()
{
    Unk_10f364f2(&GUnk_111e12c8, unk_c);
}

// File offset 0x72fcb0, VA 0x1102fcb0: it passes the format string at VA 0x111e12c8 and the word at
// 0xc to the variadic runtime function at VA 0x10f364f2; the function at 0x727bd0 has the same
// body. The class, method and member names are invented; the offset and the addresses are the
// binary's.

class UnkType_1102fcb0
{
public:
    void Unk_1102fcb0();

    unsigned char unk_0[0xc];
    int unk_c;
};

// UnkType_1102fcb0::Unk_1102fcb0
void UnkType_1102fcb0::Unk_1102fcb0()
{
    Unk_10f364f2(&GUnk_111e12c8, unk_c);
}

// File offset 0x72fdf0, VA 0x1102fdf0: it passes the format string at VA 0x111e17a4 and the word at
// 0x10 to the variadic runtime function at VA 0x10f364f2. The class, method and member names are
// invented; the offset and the addresses are the binary's.

class UnkType_1102fdf0
{
public:
    void Unk_1102fdf0();

    unsigned char unk_0[0x10];
    int unk_10;
};

// UnkType_1102fdf0::Unk_1102fdf0
void UnkType_1102fdf0::Unk_1102fdf0()
{
    Unk_10f364f2(&GUnk_111e17a4, unk_10);
}
