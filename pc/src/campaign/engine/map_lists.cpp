// map_lists.cpp -- functions at file offsets 0x1759d0 to 0x1e9c50.

#include "engine_globals.h"

// Returns the entry of the array at offset 0x70 of this, whose dword at offset 0x34 equals the
// argument, or null. An argument of -1 gives null at once. File offset 0x1759d0, VA 0x10a759d0. The
// class and method names are invented; the offsets are the binary's, and the entry type is a guess.

class UnkItem_10a759d0;

class UnkType_10a759d0
{
public:
    UnkItem_10a759d0 *UnkMethod_10a759d0(int Key);

private:
    unsigned char unk_00[0x70];     // not read by this function
    UnkItem_10a759d0 **unk_70;      // guess: array of pointers to items
    int unk_74;                     // count of items
};

class UnkItem_10a759d0
{
public:
    unsigned char unk_00[0x34];     // not read by this function
    int unk_34;
};

// UnkType_10a759d0::UnkMethod_10a759d0
UnkItem_10a759d0 *UnkType_10a759d0::UnkMethod_10a759d0(int Key)
{
    int i;

    if ( Key == -1 )
    {
        return 0;
    }
    for ( i = 0; i < unk_74; i++ )
    {
        if ( Key == unk_70[i]->unk_34 )
        {
            return unk_70[i];
        }
    }
    return 0;
}

// File offset 0x1e7db0, VA 0x10ae7db0: it stores at offset 0x94 the index of the first entry of the
// pointer array at offset 0x70 (count at 0x74) whose word at offset 0x34 equals its argument. The
// class, method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10ae7db0_Item
{
public:
    unsigned char unk_0[0x34];
    int unk_34;
};

class UnkType_10ae7db0
{
public:
    unsigned char unk_0[0x70];
    UnkType_10ae7db0_Item** unk_70;
    int unk_74;
    unsigned char unk_78[0x94 - 0x78];
    int unk_94;

    void Unk_10ae7db0(int Key);
};

// UnkType_10ae7db0::Unk_10ae7db0
void UnkType_10ae7db0::Unk_10ae7db0(int Key)
{
    bool Found = false;
    for ( int i = 0; i < unk_74 && !Found; i++ )
    {
        if ( unk_70[i]->unk_34 == Key )
        {
            unk_94 = i;
            Found = true;
        }
    }
}

// File offset 0x1e9990, VA 0x10ae9990: it returns the index of the 8-byte entry whose first word
// equals its first argument in the array at offset 0x7c (count at 0x80) when its second argument (a
// byte) is zero, or in the array at offset 0x88 (count at 0x8c) otherwise; -1 when there is none.
// The class, method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10ae9990_Pair
{
    int unk_0;
    int unk_4;
};

class UnkType_10ae9990
{
public:
    unsigned char unk_0[0x7c];
    UnkType_10ae9990_Pair* unk_7c;
    int unk_80;
    unsigned char unk_84[0x88 - 0x84];
    UnkType_10ae9990_Pair* unk_88;
    int unk_8c;

    int Unk_10ae9990(int Key, unsigned char Second);
};

// UnkType_10ae9990::Unk_10ae9990
int UnkType_10ae9990::Unk_10ae9990(int Key, unsigned char Second)
{
    int i;
    if ( !Second )
    {
        for ( i = 0; i < unk_80; i++ )
        {
            if ( unk_7c[i].unk_0 == Key )
            {
                return i;
            }
        }
        return -1;
    }
    for ( i = 0; i < unk_8c; i++ )
    {
        if ( unk_88[i].unk_0 == Key )
        {
            return i;
        }
    }
    return -1;
}

// Returns the address of the entry at the index argument of one of two 56-byte entry arrays of
// this, chosen by the flag argument, or null when the index is negative or not below the count of
// the chosen array. File offset 0x1e9a40, VA 0x10ae9a40. The class and method names are invented;
// the offsets are the binary's. The entry type and the meanings of the arrays are guesses.

class UnkType_10ae9a40Entry
{
public:
    unsigned char unk_00[0x38];
};

class UnkType_10ae9a40
{
public:
    UnkType_10ae9a40Entry *UnkMethod_10ae9a40(int index, bool flag);

private:
    unsigned char unk_00[0x94];     // not read by this function
    UnkType_10ae9a40Entry *unk_94;
    int unk_98;
    unsigned char unk_9c[0x04];     // not read by this function
    UnkType_10ae9a40Entry *unk_a0;
    int unk_a4;
};

// UnkType_10ae9a40::UnkMethod_10ae9a40
UnkType_10ae9a40Entry *UnkType_10ae9a40::UnkMethod_10ae9a40(int index, bool flag)
{
    if (index >= 0)
    {
        if (flag)
        {
            if (index < unk_a4)
                return &unk_a0[index];
        }
        else
        {
            if (index < unk_98)
                return &unk_94[index];
        }
    }
    return 0;
}

// Returns the first dword of the entry at the index argument of one of two 8-byte entry arrays of
// this, chosen by the flag argument, or -1 when the index is negative or not below the count of the
// chosen array. File offset 0x1e9a90, VA 0x10ae9a90. The class and method names are invented; the
// offsets are the binary's. The entry layout and the meanings of the arrays are guesses.

class UnkType_10ae9a90Entry
{
public:
    int unk_00;
    unsigned char unk_04[0x04];
};

class UnkType_10ae9a90
{
public:
    int UnkMethod_10ae9a90(int index, bool flag);

private:
    unsigned char unk_00[0x7c];     // not read by this function
    UnkType_10ae9a90Entry *unk_7c;
    int unk_80;
    unsigned char unk_84[0x04];     // not read by this function
    UnkType_10ae9a90Entry *unk_88;
    int unk_8c;
};

// UnkType_10ae9a90::UnkMethod_10ae9a90
int UnkType_10ae9a90::UnkMethod_10ae9a90(int index, bool flag)
{
    if (index < 0)
        return -1;
    if (flag)
    {
        if (index >= unk_8c)
            return -1;
        return unk_88[index].unk_00;
    }
    if (index >= unk_80)
        return -1;
    return unk_7c[index].unk_00;
}

// Thiscall method at VA 0x10ae9ad0 taking an index and a flag. It returns null for a negative index
// or one past the end of the chosen array: the array of 8-byte entries at 0x88 (count at 0x8c) when
// the flag is set, the one at 0x7c (count at 0x80) when it is clear. Otherwise it looks the entry's
// first word up through the method at VA 0x10a759d0 of the global object at VA 0x111fa2e0 and
// returns the result. The class, method and member names are invented.

struct UnkType_10ae9ad0_Entry
{
    int unk_0;
    int unk_4;
};

class UnkType_10ae9ad0
{
public:
    void* Unk_10ae9ad0(int Index, bool bFlag);

private:
    char unk_00[0x7c];
    UnkType_10ae9ad0_Entry* unk_7c;
    int unk_80;
    int unk_84;
    UnkType_10ae9ad0_Entry* unk_88;
    int unk_8c;
};

// UnkType_10ae9ad0::Unk_10ae9ad0
void* UnkType_10ae9ad0::Unk_10ae9ad0(int Index, bool bFlag)
{
    if ( Index < 0 )
    {
        return 0;
    }
    if ( bFlag )
    {
        if ( Index >= unk_8c )
        {
            return 0;
        }
        return GUnk_111fa2e0.Unk_10a759d0(unk_88[Index].unk_0);
    }
    if ( Index >= unk_80 )
    {
        return 0;
    }
    return GUnk_111fa2e0.Unk_10a759d0(unk_7c[Index].unk_0);
}

// Stdcall function at VA 0x10ae9b90. Given an object and a string, it returns the index of the
// first 16-byte entry of the object's array at 0xac whose leading string compares equal to the
// given one through the function at VA 0x10ccae30 (an empty string standing in for one with no
// characters), or -1. The type and function names are invented.

int Unk_10ccae30(const unsigned short* First, const unsigned short* Second);

class UnkType_10ae9b90_String
{
public:
    // UnkType_10ae9b90_String::operator*
    const unsigned short* operator*() const
    {
        return unk_4 ? unk_0 : L"";
    }

    // UnkType_10ae9b90_String::operator==
    bool operator==(const UnkType_10ae9b90_String& Other) const
    {
        return Unk_10ccae30(**this, *Other) == 0;
    }

private:
    unsigned short* unk_0;
    int unk_4;
    int unk_8;
};

struct UnkType_10ae9b90_Entry
{
    UnkType_10ae9b90_String unk_0;
    int unk_c;
};

struct UnkType_10ae9b90_Owner
{
    char unk_00[0xac];
    UnkType_10ae9b90_Entry* unk_ac;
    int unk_b0;
};

// Unk_10ae9b90
int __stdcall Unk_10ae9b90(UnkType_10ae9b90_Owner* Owner, const UnkType_10ae9b90_String& Name)
{
    for ( int i = 0; i < Owner->unk_b0; i++ )
    {
        if ( Owner->unk_ac[i].unk_0 == Name )
        {
            return i;
        }
    }
    return -1;
}

// Thiscall method at VA 0x10ae9c50. Given a string and a pointer to an index, it walks the index
// over the array of 12-byte entries, each beginning with a string, and returns 1 with the index
// left on the first entry whose string compares equal to the given one through the function at VA
// 0x10ccae30 (an empty string standing in for one with no characters), 0 when none does. The class,
// method and member names are invented.

class UnkType_10ae9c50_String
{
public:
    // UnkType_10ae9c50_String::operator*
    const unsigned short* operator*() const
    {
        return unk_4 ? unk_0 : L"";
    }

    // UnkType_10ae9c50_String::operator==
    bool operator==(const UnkType_10ae9c50_String& Other) const
    {
        return Unk_10ccae30(**this, *Other) == 0;
    }

private:
    unsigned short* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10ae9c50
{
public:
    int Unk_10ae9c50(const UnkType_10ae9c50_String& Name, int* Index);

private:
    UnkType_10ae9c50_String* unk_0;
    int unk_4;
    int unk_8;
};

// UnkType_10ae9c50::Unk_10ae9c50
int UnkType_10ae9c50::Unk_10ae9c50(const UnkType_10ae9c50_String& Name, int* Index)
{
    for ( *Index = 0; *Index < unk_4; (*Index)++ )
    {
        if ( unk_0[*Index] == Name )
        {
            return 1;
        }
    }
    return 0;
}
