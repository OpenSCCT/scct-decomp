// volumetric_sound_empty_calls.cpp -- functions at file offsets 0x469620 to 0x4698b0.

#include "dare_globals.h"

// volumetric_sound_empty_calls.cpp -- free function at VA 0x10d69620: calls the stdcall function at
// VA 0x1103c5d0 with the address of the global at VA 0x1131a5b4, its argument and 0x2c, and
// returns its result. All names are invented.
int __stdcall Unk_1103c5d0(void* Target, int Value, int Size);

// Unk_10d69620
int Unk_10d69620(int Value)
{
    return Unk_1103c5d0(&GUnk_1131a5b4, Value, 0x2c);
}

// volumetric_sound_empty_calls.cpp -- thiscall at VA 0x10d69640: calls the stdcall function pointer
// at VA 0x1131a5d0 with the dword at offset 0 and its argument. All names are invented.
class UnkType_10d69640
{
public:
    void Unk_10d69640(int Value);

private:
    int unk_00;
};

// UnkType_10d69640::Unk_10d69640
void UnkType_10d69640::Unk_10d69640(int Value)
{
    GUnk_1131a5d0(unk_00, Value);
}

// volumetric_sound_empty_calls.cpp -- thiscall at VA 0x10d69890: calls the stdcall function pointer
// at VA 0x1131a5c8 with the dword at offset 0 and its two arguments. All names are invented.
class UnkType_10d69890
{
public:
    void Unk_10d69890(int First, int Second);

private:
    int unk_00;
};

// UnkType_10d69890::Unk_10d69890
void UnkType_10d69890::Unk_10d69890(int First, int Second)
{
    GUnk_1131a5c8(unk_00, First, Second);
}

// volumetric_sound_empty_calls.cpp -- thiscall at VA 0x10d698b0: calls the stdcall function pointer
// at VA 0x1131a5c4 with the dword at offset 0 and its argument. All names are invented.
class UnkType_10d698b0
{
public:
    void Unk_10d698b0(int Value);

private:
    int unk_00;
};

// UnkType_10d698b0::Unk_10d698b0
void UnkType_10d698b0::Unk_10d698b0(int Value)
{
    GUnk_1131a5c4(unk_00, Value);
}
