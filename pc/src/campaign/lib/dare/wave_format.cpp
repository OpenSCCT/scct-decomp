// wave_format.cpp -- functions at file offsets 0x767ef0 to 0x768100.

// File offset 0x767ef0, VA 0x11067ef0: when the object its argument points to is set it calls the
// method at VA 0x11067c80 on it, passes it to the stdcall function at VA 0x1103c870 (which forwards
// it to slot 2 of the object at VA 0x111c88a0) and clears the pointer. The type and function names
// are invented; the offset and the addresses are the binary's.

void __stdcall Unk_1103c870(void* Pointer);

class UnkType_11067ef0
{
public:
    void Unk_11067c80();
};

// Unk_11067ef0
void Unk_11067ef0(UnkType_11067ef0** Object)
{
    UnkType_11067ef0* Current;

    Current = *Object;
    if ( Current != 0 )
    {
        Current->Unk_11067c80();
        Unk_1103c870(Current);
        *Object = 0;
    }
}

// File offset 0x768100, VA 0x11068100: when the 16-byte record its argument points to has 1 at 0x0,
// 0x10 at 0x4 and 1 or 2 at 0x8, it copies the record into this object and returns 1; otherwise it
// returns 0. The class, method and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_11068100
{
public:
    int Unk_11068100(const UnkType_11068100* Other);

    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

// UnkType_11068100::Unk_11068100
int UnkType_11068100::Unk_11068100(const UnkType_11068100* Other)
{
    int Valid;

    Valid = Other->unk_0 == 1 && Other->unk_4 == 0x10 && ( Other->unk_8 == 1 || Other->unk_8 == 2 );
    if ( !Valid )
    {
        return 0;
    }
    *this = *Other;
    return 1;
}
