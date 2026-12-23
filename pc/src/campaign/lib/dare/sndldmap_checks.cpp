// sndldmap_checks.cpp -- functions at file offsets 0x73d4f0 to 0x73ee40.

#include "dare_globals.h"

// File offset 0x73d4f0, VA 0x1103d4f0: it resets a record: it clears the word at 0x50, copies the
// empty string into the 0x21-character buffer at 0x54 through the stdcall function at VA
// 0x11049240, clears the words from 0x8 to 0x4c and sets the words at 0x0, 0x4, 0x28 and 0x2c to
// -2. The type and function names are invented; the offsets and the callee's address are the
// binary's.

void __stdcall Unk_11049240(char* Buffer, const char* Text, unsigned int Count);

struct UnkType_1103d4f0
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4c;
    int unk_50;
    char unk_54[0x21];
};

// Unk_1103d4f0
void Unk_1103d4f0(UnkType_1103d4f0* Record)
{
    Record->unk_50 = 0;
    Unk_11049240(Record->unk_54, "", 0x21);
    Record->unk_c = 0;
    Record->unk_34 = 0;
    Record->unk_30 = 0;
    Record->unk_8 = 0;
    Record->unk_18 = 0;
    Record->unk_1c = 0;
    Record->unk_40 = 0;
    Record->unk_44 = 0;
    Record->unk_20 = 0;
    Record->unk_24 = 0;
    Record->unk_48 = 0;
    Record->unk_4c = 0;
    Record->unk_10 = 0;
    Record->unk_14 = 0;
    Record->unk_38 = 0;
    Record->unk_3c = 0;
    Record->unk_0 = -2;
    Record->unk_28 = -2;
    Record->unk_4 = -2;
    Record->unk_2c = -2;
}

// File offset 0x73e600, VA 0x1103e600: it reports an error through the stdcall function at VA
// 0x1103c7d0 and returns 0 when the flag at VA 0x1132b970 is clear. Otherwise it returns 0 when the
// function at VA 0x1103dab0 rejects its arguments with 0; when the flag at VA 0x1132ba68 is set and
// that function rejects them with 1 it passes them and 0 to the function at VA 0x1103df30 and
// returns 0; it returns 1 otherwise. The function name is invented; the addresses are the binary's.

void __stdcall Unk_1103c7d0(int Level, const char* Message);

int Unk_1103dab0(int First, int Second, int Mode);

void Unk_1103df30(int First, int Second, int Mode);

// Unk_1103e600
int Unk_1103e600(int First, int Second)
{
    if ( GUnk_1132b970 == 0 )
    {
        Unk_1103c7d0(8, "ERROR: Project has not been initialized yet.");
        return 0;
    }
    if ( Unk_1103dab0(First, Second, 0) == 0 )
    {
        return 0;
    }
    if ( GUnk_1132ba68 != 0 && Unk_1103dab0(First, Second, 1) == 0 )
    {
        Unk_1103df30(First, Second, 0);
        return 0;
    }
    return 1;
}

// File offset 0x73ee40, VA 0x1103ee40: it checks every 8-byte entry of the record (the entries at
// 0x14, their count at 0x18): the object that the stdcall function at VA 0x11045de0 finds for the
// entry's first word is classified by the function at VA 0x1103efb0. It returns 2 as soon as one is
// classified 2, and does the same for the object at 0x10 when it is set, returning 0 when that is
// classified neither 1 nor 2. It returns 0 when an entry found nothing or was classified neither 1
// nor 2, and 1 otherwise. The type and function names are invented; the offsets and the addresses
// are the binary's.

struct UnkType_1103ee40_Object;

struct UnkType_1103ee40_Entry
{
    int unk_0;
    int unk_4;
};

struct UnkType_1103ee40_Record
{
    unsigned char unk_0[0x10];
    UnkType_1103ee40_Object* unk_10;
    UnkType_1103ee40_Entry* unk_14;
    int unk_18;
};

UnkType_1103ee40_Object* __stdcall Unk_11045de0(int Key);

int Unk_1103efb0(UnkType_1103ee40_Object* Object);

// Unk_1103ee40
int Unk_1103ee40(UnkType_1103ee40_Record* Record)
{
    UnkType_1103ee40_Entry* Entry;
    UnkType_1103ee40_Object* Object;
    int Failed;
    int Index;

    Entry = Record->unk_14;
    Failed = 0;
    for ( Index = 0; Index < Record->unk_18; Index++, Entry++ )
    {
        Object = Unk_11045de0(Entry->unk_0);
        if ( Object != 0 )
        {
            switch ( Unk_1103efb0(Object) )
            {
            case 1:
                continue;
            case 2:
                return 2;
            }
        }
        Failed = 1;
    }
    if ( Record->unk_10 != 0 )
    {
        switch ( Unk_1103efb0(Record->unk_10) )
        {
        case 1:
            break;
        case 2:
            return 2;
        default:
            Failed = 1;
        }
    }
    if ( Failed != 0 )
    {
        return 0;
    }
    return 1;
}
