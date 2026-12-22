// versus_player_hud_players.cpp -- the scoreboard: spies, then mercenaries, then spectators
#include "versus_hud_page_screens.h"

struct FNameEntry {
    INT Index;
    DWORD Flags;
    FNameEntry *HashNext;
    TCHAR Name[64];
};

extern TArray<FNameEntry *> FName_Names;
extern const TCHAR *GMgmLocalizationPackage;
extern const TCHAR *GMgmLocalizationSection;

const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package);

inline const TCHAR *LocalizeMgm(FName Name)
{
    return Localize(GMgmLocalizationSection, FName_Names(Name.Index)->Name, GMgmLocalizationPackage);
}

// MgmPlayerHud::UpdateConnectedPlayers
void MgmPlayerHud::UpdateConnectedPlayers()
{
    if (Hud && Hud->bShowConnectedPlayers) {
        ConnectedPlayers->SetVisible(1, 1);
        INT Row = 0;
        AGameReplicationInfo *Game = Controller->GameReplicationInfo;
        for (INT Index = 0; Index < Game->PRIArray.Num(); ++Index) {
            APlayerReplicationInfo *Player = Game->PRIArray(Index);
            if (!Player->bOnlySpectator && Player->Team->TeamIndex == 0) {
                PlayerText[Row]->SetExternalText(*Player->PlayerName);
                if (Player->NumLives < 100)
                    appStrcpy(LivesLabels[Row], IntToString(Player->NumLives));
                else
                    appStrcpy(LivesLabels[Row], LocalizeMgm(NAME_Inifite_Short));
                LivesText[Row]->SetExternalText(LivesLabels[Row]);

                if (Controller->GameReplicationInfo->GameMode == GM_DeathMatch)
                    appSprintf(ObjectiveLabels[Row], IntToString(Player->Kills));
                else
                    appSprintf(ObjectiveLabels[Row], IntToString(Player->iNbObjectivesTaken));
                PlayerObjectiveText[Row]->SetExternalText(ObjectiveLabels[Row]);
                MercIcons[Row]->Visible = 0;
                SpectatorIcons[Row]->Visible = 0;
                ++Row;
            }
        }
        for (INT Index = 0; Index < Game->PRIArray.Num(); ++Index) {
            APlayerReplicationInfo *Player = Game->PRIArray(Index);
            if (!Player->bOnlySpectator && Player->Team->TeamIndex == 1) {
                PlayerText[Row]->SetExternalText(*Player->PlayerName);
                if (Player->NumLives < 100)
                    appStrcpy(LivesLabels[Row], IntToString(Player->NumLives));
                else
                    appStrcpy(LivesLabels[Row], LocalizeMgm(NAME_Inifite_Short));
                LivesText[Row]->SetExternalText(LivesLabels[Row]);
                appSprintf(ObjectiveLabels[Row], IntToString(Player->Kills));
                PlayerObjectiveText[Row]->SetExternalText(ObjectiveLabels[Row]);
                SpyIcons[Row]->Visible = 0;
                SpectatorIcons[Row]->Visible = 0;
                ++Row;
            }
        }
        for (INT Index = 0; Index < Game->PRIArray.Num(); ++Index) {
            APlayerReplicationInfo *Player = Game->PRIArray(Index);
            if (Player->bOnlySpectator
                && ((Game->ServerOnly && !Player->bIAmServer) || !Game->ServerOnly)) {
                PlayerText[Row]->SetExternalText(*Player->PlayerName);
                ObjectiveChildren[Row]->Visible = 0;
                LivesChildren[Row]->Visible = 0;
                SpyIcons[Row]->Visible = 0;
                MercIcons[Row]->Visible = 0;
                ++Row;
            }
        }
        for (; Row < 4; ++Row) {
            PlayerChildren[Row]->Visible = 0;
            ObjectiveChildren[Row]->Visible = 0;
            LivesChildren[Row]->Visible = 0;
            SpyIcons[Row]->Visible = 0;
            MercIcons[Row]->Visible = 0;
            SpectatorIcons[Row]->Visible = 0;
        }
    } else if (ConnectedPlayers->Visible) {
        ConnectedPlayers->SetVisible(0, 1);
    }
}
