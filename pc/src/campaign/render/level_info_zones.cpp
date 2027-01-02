// level_info_zones.cpp -- ALevelInfo: its list of AI zones and the headset check.

#include "../actor/level_infos.h"
#include "../actor/volumes.h"
#include "../core/app_text.h"
#include "../core/config_cache.h"
#include "../engine/engine.h"
#include "../level/level.h"
#include "../object/class.h"

// One player of the session as the network library lists him: 0xb0 bytes. The names are invented.
struct FSessionPlayer {
    BYTE unk_0[0x29];
    BYTE bHasVoice;             // 0x29
    BYTE unk_2a[0x86];
};

// Lists the players of the session; 0 when there is no list. The name is invented.
UBOOL GetSessionPlayers(TArray<FSessionPlayer> &Players);      // 0x63370

// The copy of this list stands elsewhere (0x9b960).
template<> INT TArray<AEAIZone *>::AddItem(AEAIZone *const &Item);

// ALevelInfo::RefillEAIZones: collects the AI zones among the actors of the level.
void ALevelInfo::RefillEAIZones()
{
    ULevel *MyLevel = XLevel;
    for (INT i = 0; i < MyLevel->Actors.Num(); i++) {
        if (MyLevel->Actors(i)) {
            UClass *ZoneClass = AEAIZone::StaticClass();
            AActor *Actor = MyLevel->Actors(i);
            if (Actor->IsA(ZoneClass))
                EAIZones.AddItem((AEAIZone *)Actor);
        }
    }
}

// ALevelInfo::HeadsetPresent: whether every player of the session can be heard. The switch NET leaves it to the settings.
UBOOL ALevelInfo::HeadsetPresent()
{
    UBOOL bPresent = 1;
    if (ParseParam(appCmdLine(), L"NET")) {
        GConfig->GetBool(L"Init", L"HeadSetPresent", bPresent);
    } else if (XLevel->Engine && XLevel->Engine->bMultiplayer && XLevel->Engine->bOnline) {
        TArray<FSessionPlayer> Players;
        if (GetSessionPlayers(Players)) {
            for (INT i = 0; i < Players.Num(); i++) {
                if (!Players(i).bHasVoice) {
                    bPresent = 0;
                    break;
                }
            }
        } else
            bPresent = 0;
    }
    return bPresent;
}
