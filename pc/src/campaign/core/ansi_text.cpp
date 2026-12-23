// ansi_text.cpp -- functions at file offsets 0x3cce20 to 0x3d0d50.

// File offset 0x3cce20, VA 0x10ccce20: it narrows a zero-terminated sixteen-bit string into the
// bytes at Dest, replacing characters above 0xff with 0x7f, and returns Dest; a null Source returns
// null. It has no this pointer. The function and parameter names are invented; the bytes are the
// binary's.

// Unk_10ccce20
char* Unk_10ccce20(char* Dest, const unsigned short* Source)
{
    int Index;

    if ( Source == 0 )
    {
        return 0;
    }
    for ( Index = 0; Source[Index] != 0; Index++ )
    {
        Dest[Index] = Source[Index] < 0x100 ? Source[Index] : 0x7f;
    }
    Dest[Index] = 0;
    return Dest;
}

// File offset 0x3d0d10, VA 0x10cd0d10: it narrows Count sixteen-bit characters from Source into the
// bytes at Dest and returns Dest; a null Source leaves an empty string. It has no this pointer. The
// function and parameter names are invented; the bytes are the binary's.

// Unk_10cd0d10
char* Unk_10cd0d10(char* Dest, const unsigned short* Source, int Count)
{
    int Index;

    if ( Source != 0 )
    {
        for ( Index = 0; Index < Count; Index++ )
        {
            Dest[Index] = (char)Source[Index];
        }
        return Dest;
    }
    *Dest = 0;
    return Dest;
}

// A free function at VA 0x10cd0d50 that returns one more than the function at VA 0x10f32740 returns
// for its argument, or 1 when the argument is null. guess: the length of a string with its
// terminator. The function names are invented; the addresses are the binary's.

int Unk_10f32740(const char* Text);

// Unk_10cd0d50
int Unk_10cd0d50(const char* Text)
{
    if ( Text )
    {
        return Unk_10f32740(Text) + 1;
    }
    return 1;
}
