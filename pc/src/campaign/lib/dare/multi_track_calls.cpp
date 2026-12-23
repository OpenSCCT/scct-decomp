// multi_track_calls.cpp -- functions at file offsets 0x74bab0 to 0x74bc90.

#include "multi_track_type.h"

// File offset 0x74bab0, VA 0x1104bab0: when the word at 0x4 of the record is zero it passes the
// word at 0x10 to the method at VA 0x110572b0 of the object returned by the function at VA
// 0x11056900 (which returns the address of the global at VA 0x1132ea08). The type and function
// names are invented; the offsets and the addresses are the binary's.

class UnkType_1104bab0_Manager
{
public:
    void Unk_110572b0(int Value);
};

UnkType_1104bab0_Manager* Unk_11056900();

struct UnkType_1104bab0
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
};

// Unk_1104bab0
void __stdcall Unk_1104bab0(UnkType_1104bab0* Record)
{
    if ( Record->unk_4 == 0 )
    {
        Unk_11056900()->Unk_110572b0(Record->unk_10);
    }
}

// File offset 0x74bc20, VA 0x1104bc20: a stdcall function that passes its three arguments to the
// function at VA 0x110580f0. The function names are invented; the offset and the callee's address
// are the binary's.

void Unk_110580f0(int First, int Second, int Third);

// Unk_1104bc20
void __stdcall Unk_1104bc20(int First, int Second, int Third)
{
    Unk_110580f0(First, Second, Third);
}

// File offset 0x74bc40, VA 0x1104bc40: a stdcall function that returns 2 when the function at VA
// 0x110583f0 returns non-zero for its argument, and 1 otherwise. The function names are invented;
// the offset and the callee's address are the binary's.

int Unk_110583f0(int Value);

// Unk_1104bc40
int __stdcall Unk_1104bc40(int Value)
{
    return Unk_110583f0(Value) ? 2 : 1;
}

// File offset 0x74bc60, VA 0x1104bc60: a stdcall function that passes its two arguments to the
// function at VA 0x11058490. The function names are invented; the offset and the callee's address
// are the binary's.

void Unk_11058490(int First, int Second);

// Unk_1104bc60
void __stdcall Unk_1104bc60(int First, int Second)
{
    Unk_11058490(First, Second);
}

// Empty member method at VA 0x1104bc90.

// UnkType_1104bc90::Unk_1104bc90
void UnkType_1104bc90::Unk_1104bc90()
{
}
