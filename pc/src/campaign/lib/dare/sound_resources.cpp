// sound_resources.cpp -- functions at file offsets 0x749840 to 0x74a380.

#include "multi_track_type.h"

// Free function at VA 0x11049840: passes its argument to the stdcall function at VA 0x1104b3b0,
// then to the cdecl function at VA 0x1104f640. All names are invented.

void __stdcall Unk_1104b3b0(int Value);

void Unk_1104f640(int Value);

// Unk_11049840
void Unk_11049840(int Value)
{
    Unk_1104b3b0(Value);
    Unk_1104f640(Value);
}

// Free function at VA 0x11049860: passes its argument to the stdcall function at VA 0x1104b740,
// then to the cdecl function at VA 0x1104f660. All names are invented.

void __stdcall Unk_1104b740(int Value);

void Unk_1104f660(int Value);

// Unk_11049860
void Unk_11049860(int Value)
{
    Unk_1104b740(Value);
    Unk_1104f660(Value);
}

// File offset 0x74a0a0, VA 0x1104a0a0: when the word at 0x0 of the record is clear it passes the
// word at 0x14 to the function at VA 0x1104f950 if the word at 0x4 is set, then clears the word at
// 0x10 and sets the word at 0x0 to 1. The type and function names are invented; the offsets and the
// callee's address are the binary's.

struct UnkType_1104a0a0
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
};

void Unk_1104f950(int Value);

// Unk_1104a0a0
void Unk_1104a0a0(UnkType_1104a0a0* Record)
{
    if ( Record->unk_0 == 0 )
    {
        if ( Record->unk_4 != 0 )
        {
            Unk_1104f950(Record->unk_14);
        }
        Record->unk_10 = 0;
        Record->unk_0 = 1;
    }
}

// Free function at VA 0x1104a380: calls the method at VA 0x1104bc90 on the object returned by VA
// 0x1104bca0, then calls VA 0x1104f7c0. All names are invented.

UnkType_1104bc90* Unk_1104bca0();

void Unk_1104f7c0();

// Unk_1104a380
void Unk_1104a380()
{
    Unk_1104bca0()->Unk_1104bc90();
    Unk_1104f7c0();
}
