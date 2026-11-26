// campaign_leaf_32f460.cpp -- method at VA 0x10c2f460: stores at 0x96c of Target the float at 0x5c
// of Entry times its float at 0x60 plus half the float at 0x75c of the object at 0x78 of the object
// at 0x4c, clamped to 0..its float at 0x58; then adds that float at 0x75c to the float at 0x60 and,
// once it passes the float at 0x58, stops it there, sets flag 1 at 0x8, clears flag 8 at 0x748 of
// Target and, when flag 1 at 0x74 of Entry is set, calls the method at VA 0x109d5310 of the object
// at 0x64 of Target with 15 and 0. Its third argument is not read. The class, member, method and
// parameter names are invented; Clamp is the engine's, and the offsets, the constants and the
// address are the binary's.

#include "unreal_math.h"

class UnkType_10c2f460_Timer
{
public:
    char unk_0[0x75c];
    FLOAT unk_75c;
};

class UnkType_10c2f460_Level
{
public:
    char unk_0[0x78];
    UnkType_10c2f460_Timer* unk_78;
};

class UnkType_10c2f460_Entry
{
public:
    char unk_0[0x8];
    unsigned int unk_8_0 : 1;
    char unk_c[0x58 - 0xc];
    FLOAT unk_58;
    FLOAT unk_5c;
    FLOAT unk_60;
    char unk_64[0x74 - 0x64];
    unsigned int unk_74_0 : 1;
};

class UnkType_10c2f460_Notify
{
public:
    void Unk_109d5310(INT Event, INT Value);
};

class UnkType_10c2f460_Target
{
public:
    char unk_0[0x64];
    UnkType_10c2f460_Notify* unk_64;
    char unk_68[0x748 - 0x68];
    unsigned int unk_748_0 : 3;
    unsigned int unk_748_3 : 1;
    char unk_74c[0x96c - 0x74c];
    FLOAT unk_96c;
};

class UnkType_10c2f460
{
public:
    void Unk_10c2f460(UnkType_10c2f460_Entry* Entry, UnkType_10c2f460_Target* Target, INT Unused);

private:
    char unk_0[0x4c];
    UnkType_10c2f460_Level* unk_4c;
};

// UnkType_10c2f460::Unk_10c2f460
void UnkType_10c2f460::Unk_10c2f460(UnkType_10c2f460_Entry* Entry, UnkType_10c2f460_Target* Target,
    INT Unused)
{
    Target->unk_96c = Clamp(unk_4c->unk_78->unk_75c * 0.5f + Entry->unk_60, 0.0f, Entry->unk_58)
        * Entry->unk_5c;
    Entry->unk_60 += unk_4c->unk_78->unk_75c;
    if ( Entry->unk_60 > Entry->unk_58 )
    {
        Entry->unk_60 = Entry->unk_58;
        Entry->unk_8_0 = 1;
        Target->unk_748_3 = 0;
        if ( Entry->unk_74_0 )
        {
            Target->unk_64->Unk_109d5310(15, 0);
        }
    }
}
