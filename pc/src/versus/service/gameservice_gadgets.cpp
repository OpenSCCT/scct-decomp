// gameservice_gadgets.cpp -- the gadgets the players chose, as the service stores them
#include "gameservice_match.h"
#include "../actor/replication_info.h"
#include "../game/mission/sbase_game_info.h"

// UObject::IsA
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

// UGameServiceSubsystem::SetPlayerGadgets: sets the bits of the gadgets and of the weapon the
// player carries, by their places in the team's lists.
void UGameServiceSubsystem::SetPlayerGadgets(APlayerReplicationInfo *PRI)
{
    INT Gadgets = 0;
    ULevel *Level = unk_3923c0->Level;
    for (INT i = 0; i < Level->unk_6c.Num(); i++) {
        AActor *Actor = Level->unk_6c(i);
        if (Actor && Actor->IsA(&ASPlayerController::PrivateStaticClass)) {
            ASPlayerController *Controller = (ASPlayerController *)Actor;
            if (Controller->PlayerReplicationInfo == PRI) {
                if (PRI->Team->TeamIndex == 0) {
                    ASTeamInfo *Team = (ASTeamInfo *)GameInfo->Teams[0];
                    INT ClassCount = Team->ClassInventory.Num();
                    for (INT j = 0; j < Team->iNBGadgets; j++) {
                        for (INT k = 0; k < ClassCount; k++) {
                            if (Controller->SpyGadgets[j] == Team->ClassInventory(k)) {
                                Gadgets |= 1 << k;
                                break;
                            }
                        }
                    }
                } else if (PRI->Team->TeamIndex == 1) {
                    ASTeamInfo *Team = (ASTeamInfo *)GameInfo->Teams[1];
                    INT ClassCount = Team->ClassInventory.Num();
                    for (INT j = 0; j < Team->iNBGadgets; j++) {
                        for (INT k = 0; k < ClassCount; k++) {
                            if (Controller->MercGadgets[j] == Team->ClassInventory(k)) {
                                Gadgets |= 1 << k;
                                break;
                            }
                        }
                    }
                    for (INT k = 0; k < Team->ClassWeapon.Num(); k++) {
                        if (Controller->MercWeapon == Team->ClassWeapon(k)) {
                            Gadgets |= k << 8;
                            break;
                        }
                    }
                }
            }
        }
    }
    PRI->selGadgets = Gadgets;
}

// Scaffolding for the link, not part of the unit.
void Driver_Gadgets(UGameServiceSubsystem *Service, APlayerReplicationInfo **PRIs, INT Count)
{
    for (INT i = 0; i < Count; i++)
        Service->SetPlayerGadgets(PRIs[i]);
    Service->SetPlayerGadgets(PRIs[-1]);
}
