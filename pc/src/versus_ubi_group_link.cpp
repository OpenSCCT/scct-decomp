// versus_ubi_group_link.cpp -- UGameServiceSubsystem::SendGroup, linked in as context
//
// The unit is in versus_gameservice_groups.cpp, whose header brings an array class that cannot be
// linked together with versus_core_link.cpp. This copy only shows the link how the function takes
// its arguments. Never a unit of its own.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_client.h"
#include "versus_gameservice_subsystem.h"

struct FUbiGroupItem {
    INT unk_0;
    INT Value;
};
void __cdecl OnGroupAnswer();

class FUbiGroupSender {
public:
    INT UnkFunc_10b3cdd0(INT Kind, const FUbiGroupItem *Items, INT Count, void (__cdecl *Callback)(),
        UGameServiceSubsystem *Owner, INT *Id);
};

INT UGameServiceSubsystem::SendGroup(const INT *Values, INT Count, INT Kind)
{
    ANSICHAR Text[0x20];
    INT Id;
    FUbiGroupItem *Items;
    if (Values && Count)
        Items = (FUbiGroupItem *)GMalloc->Malloc(Count * sizeof(FUbiGroupItem), L"new");
    else
        Items = 0;
    for (INT i = 0; i < Count; i++) {
        Items[i].Value = Values[i];
        Items[i].unk_0 = 0;
    }
    Id = 0;
    if (((FUbiGroupSender *)Client)->UnkFunc_10b3cdd0(Kind, Items, Count, &OnGroupAnswer, this, &Id) < 0)
        Id = 0;
    if (Items)
        GMalloc->Free(Items);
    return Id;
}

// Scaffolding for the link, not part of the unit.
void Driver_SendGroup(UGameServiceSubsystem *Service, INT *Values)
{
    Values[0] = Service->SendGroup(Values, Values[1], 1);
    Values[1] = Service->SendGroup(Values + 1, Values[2], Values[3]);
}
