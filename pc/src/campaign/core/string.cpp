// string.cpp -- functions at file offsets 0x7a90 to 0x92290.

#include "allocator_global.h"

// Method at VA 0x10907a90: returns whether the free function at VA 0x10ccae30 returns 0 for this
// string (its characters at 0x00, or an empty string when the count at 0x04 is 0) and the string
// its argument points to. The class, member and function names are invented; the offsets and the
// address are the binary's.

int Unk_10ccae30(const unsigned short* A, const unsigned short* B);

class UnkType_10907a90
{
public:
    int Unk_10907a90(const unsigned short* Other);

private:
    unsigned short* unk_00;
    int unk_04;
};

// UnkType_10907a90::Unk_10907a90
int UnkType_10907a90::Unk_10907a90(const unsigned short* Other)
{
    return Unk_10ccae30(unk_04 ? unk_00 : L"", Other) == 0;
}

// Method at VA 0x10907ad0: returns whether the free function at VA 0x10ccae30 returns nonzero for
// this string (its characters at 0x00, or an empty string when the count at 0x04 is 0) and the
// string its argument points to. The class, member and function names are invented; the offsets and
// the address are the binary's.

class UnkType_10907ad0
{
public:
    int Unk_10907ad0(const unsigned short* Other);

private:
    unsigned short* unk_00;
    int unk_04;
};

// UnkType_10907ad0::Unk_10907ad0
int UnkType_10907ad0::Unk_10907ad0(const unsigned short* Other)
{
    return Unk_10ccae30(unk_04 ? unk_00 : L"", Other) != 0;
}

// Method at VA 0x10909850: appends the wide string its argument points to to this one (character
// data at 0x00, count at 0x04 including the terminator): grows the count through the method at VA
// 0x10909590 by the length the free function at VA 0x10ccadc0 returns (plus one when this string is
// empty and the argument is not) and copies the characters with the free function at VA 0x10ccae50;
// returns this object. The class, member and method names are invented; the offsets and the
// addresses are the binary's.

int Unk_10ccadc0(const unsigned short* Text);

unsigned short* Unk_10ccae50(unsigned short* Dest, const unsigned short* Source);

class UnkType_10909850
{
public:
    UnkType_10909850& Unk_10909850(const unsigned short* Text);
    void Unk_10909590(int Count);

private:
    unsigned short* unk_00;
    int unk_04;
};

// UnkType_10909850::Unk_10909850
UnkType_10909850& UnkType_10909850::Unk_10909850(const unsigned short* Text)
{
    int Count = unk_04;
    if ( Count )
    {
        Unk_10909590(Unk_10ccadc0(Text));
        Unk_10ccae50(&unk_00[Count - 1], Text);
    }
    else if ( *Text )
    {
        Unk_10909590(Unk_10ccadc0(Text) + 1);
        Unk_10ccae50(unk_00, Text);
    }
    return *this;
}

// Method at VA 0x1091c190: appends a backslash to this string (its characters at 0x00, count at
// 0x04 including the terminator) through the method at VA 0x10909850 unless it is empty or already
// ends in one, then appends the string its argument points to the same way. The class, member and
// method names are invented; the offsets and the address are the binary's.

class UnkType_1091c190
{
public:
    void Unk_1091c190(const unsigned short* Text);
    UnkType_1091c190& Unk_10909850(const unsigned short* Text);

private:
    unsigned short* unk_00;
    int unk_04;
};

// UnkType_1091c190::Unk_1091c190
void UnkType_1091c190::Unk_1091c190(const unsigned short* Text)
{
    if ( unk_04 > 1 && unk_00[unk_04 - 2] != '\\' )
    {
        Unk_10909850(L"\\");
    }
    Unk_10909850(Text);
}

// Method at VA 0x10992290 assigning a zero-terminated wide string to a dynamic array of wide
// characters (data pointer at 0x00, count at 0x04, capacity at 0x08): unless the string is the
// array's own data, sets count and capacity to its length plus one (the function at VA 0x10ccadc0)
// or to 0 for an empty string, reallocates the data through virtual slot 1 of the allocator global
// at VA 0x111c88a0 with the tag "FArray::_WORD" and copies the characters; returns the array.
// guess: the engine's FString assignment from a character string. The class, member and method
// names are invented; the offsets and the addresses are the binary's.

int Unk_10ccadc0(const unsigned short* String);

extern "C" void* __cdecl memcpy(void* Dest, const void* Source, unsigned int Count);

class UnkType_10992290_String
{
public:
    UnkType_10992290_String& Unk_10992290(const unsigned short* Other);

    void Realloc()
    {
        unk_00 = (unsigned short*)GUnk_111c88a0->Realloc(
            unk_00, unk_08 * sizeof(unsigned short), L"FArray::_WORD");
    }

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10992290_String::Unk_10992290
UnkType_10992290_String& UnkType_10992290_String::Unk_10992290(const unsigned short* Other)
{
    if ( unk_00 != Other )
    {
        unk_04 = unk_08 = *Other ? Unk_10ccadc0(Other) + 1 : 0;
        Realloc();
        if ( unk_04 )
        {
            memcpy(unk_00, Other, unk_04 * sizeof(unsigned short));
        }
    }
    return *this;
}
