// sndmanager_calls.cpp -- functions at file offsets 0x74f4f0 to 0x74fec0. Most pass their
// arguments to a method of the sound manager.

#include "sndmanager_methods.h"

// File offset 0x74f4f0, VA 0x1104f4f0: it returns 2 when the function at VA 0x110583f0 returns
// non-zero for its argument, and 1 otherwise. The function names are invented; the offset and the
// callee's address are the binary's.

int Unk_110583f0(int Value);

// Unk_1104f4f0
int Unk_1104f4f0(int Value)
{
    return Unk_110583f0(Value) ? 2 : 1;
}

// File offset 0x74f520, VA 0x1104f520: it passes its four arguments, the first by reference, to the
// method at VA 0x1105a6b0 of the object returned by the function at VA 0x11056900 (which returns
// the address of the global at VA 0x1132ea08). The type and function names are invented; the offset
// and the addresses are the binary's.

// Unk_1104f520
void Unk_1104f520(int First, int Second, int Third, int Fourth)
{
    Unk_11056900()->Unk_1105a6b0(First, Second, Third, Fourth);
}

// Free function at VA 0x1104f640: calls the method at VA 0x11057640 with its argument on the
// object returned by VA 0x11056900. All names are invented.

// Unk_1104f640
void Unk_1104f640(int Value)
{
    Unk_11056900()->Unk_11057640(Value);
}

// Free function at VA 0x1104f660: calls the method at VA 0x11057680 with its argument on the
// object returned by VA 0x11056900. All names are invented.

// Unk_1104f660
void Unk_1104f660(int Value)
{
    Unk_11056900()->Unk_11057680(Value);
}

// Free function at VA 0x1104f680: calls the method at VA 0x110587a0 with its argument on the
// object returned by VA 0x11056900. All names are invented.

// Unk_1104f680
void Unk_1104f680(int Value)
{
    Unk_11056900()->Unk_110587a0(Value);
}

// Free function at VA 0x1104f6a0: calls the method at VA 0x11057790 with its argument on the
// object returned by VA 0x11056900. All names are invented.

// Unk_1104f6a0
void Unk_1104f6a0(int Value)
{
    Unk_11056900()->Unk_11057790(Value);
}

// Free function at VA 0x1104f7c0: calls the method at VA 0x11057270 on the object returned by VA
// 0x11056900, then calls VA 0x110550f0. All names are invented.

void Unk_110550f0();

// Unk_1104f7c0
void Unk_1104f7c0()
{
    Unk_11056900()->Unk_11057270();
    Unk_110550f0();
}

// Free function at VA 0x1104f800: calls the method at VA 0x11057830 with its argument on the
// object returned by VA 0x11056900. All names are invented.

// Unk_1104f800
void Unk_1104f800(int Value)
{
    Unk_11056900()->Unk_11057830(Value);
}

// Free function at VA 0x1104f820: calls the method at VA 0x11057870 with its argument on the
// object returned by VA 0x11056900. All names are invented.

// Unk_1104f820
void Unk_1104f820(int Value)
{
    Unk_11056900()->Unk_11057870(Value);
}

// Free function at VA 0x1104f870: calls the method at VA 0x1105a5f0 with its two arguments on
// the object returned by VA 0x11056900. All names are invented.

// Unk_1104f870
void Unk_1104f870(int First, int Second)
{
    Unk_11056900()->Unk_1105a5f0(First, Second);
}

// Free function at VA 0x1104f8b0: calls the method at VA 0x110579d0 with its argument on the
// object returned by VA 0x11056900. All names are invented.

// Unk_1104f8b0
void Unk_1104f8b0(int Value)
{
    Unk_11056900()->Unk_110579d0(Value);
}

// File offset 0x74f920, VA 0x1104f920: it passes its five arguments to the method at VA
// 0x11058600 of the object returned by the function at VA 0x11056900 (which returns the address
// of the global at VA 0x1132ea08). The type and function names are invented; the offset and the
// addresses are the binary's.

// Unk_1104f920
void Unk_1104f920(int First, int Second, int Third, int Fourth, int Fifth)
{
    Unk_11056900()->Unk_11058600(First, Second, Third, Fourth, Fifth);
}

// Free function at VA 0x1104f950: calls the method at VA 0x1105a610 with its argument on the
// object returned by VA 0x11056900. All names are invented.

// Unk_1104f950
void Unk_1104f950(int Value)
{
    Unk_11056900()->Unk_1105a610(Value);
}

// Free function at VA 0x1104f970: calls the method at VA 0x11057b20 with its argument on the
// object returned by VA 0x11056900. All names are invented.

// Unk_1104f970
void Unk_1104f970(int Value)
{
    Unk_11056900()->Unk_11057b20(Value);
}

// Free function at VA 0x1104f990: calls the method at VA 0x11057b30 with its argument on the
// object returned by VA 0x11056900. All names are invented.

// Unk_1104f990
void Unk_1104f990(int Value)
{
    Unk_11056900()->Unk_11057b30(Value);
}

// Free function at VA 0x1104f9d0: calls the method at VA 0x11056d70 with its argument on the
// object returned by VA 0x11056900. All names are invented.

// Unk_1104f9d0
void Unk_1104f9d0(int Value)
{
    Unk_11056900()->Unk_11056d70(Value);
}

// Free function at VA 0x1104f9f0: calls the method at VA 0x11056db0 with its argument on the
// object returned by VA 0x11056900. All names are invented.

// Unk_1104f9f0
void Unk_1104f9f0(int Value)
{
    Unk_11056900()->Unk_11056db0(Value);
}

// File offset 0x74fa10, VA 0x1104fa10: it returns 2 when the function at VA 0x110583f0 returns
// non-zero for its argument, and 1 otherwise. The function names are invented; the offset and the
// callee's address are the binary's.

// Unk_1104fa10
int Unk_1104fa10(int Value)
{
    return Unk_110583f0(Value) ? 2 : 1;
}

// File offset 0x74fa40, VA 0x1104fa40, with the same body as the one at 0x74f520. It passes its
// four arguments, the first by reference, to the method at VA 0x1105a6b0 of the object returned
// by the function at VA 0x11056900 (which returns the address of the global at VA 0x1132ea08).
// The type and function names are invented; the offset and the addresses are the binary's.

// Unk_1104fa40
void Unk_1104fa40(int First, int Second, int Third, int Fourth)
{
    Unk_11056900()->Unk_1105a6b0(First, Second, Third, Fourth);
}

// File offset 0x74fa70, VA 0x1104fa70: it passes the words at 0x14 and 0x0 of the record its
// argument points to at 0x3c to the stdcall function at VA 0x1104b1f0 and returns the result. It
// has no this pointer. The class and function names are invented; the offset and the callee's
// address are the binary's.

int __stdcall Unk_1104b1f0(int First, int Second);

struct UnkType_1104fa70_Record
{
    int unk_0;
    unsigned char unk_4[0x14 - 0x4];
    int unk_14;
};

struct UnkType_1104fa70
{
    unsigned char unk_0[0x3c];
    UnkType_1104fa70_Record* unk_3c;
};

// Unk_1104fa70
int Unk_1104fa70(UnkType_1104fa70* Object)
{
    return Unk_1104b1f0(Object->unk_3c->unk_14, Object->unk_3c->unk_0);
}

// File offset 0x74fb50, VA 0x1104fb50: it returns 2 when the function at VA 0x110583f0 returns
// non-zero for its argument, and 1 otherwise. The function names are invented; the offset and the
// callee's address are the binary's.

// Unk_1104fb50
int Unk_1104fb50(int Value)
{
    return Unk_110583f0(Value) ? 2 : 1;
}

// File offset 0x74fb80, VA 0x1104fb80, with the same body as the one at 0x74f520. It passes its
// four arguments, the first by reference, to the method at VA 0x1105a6b0 of the object returned
// by the function at VA 0x11056900 (which returns the address of the global at VA 0x1132ea08).
// The type and function names are invented; the offset and the addresses are the binary's.

// Unk_1104fb80
void Unk_1104fb80(int First, int Second, int Third, int Fourth)
{
    Unk_11056900()->Unk_1105a6b0(First, Second, Third, Fourth);
}

// File offset 0x74fc80, VA 0x1104fc80: it passes its four arguments to the method at VA
// 0x11058960 of the object returned by the function at VA 0x11056900 (which returns the address
// of the global at VA 0x1132ea08). The type and function names are invented; the offset and the
// addresses are the binary's.

// Unk_1104fc80
void Unk_1104fc80(int First, int Second, int Third, int Fourth)
{
    Unk_11056900()->Unk_11058960(First, Second, Third, Fourth);
}

// Free function at VA 0x1104fcd0: calls the method at VA 0x11056950 with its two arguments on
// the object returned by VA 0x11056900. All names are invented.

// Unk_1104fcd0
void Unk_1104fcd0(int First, int Second)
{
    Unk_11056900()->Unk_11056950(First, Second);
}

// File offset 0x74fdc0, VA 0x1104fdc0: it passes its five arguments to the method at VA
// 0x11059330 of the object returned by the function at VA 0x11056900 (which returns the address
// of the global at VA 0x1132ea08). The type and function names are invented; the offset and the
// addresses are the binary's.

// Unk_1104fdc0
void Unk_1104fdc0(int First, int Second, int Third, int Fourth, int Fifth)
{
    Unk_11056900()->Unk_11059330(First, Second, Third, Fourth, Fifth);
}

// Free function at VA 0x1104fec0: calls the method at VA 0x11058830 with its argument on the
// object returned by VA 0x11056900. All names are invented.

// Unk_1104fec0
void Unk_1104fec0(int Value)
{
    Unk_11056900()->Unk_11058830(Value);
}
