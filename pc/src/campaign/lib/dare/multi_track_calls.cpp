// multi_track_calls.cpp -- functions at file offsets 0x74bab0 to 0x74c9f0.

#include "multi_track_type.h"
#include "sndmanager_methods.h"

// The record the functions below read. Its name is invented; the offsets are the binary's.
struct UnkType_1104bab0
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
};

// File offset 0x74bab0, VA 0x1104bab0: when the word at 0x4 of the record is zero it passes the
// word at 0x10 to the method at VA 0x110572b0 of the object returned by the function at VA
// 0x11056900 (which returns the address of the global at VA 0x1132ea08). The type and function
// names are invented; the offsets and the addresses are the binary's.

// Unk_1104bab0
void __stdcall Unk_1104bab0(UnkType_1104bab0* Record)
{
    if ( Record->unk_4 == 0 )
    {
        Unk_11056900()->Unk_110572b0(Record->unk_10);
    }
}

// File offset 0x74bad0, VA 0x1104bad0, with the same body as the one at 0x74bab0. When the word
// at 0x4 of the record is zero it passes the word at 0x10 to the method at VA 0x110572b0 of the
// object returned by the function at VA 0x11056900 (which returns the address of the global at
// VA 0x1132ea08). The type and function names are invented; the offsets and the addresses are
// the binary's.

// Unk_1104bad0
void __stdcall Unk_1104bad0(UnkType_1104bab0* Record)
{
    if ( Record->unk_4 == 0 )
    {
        Unk_11056900()->Unk_110572b0(Record->unk_10);
    }
}

// File offset 0x74bb70, VA 0x1104bb70: it returns 0xffff0000 when the word at 0x4 of the record
// is set; otherwise it passes the word at 0x10 and 0 to the method at VA 0x11059980 of the
// object returned by the function at VA 0x11056900 (which returns the address of the global at
// VA 0x1132ea08) and returns its result. The type and function names are invented; the offsets
// and the addresses are the binary's.

// Unk_1104bb70
int __stdcall Unk_1104bb70(UnkType_1104bab0* Record)
{
    if ( Record->unk_4 == 0 )
    {
        return Unk_11056900()->Unk_11059980(Record->unk_10, 0);
    }
    return 0xffff0000;
}

// File offset 0x74bba0, VA 0x1104bba0: it returns 0xffff0000 when the word at 0x4 of the record
// is set; otherwise it passes the word at 0x10 and 1 to the method at VA 0x11059980 of the
// object returned by the function at VA 0x11056900 (which returns the address of the global at
// VA 0x1132ea08) and returns its result. The type and function names are invented; the offsets
// and the addresses are the binary's.

// Unk_1104bba0
int __stdcall Unk_1104bba0(UnkType_1104bab0* Record)
{
    if ( Record->unk_4 == 0 )
    {
        return Unk_11056900()->Unk_11059980(Record->unk_10, 1);
    }
    return 0xffff0000;
}

// File offset 0x74bbd0, VA 0x1104bbd0: it returns 0xffff0000 when the word at 0x4 of the record
// is set; otherwise it passes the word at 0x10 and 2 to the method at VA 0x11059980 of the
// object returned by the function at VA 0x11056900 (which returns the address of the global at
// VA 0x1132ea08) and returns its result. The type and function names are invented; the offsets
// and the addresses are the binary's.

// Unk_1104bbd0
int __stdcall Unk_1104bbd0(UnkType_1104bab0* Record)
{
    if ( Record->unk_4 == 0 )
    {
        return Unk_11056900()->Unk_11059980(Record->unk_10, 2);
    }
    return 0xffff0000;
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

// File offset 0x74c8a0, VA 0x1104c8a0: for a record whose word at 0x4 is clear it asks the
// method at VA 0x11059e50 of the object returned by the function at VA 0x11056900 about the
// record's word at 0x10 and the second argument, returning 1 when that succeeds and otherwise
// passing the word at 0xc to the method at VA 0x1104be90; any record not handled that way goes
// to the method at VA 0x1104c570, and the result is 0. The type, method and parameter names are
// invented; the offsets and the addresses are the binary's.

class UnkType_1104c8a0
{
public:
    void Unk_1104be90(int Value);
    void Unk_1104c570(UnkType_1104bab0* Record);
    int Unk_1104c8a0(UnkType_1104bab0* Record, int Arg);
};

// UnkType_1104c8a0::Unk_1104c8a0
int UnkType_1104c8a0::Unk_1104c8a0(UnkType_1104bab0* Record, int Arg)
{
    if ( Record != 0 )
    {
        if ( Record->unk_4 == 0 )
        {
            if ( Unk_11056900()->Unk_11059e50(Record->unk_10, Arg) == 0 )
            {
                Unk_1104be90(Record->unk_c);
            }
            else
            {
                return 1;
            }
        }
        Unk_1104c570(Record);
    }
    return 0;
}

// File offset 0x74c9f0, VA 0x1104c9f0: for a record whose word at 0x4 is clear it asks the
// method at VA 0x11059dd0 of the object returned by the function at VA 0x11056900 about the
// record's word at 0x10, passing it on to that object's method at VA 0x11059d50 when that
// succeeds, and passes the word at 0xc to the method at VA 0x1104be90; every record is then
// passed to the method at VA 0x1104c570. The type, method and parameter names are invented; the
// offsets and the addresses are the binary's.

class UnkType_1104c9f0
{
public:
    void Unk_1104be90(int Value);
    void Unk_1104c570(UnkType_1104bab0* Record);
    void Unk_1104c9f0(UnkType_1104bab0* Record);
};

// UnkType_1104c9f0::Unk_1104c9f0
void UnkType_1104c9f0::Unk_1104c9f0(UnkType_1104bab0* Record)
{
    if ( Record == 0 )
    {
        return;
    }
    if ( Record->unk_4 == 0 )
    {
        if ( Unk_11056900()->Unk_11059dd0(Record->unk_10) == 0 )
        {
            Unk_1104be90(Record->unk_c);
            Unk_1104c570(Record);
            return;
        }
        Unk_11056900()->Unk_11059d50(Record->unk_10);
        Unk_1104be90(Record->unk_c);
    }
    Unk_1104c570(Record);
}
