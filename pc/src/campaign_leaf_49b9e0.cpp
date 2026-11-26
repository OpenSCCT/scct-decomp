// campaign_leaf_49b9e0.cpp -- thiscall method at VA 0x10d9b9e0. It looks up the kind-1 entry for
// the id returned by 0x10d98f30 in the table at 0x1131b110 and passes its argument to the method
// at 0x10d9b950 of the member at 0x20 while holding the owner's lock object at 0x20
// (the calls skipped while the flag at 0x1131a67c is set). The class, method and member names
// are invented.

#include "campaign_global_1131a678.h"
#include "campaign_global_1131a67c.h"
#include "campaign_global_1131b110.h"

struct UnkType_10d9b9e0_Owner
{
    unsigned char unk_0[0x20];
    UnkType_1131a678 unk_20;
};

class UnkType_10d9b9e0_Member
{
public:
    void Unk_10d9b950(int Value);
};

unsigned int Unk_10d98f30();

class UnkType_10d9b9e0
{
public:
    void Unk_10d9b9e0(int Value);

private:
    unsigned char unk_0[0x20];
    UnkType_10d9b9e0_Member unk_20;
};

// UnkType_10d9b9e0::Unk_10d9b9e0
void UnkType_10d9b9e0::Unk_10d9b9e0(int Value)
{
    UnkType_1131b110_Entry* Entry;
    UnkType_10d9b9e0_Owner* Owner;
    UnkType_1131a678* Lock;

    Entry = GUnk_1131b110.Unk_10961930(1, Unk_10d98f30());
    Owner = Entry != 0 ? (UnkType_10d9b9e0_Owner*)Entry->unk_c : 0;
    Lock = &Owner->unk_20;
    if ( !GUnk_1131a67c )
    {
        Lock->Unk_10d8b2f0();
    }
    unk_20.Unk_10d9b950(Value);
    if ( !GUnk_1131a67c )
    {
        Lock->Unk_10d8b300();
    }
}
