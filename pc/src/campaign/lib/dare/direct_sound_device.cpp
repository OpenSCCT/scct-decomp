// direct_sound_device.cpp -- functions at file offsets 0x751a60 to 0x753370.

// File offset 0x751a60, VA 0x11051a60: it sets bit 4 of the flags its second argument points to
// when the word at 0x28 of its first argument is zero, and otherwise bit 1 or bit 2 according to
// whether the word at 0x10 is non-zero. It has no this pointer. The class, function and member
// names are invented; the offset and the bytes are the binary's.

struct UnkType_11051a60
{
    unsigned char unk_0[0x10];
    int unk_10;
    unsigned char unk_14[0x28 - 0x14];
    int unk_28;
};

// Unk_11051a60
void Unk_11051a60(UnkType_11051a60* Object, unsigned int* Flags)
{
    if ( Object->unk_28 != 0 )
    {
        if ( Object->unk_10 != 0 )
        {
            *Flags |= 1;
        }
        else
        {
            *Flags |= 2;
        }
    }
    else
    {
        *Flags |= 4;
    }
}

// File offset 0x753370, VA 0x11053370: when the word at 0xc of the record is set and the word at
// 0x38 is not, it passes the record and its second argument to the stdcall function at VA
// 0x11052970; it then clears the word at 0x4. The type and function names are invented; the offsets
// and the callee's address are the binary's.

struct UnkType_11053370
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    unsigned char unk_10[0x38 - 0x10];
    int unk_38;
};

void __stdcall Unk_11052970(UnkType_11053370* Record, int Value);

// Unk_11053370
void __stdcall Unk_11053370(UnkType_11053370* Record, int Value)
{
    if ( Record->unk_c != 0 && Record->unk_38 == 0 )
    {
        Unk_11052970(Record, Value);
    }
    Record->unk_4 = 0;
}
