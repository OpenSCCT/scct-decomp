// sndmanager_calls.cpp -- functions at file offsets 0x74f4f0 to 0x74fb50.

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

class UnkType_1104f520_Manager
{
public:
    void Unk_1105a6b0(const int& First, int Second, int Third, int Fourth);
};

UnkType_1104f520_Manager* Unk_11056900();

// Unk_1104f520
void Unk_1104f520(int First, int Second, int Third, int Fourth)
{
    Unk_11056900()->Unk_1105a6b0(First, Second, Third, Fourth);
}

// File offset 0x74fa10, VA 0x1104fa10: it returns 2 when the function at VA 0x110583f0 returns
// non-zero for its argument, and 1 otherwise. The function names are invented; the offset and the
// callee's address are the binary's.

// Unk_1104fa10
int Unk_1104fa10(int Value)
{
    return Unk_110583f0(Value) ? 2 : 1;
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
