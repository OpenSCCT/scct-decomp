// resource_players.cpp -- functions at file offsets 0x755860 to 0x755de0.

// File offset 0x755860, VA 0x11055860: it returns 1 when the word at 0x8 of the object is clear and
// the function at VA 0x11049c20 accepts the pointer at 0x0; otherwise it passes the object to the
// stdcall function at VA 0x1103c870 (which forwards it to slot 2 of the object at VA 0x111c88a0)
// and returns 0. The type and function names are invented; the offsets and the addresses are the
// binary's.

void __stdcall Unk_1103c870(void* Pointer);

int Unk_11049c20(void* Pointer);

struct UnkType_11055860
{
    void* unk_0;
    int unk_4;
    int unk_8;
};

// Unk_11055860
int Unk_11055860(UnkType_11055860* Object)
{
    if ( Object->unk_8 == 0 && Unk_11049c20(Object->unk_0) != 0 )
    {
        return 1;
    }
    Unk_1103c870(Object);
    return 0;
}

// File offset 0x755890, VA 0x11055890: when the word at 0x8 of the object is zero it passes the
// pointer at 0x0 to the stdcall function at VA 0x11049c70; it then passes the object to the stdcall
// function at VA 0x1103c870 (which forwards it to slot 2 of the object at VA 0x111c88a0). The type
// and function names are invented; the offsets and the addresses are the binary's.

void __stdcall Unk_11049c70(void* Pointer);

struct UnkType_11055890
{
    void* unk_0;
    int unk_4;
    int unk_8;
};

// Unk_11055890
void Unk_11055890(UnkType_11055890* Object)
{
    if ( Object->unk_8 == 0 )
    {
        Unk_11049c70(Object->unk_0);
    }
    Unk_1103c870(Object);
}

// File offset 0x755db0, VA 0x11055db0: it returns 1 when the word at 0x18 of the object is clear
// and the function at VA 0x11049c20 accepts the pointer at 0x0; otherwise it passes the object to
// the stdcall function at VA 0x1103c870 (which forwards it to slot 2 of the object at VA
// 0x111c88a0) and returns 0. The type and function names are invented; the offsets and the
// addresses are the binary's.

struct UnkType_11055db0
{
    void* unk_0;
    unsigned char unk_4[0x18 - 0x4];
    int unk_18;
};

// Unk_11055db0
int Unk_11055db0(UnkType_11055db0* Object)
{
    if ( Object->unk_18 == 0 && Unk_11049c20(Object->unk_0) != 0 )
    {
        return 1;
    }
    Unk_1103c870(Object);
    return 0;
}

// File offset 0x755de0, VA 0x11055de0: when the word at 0x18 of the object is zero it passes the
// pointer at 0x0 to the stdcall function at VA 0x11049c70; it then passes the object to the stdcall
// function at VA 0x1103c870 (which forwards it to slot 2 of the object at VA 0x111c88a0). The type
// and function names are invented; the offsets and the addresses are the binary's.

struct UnkType_11055de0
{
    void* unk_0;
    unsigned char unk_4[0x18 - 0x4];
    int unk_18;
};

// Unk_11055de0
void Unk_11055de0(UnkType_11055de0* Object)
{
    if ( Object->unk_18 == 0 )
    {
        Unk_11049c70(Object->unk_0);
    }
    Unk_1103c870(Object);
}
