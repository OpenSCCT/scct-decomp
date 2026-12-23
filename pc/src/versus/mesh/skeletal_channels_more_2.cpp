// skeletal_channels_more_2.cpp -- raises one value of an animation channel to at least a target

typedef int INT;
typedef float FLOAT;

// 0x90-byte element of the array at owner+0x100 (name unknown).
struct UnnamedEntry_c03c0
{
    char unk_0[0x38];
    INT Active;        // +0x38
    char unk_3c[0x5c - 0x3c];
    FLOAT Value;       // +0x5c
    INT Data;          // +0x60
    char unk_64[0x90 - 0x64];
};

struct UnnamedOwner_c03c0
{
    char unk_0[0x100];
    UnnamedEntry_c03c0 *Entries;  // +0x100
    INT NumEntries;               // +0x104
};


void __fastcall SetEntry_c03c0(INT Index, UnnamedOwner_c03c0 *Owner, INT Data, FLOAT Value)
{
    if ((Index >= 0 && Index < Owner->NumEntries) || !(Value >= 0.0f))
    {
        UnnamedEntry_c03c0 *E = &Owner->Entries[Index];
        E->Data = Data;
        E->Value = Value;
        E->Active = 1;
    }
}
