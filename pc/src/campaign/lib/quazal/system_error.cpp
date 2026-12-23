// system_error.cpp -- functions at file offsets 0x4977f0 to 0x498020.

#include "quazal_globals.h"

// Function at VA 0x10d977f0. Under the lock at 0x1131a6ec it stores the given code in the table at
// 0x1131a6f0 under the key returned by 0x10dbfa10, and under the lock at 0x1131a6d4 the fourth
// argument in the table at 0x1131a6d8 under the same kind of key. The locks are skipped while the
// flag at 0x1131a67c is set. The first two arguments are not read. The function and parameter names
// are invented.

unsigned int Unk_10dbfa10();

// Unk_10d977f0
void Unk_10d977f0(int First, int Second, unsigned int Code, int Fourth)
{
    if ( !GUnk_1131a67c )
    {
        GUnk_1131a6ec.Unk_10d8b2f0();
    }
    GUnk_1131a6f0.Unk_10d97620(Unk_10dbfa10()) = Code;
    if ( !GUnk_1131a67c )
    {
        GUnk_1131a6ec.Unk_10d8b300();
    }
    if ( !GUnk_1131a67c )
    {
        GUnk_1131a6d4.Unk_10d8b2f0();
    }
    GUnk_1131a6d8.Unk_10d97620(Unk_10dbfa10()) = Fourth;
    if ( !GUnk_1131a67c )
    {
        GUnk_1131a6d4.Unk_10d8b300();
    }
}

// Free function at VA 0x10d97880: calls the free function at VA 0x10d977f0 with four zero
// arguments. All names are invented.

void Unk_10d977f0(int A, int B, int C, int D);

// Unk_10d97880
void Unk_10d97880()
{
    Unk_10d977f0(0, 0, 0, 0);
}

// Free function at VA 0x10d978c0: calls the method at VA 0x10d976f0 on the global objects at VA
// 0x1131a6cc and 0x1131a6e4. All names are invented.

// Unk_10d978c0
void Unk_10d978c0()
{
    GUnk_1131a6cc.Unk_10d976f0();
    GUnk_1131a6e4.Unk_10d976f0();
}

// Thiscall at VA 0x10d98020: when the method at VA 0x10d97e40 of the global object at VA 0x1131a714
// returns an object, calls its method at VA 0x10dc2140 with the dword at offset 0. All names are
// invented.

class UnkType_10d98020
{
public:
    void Unk_10d98020();

private:
    int unk_00;
};

// UnkType_10d98020::Unk_10d98020
void UnkType_10d98020::Unk_10d98020()
{
    UnkType_1131a714_Item* Object = GUnk_1131a714.Unk_10d97e40();
    if (Object) {
        Object->Unk_10dc2140(unk_00);
    }
}
