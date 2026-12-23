// hk_debug_display.cpp -- functions at file offsets 0x5772e0 to 0x578510.

// Free function at VA 0x10e772e0: passes the member at 0x0c of its argument and the argument itself
// to the cdecl function at VA 0x10e77070. All names are invented.

struct UnkType_10e772e0
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
};

void Unk_10e77070(int Value, UnkType_10e772e0* Object);

// Unk_10e772e0
void Unk_10e772e0(UnkType_10e772e0* Object)
{
    Unk_10e77070(Object->unk_0c, Object);
}

// File offset 0x5776c0, VA 0x10e776c0: it finds Value in the pointer array at offset 8 (count at
// offset 0xc) and, when found, removes it by moving the last element into its place. The class,
// method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10e776c0_Array
{
    void** Data;
    int Num;

    int FindIndex(void* Value) const
    {
        int i;

        for ( i = 0; i < Num; i++ )
        {
            if ( Data[i] == Value )
            {
                return i;
            }
        }
        return -1;
    }
};

class UnkType_10e776c0
{
public:
    int unk_0;
    int unk_4;
    UnkType_10e776c0_Array unk_8;

    void Unk_10e776c0(void* Value);
};

// UnkType_10e776c0::Unk_10e776c0
void UnkType_10e776c0::Unk_10e776c0(void* Value)
{
    int Index = unk_8.FindIndex(Value);

    if ( Index >= 0 )
    {
        unk_8.Data[Index] = unk_8.Data[--unk_8.Num];
    }
}

// Thiscall method at VA 0x10e78510: when the byte at 0x14 is set and its argument is not null,
// passes the argument to the cdecl function at VA 0x10e77230. The class and method names are
// invented.

void Unk_10e77230(void* Pointer);

class UnkType_10e78510
{
public:
    void Unk_10e78510(void* Pointer);

private:
    int unk_00[5];
    unsigned char unk_14;
};

// UnkType_10e78510::Unk_10e78510
void UnkType_10e78510::Unk_10e78510(void* Pointer)
{
    if ( unk_14 && Pointer )
    {
        Unk_10e77230(Pointer);
    }
}
