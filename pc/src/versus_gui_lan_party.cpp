// versus_gui_lan_party.cpp -- the natives that report a LAN party match to a log and a server
//
// Each native appends to ChaosTheory.log in the profile folder and fills in the packet that the
// last one sends to the address in the configuration.
#include "versus_core_natives.h"
#include "versus_malloc.h"
#include "versus_profile_directory.h"

#define AF_INET 2
#define SOCK_DGRAM 2
#define IPPROTO_UDP 17
#define FIONBIO 0x8004667e
#define CP_ACP 0

typedef unsigned int SOCKET;

struct sockaddr;
struct sockaddr_in {
    short          sin_family;
    unsigned short sin_port;
    unsigned long  sin_addr;
    char           sin_zero[8];
};

struct FILE;
struct _timeb {
    long           time;
    unsigned short millitm;
    short          timezone;
    short          dstflag;
};
struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
};

extern "C" {
SOCKET __stdcall socket(int Family, int Type, int Protocol);
unsigned long __stdcall inet_addr(const char *Text);
unsigned short __stdcall htons(unsigned short Value);
int __stdcall ioctlsocket(SOCKET Socket, long Command, unsigned long *Argument);
int __stdcall sendto(SOCKET Socket, const char *Data, int Count, int Flags, const sockaddr *To,
    int ToSize);
int __stdcall closesocket(SOCKET Socket);
__declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, DWORD Flags,
    const TCHAR *Wide, int WideCount, char *Narrow, int NarrowCount,
    const char *Default, int *UsedDefault);
void *__cdecl _alloca(unsigned int Size);
__declspec(dllimport) char *__cdecl strncpy(char *Dest, const char *Src, unsigned int Count);
__declspec(dllimport) int __cdecl _mkdir(const char *Name);
__declspec(dllimport) void __cdecl _ftime(_timeb *Now);
__declspec(dllimport) char *__cdecl ctime(const long *Time);
__declspec(dllimport) tm *__cdecl localtime(const long *Time);
__declspec(dllimport) FILE *__cdecl fopen(const char *Name, const char *Mode);
__declspec(dllimport) int __cdecl fprintf(FILE *File, const char *Format, ...);
__declspec(dllimport) int __cdecl fclose(FILE *File);
}

int __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

inline char *winToANSI(char *Dest, const TCHAR *Src, int Count)
{
    WideCharToMultiByte(CP_ACP, 0, Src, -1, Dest, Count, 0, 0);
    return Dest;
}
inline int winGetSizeANSI(const TCHAR *Src)
{
    return WideCharToMultiByte(CP_ACP, 0, Src, -1, 0, 0, 0, 0);
}

#define appAlloca(Size) ((Size) == 0 ? 0 : _alloca(((Size) + 7) & ~7))
#define TCHAR_TO_ANSI(Text) \
    winToANSI((char *)appAlloca(winGetSizeANSI(Text)), Text, winGetSizeANSI(Text))

inline void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }

// The configuration files.
class FConfigCache {
public:
    virtual void VirtualSlot0();
    virtual UBOOL GetInt(const TCHAR *Section, INT unk_1, const TCHAR *Key, INT &Value,
        const TCHAR *Filename);
    virtual void VirtualSlot2();
    virtual const TCHAR *GetStr(const TCHAR *Section, INT unk_1, const TCHAR *Key,
        const TCHAR *Filename);
};
extern FConfigCache *GConfig;

class UGUIController : public UObject {
public:
    void execLANParty_MatchStarted(FFrame &Stack, void *const Result);
    void execLANParty_DumpPlayerInfo(FFrame &Stack, void *const Result);
    void execLANParty_DumpTeamInfo(FFrame &Stack, void *const Result);
    void execLANParty_MatchFinished(FFrame &Stack, void *const Result);
};

// One team of the report.
struct FLANPartyTeam {
    BYTE Players;
    BYTE Lives;
    BYTE RespawnTime;
    char PlayerNames[3][20];
};

// One player of the report.
struct FLANPartyPlayer {
    BYTE bServer;
    char Name[20];
    BYTE Team;
    BYTE Lives;
    BYTE Kills;
    BYTE Objectives;
};

// The report of one match, as it is sent.
struct FLANPartyPacket {
    char            PlayerName[20];
    BYTE            Year;
    BYTE            Month;
    BYTE            Day;
    BYTE            Hour;
    BYTE            Minute;
    BYTE            bAlternateMode;
    char            MapName[20];
    BYTE            GameMode;
    BYTE            Objectives;
    INT             TimeLimit;
    FLANPartyTeam   Teams[2];
    FLANPartyPlayer Players[5];
    BYTE            WinTeam;
    INT             PlayedTime;
    INT             ObjectivesTime;
};
extern FLANPartyPacket *LANPartyPacket;

// UGUIController::execLANParty_MatchStarted
void UGUIController::execLANParty_MatchStarted(FFrame &Stack, void *const Result)
{
    P_GET_STR(PlayerName);
    P_GET_UBOOL(bAlternateMode);
    P_GET_STR(MapName);
    P_GET_INT(GameMode);
    P_GET_INT(TimeLimit);
    P_GET_INT(Objectives);
    P_FINISH;

    _mkdir(TCHAR_TO_ANSI(GProfileDirectory));

    TCHAR FileName[256] = L"";
    appSprintf(FileName, L"%s\\%s", GProfileDirectory, L"ChaosTheory.log");
    FILE *File = fopen(TCHAR_TO_ANSI(FileName), "a");
    fprintf(File, "\n>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n");
    _timeb Now;
    _ftime(&Now);
    fprintf(File, "[MATCHINFO]\n");
    fprintf(File, "NewGame=%s", ctime(&Now.time));
    fprintf(File, "Map=%s\n", TCHAR_TO_ANSI(*MapName));
    if (bAlternateMode)
        fprintf(File, "Alternate=true");
    else
        fprintf(File, "Alternate=false");
    switch (GameMode) {
    case 4:
        fprintf(File, "Mode=Diskhunt\n");
        break;
    case 5:
        fprintf(File, "Mode=Multi\n");
        break;
    case 6:
        fprintf(File, "Mode=DeathMatch\n");
        // retail has no break here: the mode's number follows its name
    default:
        fprintf(File, "Mode=%d\n", GameMode);
        break;
    }
    fprintf(File, "NbObjectives=%d\n", Objectives);
    if (TimeLimit > 0)
        fprintf(File, "TimeLimit=%d\n", TimeLimit);
    else
        fprintf(File, "TimeLimit=Inf\n");
    fclose(File);

    LANPartyPacket = new FLANPartyPacket;
    if (LANPartyPacket) {
        strncpy(LANPartyPacket->PlayerName, appToAnsi(*PlayerName, 0), 20);
        LANPartyPacket->Year = localtime(&Now.time)->tm_year;
        LANPartyPacket->Month = localtime(&Now.time)->tm_mon;
        LANPartyPacket->Day = localtime(&Now.time)->tm_mday;
        LANPartyPacket->Hour = localtime(&Now.time)->tm_hour;
        LANPartyPacket->Minute = localtime(&Now.time)->tm_min;
        strncpy(LANPartyPacket->MapName, appToAnsi(*MapName, 0), 20);
        LANPartyPacket->bAlternateMode = bAlternateMode != 0;
        LANPartyPacket->GameMode = GameMode;
        LANPartyPacket->Objectives = Objectives;
        LANPartyPacket->TimeLimit = TimeLimit;
    }
}

// UGUIController::execLANParty_DumpPlayerInfo
void UGUIController::execLANParty_DumpPlayerInfo(FFrame &Stack, void *const Result)
{
    P_GET_INT(IdPlayer);
    P_GET_STR(PlayerName);
    P_GET_INT(Team);
    P_GET_INT(Lives);
    P_GET_INT(Objectives);
    P_GET_INT(Kills);
    P_GET_UBOOL(bServer);
    P_FINISH;

    TCHAR FileName[256] = L"";
    appSprintf(FileName, L"%s\\%s", GProfileDirectory, L"ChaosTheory.log");
    FILE *File = fopen(TCHAR_TO_ANSI(FileName), "a");
    if (File) {
        fprintf(File, "[Player%d]\n", IdPlayer);
        if (bServer)
            fprintf(File, "Server=true\n");
        else
            fprintf(File, "Server=false\n");
        fprintf(File, "PlayerName=%s\n", TCHAR_TO_ANSI(*PlayerName));
        if (Team == -1)
            fprintf(File, "Team=SPECTATOR\n");
        else if (Team == 0)
            fprintf(File, "Team=SPY\n");
        else
            fprintf(File, "Team=MERC\n");
        fprintf(File, "Died=%d\n", Lives);
        fprintf(File, "Kills=%d\n", Kills);
        fprintf(File, "Objectives=%d\n", Objectives);
        fclose(File);
    }

    if (LANPartyPacket) {
        LANPartyPacket->Players[IdPlayer].bServer = bServer;
        strncpy(LANPartyPacket->Players[IdPlayer].Name, appToAnsi(*PlayerName, 0), 20);
        LANPartyPacket->Players[IdPlayer].Team = Team;
        LANPartyPacket->Players[IdPlayer].Lives = Lives;
        LANPartyPacket->Players[IdPlayer].Kills = Kills;
        LANPartyPacket->Players[IdPlayer].Objectives = Objectives;
    }
}

// UGUIController::execLANParty_DumpTeamInfo
void UGUIController::execLANParty_DumpTeamInfo(FFrame &Stack, void *const Result)
{
    P_GET_INT(Players);
    P_GET_INT(Team);
    P_GET_INT(Lives);
    P_GET_INT(RespawnTime);
    P_GET_STR(PlayerName1);
    P_GET_STR(PlayerName2);
    P_GET_STR(PlayerName3);
    P_FINISH;

    TCHAR FileName[256] = L"";
    appSprintf(FileName, L"%s\\%s", GProfileDirectory, L"ChaosTheory.log");
    FILE *File = fopen(TCHAR_TO_ANSI(FileName), "a");
    if (File) {
        if (Team == 0)
            fprintf(File, "[TEAMINFOSPY]\n");
        else
            fprintf(File, "[TEAMINFOMERC]\n");
        fprintf(File, "NbPlayers=%d\n", Players);
        if (Lives > 1000)
            fprintf(File, "Lives=Inf\n");
        else
            fprintf(File, "Lives=%d\n", Lives);
        fprintf(File, "RespawnTime=%d\n", RespawnTime);
        fprintf(File, "PlayersName1=%s\n", TCHAR_TO_ANSI(*PlayerName1));
        fprintf(File, "PlayersName2=%s\n", TCHAR_TO_ANSI(*PlayerName2));
        fprintf(File, "PlayersName3=%s\n", TCHAR_TO_ANSI(*PlayerName3));
        fclose(File);
    }

    if (LANPartyPacket) {
        LANPartyPacket->Teams[Team].Players = Players;
        LANPartyPacket->Teams[Team].Lives = Lives;
        LANPartyPacket->Teams[Team].RespawnTime = RespawnTime;
        strncpy(LANPartyPacket->Teams[Team].PlayerNames[0], appToAnsi(*PlayerName1, 0), 20);
        strncpy(LANPartyPacket->Teams[Team].PlayerNames[1], appToAnsi(*PlayerName2, 0), 20);
        strncpy(LANPartyPacket->Teams[Team].PlayerNames[2], appToAnsi(*PlayerName3, 0), 20);
    }
}

// UGUIController::execLANParty_MatchFinished
void UGUIController::execLANParty_MatchFinished(FFrame &Stack, void *const Result)
{
    P_GET_INT(WinTeam);
    P_GET_INT(PlayedTime);
    P_GET_INT(ObjectivesTime);
    P_FINISH;

    TCHAR FileName[256] = L"";
    appSprintf(FileName, L"%s\\%s", GProfileDirectory, L"ChaosTheory.log");
    FILE *File = fopen(TCHAR_TO_ANSI(FileName), "a");
    fprintf(File, "[ENDGAMEINFO]\n");
    if (File) {
        if (WinTeam < 0) {
            if (WinTeam == -1)
                fprintf(File, "MatchFinish=ReturnToLobby\n");
            else
                fprintf(File, "MatchFinish=QuitGame\n");
            fprintf(File, "Victory=None\n");
        } else {
            fprintf(File, "MatchFinish=Finished\n");
            if (WinTeam == 0)
                fprintf(File, "Victory=SPY\n");
            else
                fprintf(File, "Victory=MERCS\n");
        }
        fprintf(File, "PlayedTime=%d\n", PlayedTime);
        fprintf(File, "LastObjectiveTimetaken=%d\n", ObjectivesTime);
        fprintf(File, "<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<\n");
        fclose(File);
    }

    if (LANPartyPacket) {
        LANPartyPacket->WinTeam = WinTeam;
        LANPartyPacket->PlayedTime = PlayedTime;
        LANPartyPacket->ObjectivesTime = ObjectivesTime;
    }

    INT Port = 0;
    GConfig->GetInt(L"URL", 0, L"portLog", Port, 0);
    const TCHAR *Address = GConfig->GetStr(L"URL", 0, L"IpLog", 0);
    if (Address && Port) {
        SOCKET Socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        sockaddr_in To;
        To.sin_addr = inet_addr(TCHAR_TO_ANSI(Address));
        To.sin_family = AF_INET;
        To.sin_port = htons(Port);
        const char *Data = (const char *)LANPartyPacket;
        unsigned long bNonBlocking = 1;
        ioctlsocket(Socket, FIONBIO, &bNonBlocking);
        sendto(Socket, Data, sizeof(FLANPartyPacket), 0,
            (const sockaddr *)&To, sizeof(To));
        closesocket(Socket);
    }

    if (LANPartyPacket) {
        GMalloc->Free(LANPartyPacket);
        LANPartyPacket = 0;
    }
}
