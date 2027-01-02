// in_game_profile.cpp -- the profile of the player in a running game: how he looks, what he carries and his session
#include "string_cleanup.h"
#include "in_game_menus.h"
#include "in_game_session.h"
#include "match_calls.h"
#include "session_calls.h"
#include "../actor/level_infos.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../engine/map_names.h"
#include "../game/mission/mission_manager.h"
#include "../game/player/coop_player_controller.h"
#include "../level/level.h"
#include "../object/system_object.h"

extern INT GUnk_111f55cc;                           // 0x111f55cc, whether the session is ready

// CInGameMenusManager::LeaveOnlineSession -- leaves the match, the lobby and the online service. The name is
// invented.
void CInGameMenusManager::LeaveOnlineSession()
{
    if (IsOnlineServiceActive()) {
        INT Match;
        INT unk_2;
        INT unk_3;
        ANSICHAR Name[33] = "";
        ANSICHAR *NamePointer = Name;
        FMatchSettings Found;
        if (GetJoinedMatch(&Match, &unk_2, &unk_3, &NamePointer, &Found))
            LeaveOnlineMatch(Match, false);
        LeaveLobby();
        LeaveOnlineService();
    }
}

// CInGameMenusManager::IsPlayerBusy -- whether the player looks at something that keeps his keys. The name is
// invented.
bool CInGameMenusManager::IsPlayerBusy()
{
    if (Opsat.bShown || Opsat.IsShown() || (Camera.Kind != 0 && Camera.Kind != 1) || Computer.bBusy
        || Computer.IsShown() || Keypad.IsShown() || OpticCable.bShown)
        return true;
    if (GetEngine()->IsOnlineGame()) {
        AECoopPlayerController *Partner = Cast<AECoopPlayerController>(GetController());
        if (Partner && Partner->bViewSharing)
            return true;
    }
    return false;
}

// CInGameMenusManager::ApplyProfile -- dresses the player as the session describes him. The name is invented.
void CInGameMenusManager::ApplyProfile()
{
    APlayerController *Player = GetController();
    if (Player && GetEngine()->IsOnlineGame() && GUnk_111f55cc && !ParseParam(appCmdLine(), L"NET")
        && IsCoopSessionRunning()) {
        FSessionPlayer Local;
        GetLocalPlayer(&Local);
        TArray<FSessionPlayer> Players;
        GetSessionPlayers(Players);
        for (INT i = 0; i < Players.Num(); i++) {
            if (Local.Number != Players(i).Number) {
                if (Player->bRemote)
                    DressPlayer(Player, &Players(i));
            } else if (!Player->bRemote)
                DressPlayer(Player, &Players(i));
        }
        unk_a28 = Players.Num() == 0;
    }
}

// CInGameMenusManager::GiveEquipment -- gives the player of a cooperative game what the map has for him. The name is
// invented.
void CInGameMenusManager::GiveEquipment()
{
    AEPlayerController *Player = GetPlayer();
    if (!Player)
        return;
    FString Map = GetController()->GetLevel()->URL.Map;
    Map = *RemoveMapExtension(Map);
    INT Mode = GetController()->GetLevel()->GetLevelInfo()->m_eMissionMode;
    if (GetEngine()->bMultiplayer) {
        ELOADOUTTYPE Type;
        if (GetEngine()->IsSplitScreen()) {
            if (Mode != 3)
                Type = ((CMagmaInteractionView *)GetInteraction())->GetNumber()
                           ? ELOADOUTTYPE_CLIENT : ELOADOUTTYPE_HOST;
            else
                Type = ((CMagmaInteractionView *)GetInteraction())->GetNumber()
                           ? ELOADOUTTYPE_CLIENT_ELITE : ELOADOUTTYPE_HOST_ELITE;
            Player->MISSION->ClearCurrentEquipments();
            Player->MISSION->GiveEquipments(Map, Type);
        } else {
            if (Mode != 3) {
                if (GetEngine()->netRole == 1)
                    Type = Player->bRemote ? ELOADOUTTYPE_CLIENT : ELOADOUTTYPE_HOST;
                else
                    Type = Player->bRemote ? ELOADOUTTYPE_HOST : ELOADOUTTYPE_CLIENT;
            } else {
                if (GetEngine()->netRole == 1)
                    Type = Player->bRemote ? ELOADOUTTYPE_CLIENT_ELITE : ELOADOUTTYPE_HOST_ELITE;
                else
                    Type = Player->bRemote ? ELOADOUTTYPE_HOST_ELITE : ELOADOUTTYPE_CLIENT_ELITE;
            }
            Player->MISSION->ClearCurrentEquipments();
            Player->MISSION->GiveEquipments(Map, Type);
        }
    }
}

// CInGameMenusManager::LoadPlayerProfile -- loads the named profile, the one of the start or the last one. The name
// is invented.
void CInGameMenusManager::LoadPlayerProfile(const TCHAR *Name)
{
    if (GetController()->bRemote) {
        LoadProfile(L"");
        ApplyProfile();
        return;
    }
    {
        FString Chosen;
        if (Name && appStrcmp(Name, L""))
            Chosen = Name;
        else
            Chosen = GSys->unk_64;
        if (!appStrcmp(*Chosen, L""))
            GetEngine()->m_pProfileManager->GetLastProfile(Chosen);
        if (!GetEngine()->m_pProfileManager->IsProfileValid(Chosen))
            LoadDefaultProfile();
        else
            LoadProfile(Chosen);
    }
    ApplyProfile();
}
