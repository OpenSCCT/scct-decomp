// versus_gameservice_browser.cpp -- what the game tells The All-Seeing Eye about its match
//
// Function names are ours; versus_ase_server_update.cpp calls them. Class
// and member names are those of the script packages.
#include "versus_gameservice.h"

extern "C" __declspec(dllimport) int __cdecl sprintf(ANSICHAR *Dest, const ANSICHAR *Fmt, ...);

#define GAME_BUILD 167
#define UNLIMITED_LIVES 999999

void AseWriteServer(const char *Name, const char *GameType, const char *Map, const char *Version,
                    int bPassword, int Players, int MaxPlayers);
void AseWriteRule(const char *Name, const char *Value);

enum EGameMode {
    GM_Extraction = 1,
    GM_Sabotage,
    GM_Neutralization,
    GM_DiskHunt,
    GM_Story,
    GM_DeathMatch
};

// SBase.SMatchInfo
class USMatchInfo : public UObject {
public:
    BYTE     unk_28[0x68];
    INT      MaxPlayers;                 // 0x90
    INT      TimeLimit;
    INT      ScoreLimit;
    INT      NumLivesATT;
    INT      TimesRespawn;               // 0xa0
    INT      NumLivesDEF;
    INT      Handicap;
    INT      GamesInARow;
    BYTE     GameMode;                   // 0xb0
    BITFIELD BalanceTeams : 1;           // 0xb4
    BITFIELD Revenge : 1;
    BITFIELD GameWithRanking : 1;
    INT      TimesReinitFlag;
    INT      TimeToExplode;
    INT      LevelGap;                   // 0xc0
};

// SBase.SGameInfo
class ASGameInfo : public UObject {
public:
    BYTE         unk_28[0x47c];
    USMatchInfo *MatchInfo;              // 0x4a4
};

// Engine.LevelInfo
class ALevelInfo : public UObject {
public:
    BYTE        unk_28[0x4b4];
    ASGameInfo *Game;                    // 0x4dc
};

// Engine.PlayerController
class APlayerController : public UObject {
public:
    BYTE        unk_28[0x178];
    ALevelInfo *Level;                   // 0x1a0
};

// Engine.BaseGUIController
class UBaseGUIController : public UObject {
public:
    BYTE     unk_28[0xc1c];
    BITFIELD bFirstTime : 1;             // 0xc44
    BITFIELD bInGame : 1;
    BITFIELD bInMatch : 1;
};

// Engine.Viewport
class UViewport : public UObject {
public:
    BYTE                unk_28[0x8];
    APlayerController  *Actor;           // 0x30
    BYTE                unk_34[0x30];
    UBaseGUIController *GUIController;   // 0x64
};

// Engine.PersistentData
class UPersistentData : public UObject {
public:
    BYTE     unk_28[0x30];
    BITFIELD bDedicatedServer : 1;       // 0x58
    BITFIELD bTutorMode : 1;
    BITFIELD bGamesInARowPlaying : 1;
    BITFIELD allowVoiceChatInLobby : 1;
};

// Engine.GameEngine
class UGameEngine : public UObject {
public:
    BYTE             unk_28[0x15c];
    UPersistentData *GPersistentData;    // 0x184
};

extern FGameServiceClient *GSocketClient;       // 0x10c9224c
extern UViewport *GViewport;                    // 0x10c92250
extern UGameEngine *GEngine;                    // 0x10c923c4

// The client as versus_ubi_client.h declares it; FGameServiceClient is the same class.
class FUbiClient {
public:
    void GetServerPassword(ANSICHAR *Password);
};

inline USMatchInfo *GetMatchInfo()
{
    return GViewport->Actor->Level->Game->MatchInfo;
}

// BoolText
const ANSICHAR *BoolText(BYTE bValue)
{
    return bValue ? "true" : "false";
}

// AseReportServer: the line of the server list.
void AseReportServer()
{
    ANSICHAR Version[16];
    ANSICHAR Name[128];
    const ANSICHAR *GameType;
    switch (GetMatchInfo()->GameMode) {
    case GM_Extraction:
        GameType = "Extraction";
        break;
    case GM_Sabotage:
        GameType = "Sabotage";
        break;
    case GM_Neutralization:
        GameType = "Neutralization";
        break;
    case GM_DiskHunt:
        GameType = "DiskHunt";
        break;
    case GM_Story:
        GameType = "Story";
        break;
    case GM_DeathMatch:
        GameType = "DeathMatch";
        break;
    default:
        GameType = "";
        break;
    }
    ((FUbiClient *)GSocketClient)->GetServerPassword(Name);
    sprintf(Version, "%d", GAME_BUILD);
    AseWriteServer(Name, GameType, GSocketClient->MatchInfo.unk_44, Version, 0,
                   GSocketClient->unk_62c.Num(), GSocketClient->unk_88);
}

// AseReportRules: the rules of the match, one name and value each.
void AseReportRules()
{
    ANSICHAR Value[64];
    USMatchInfo *Info = GetMatchInfo();
    if (Info->GameMode == GM_DiskHunt) {
        sprintf(Value, "%d", Info->ScoreLimit);
        AseWriteRule("Disks to take", Value);
    }
    if (Info->LevelGap == -1)
        strcpy(Value, "Infinite");
    else
        sprintf(Value, "%d", Info->LevelGap);
    AseWriteRule("Level Gap", Value);
    if (!Info->Revenge) {
        sprintf(Value, "%d", Info->GamesInARow);
        AseWriteRule("Game In a Row", Value);
    }
    if (Info->NumLivesDEF != 0 && Info->NumLivesDEF != UNLIMITED_LIVES)
        sprintf(Value, "%d", Info->NumLivesDEF);
    else
        strcpy(Value, "Infinite");
    AseWriteRule("Spy Lives", Value);
    // BUG: writes the spies' lives where the mercenaries' were tested.
    if (Info->NumLivesATT != 0 && Info->NumLivesATT != UNLIMITED_LIVES)
        sprintf(Value, "%d", Info->NumLivesDEF);
    else
        strcpy(Value, "Infinite");
    AseWriteRule("Mercenary Lives", Value);
    sprintf(Value, "%d", Info->TimesRespawn);
    AseWriteRule("Respawn Length", Value);
    if (Info->TimeLimit == 0)
        strcpy(Value, "Infinite");
    else
        sprintf(Value, "%d", Info->TimeLimit);
    AseWriteRule("Game Length", Value);
    AseWriteRule("Revenge", BoolText(Info->Revenge));
    AseWriteRule("Balanced", BoolText(Info->BalanceTeams));
    AseWriteRule("Game Type", Info->GameWithRanking ? "Ranking" : "Free");
    AseWriteRule("Dedicated Server", BoolText(0));
    AseWriteRule("Status", GViewport->GUIController->bInGame && GViewport->GUIController->bInMatch
                               ? "Playing"
                               : "Waiting");
    AseWriteRule("Tutor", BoolText(GSocketClient->MatchInfo.unk_d4 != 0));
    AseWriteRule("Alternate", BoolText(GSocketClient->MatchInfo.unk_d8 != 0));
    if (GEngine && GEngine->GPersistentData)
        AseWriteRule("VoiceChatInLobby",
                     BoolText(GEngine->GPersistentData->allowVoiceChatInLobby));
    AseWriteRule("Mode", "Versus");
    AseWriteRule("Map", GSocketClient->MatchInfo.unk_44);
    AseWriteRule("Password", BoolText(GSocketClient->MatchInfo.bPassword != 0));
}

// Scaffolding for the link, not part of the unit.
void Driver_Browser(INT bRules)
{
    if (bRules)
        AseReportRules();
    AseReportServer();
}
