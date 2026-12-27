// gameservice_browser_players.cpp -- tells The All-Seeing Eye who plays in this match
//
// The function name is ours: versus_ase_server_reply.cpp calls it for the players' part of its
// answer. The names of the replicated classes and members are those of the script packages.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"
#include "gameservice_subsystem.h"
#include "../actor/replication_info.h"

extern "C" __declspec(dllimport) DOUBLE __cdecl floor(DOUBLE Value);

ANSICHAR *appToAnsi(const TCHAR *Source, ANSICHAR *Dest);

void AseWritePlayer(const char *Name, const char *Team, const char *Skin, const char *Score,
                    const char *Ping, const char *Time);

#define UNKNOWN_PING 0xffff

extern FUbiClient *GReportedClient;        // 0x10c9224c

// AseReportPlayers: one line for each player.
void AseReportPlayers()
{
    DOUBLE Now = appSeconds();
    for (INT i = 0; i < GReportedClient->Players.Num(); i++) {
        // The frame holds Ping before the other two texts, as it does when Ping is the shortest.
        // guess: 63. Any length from 61 to 63 gives the same bytes.
        ANSICHAR Ping[63];
        ANSICHAR Time[64];
        ANSICHAR Score[64];
        Ping[0] = 0;
        const TCHAR *Name = GReportedClient->Players(i).Name;
        if (GReportedClient->Players(i).Ping != UNKNOWN_PING)
            sprintf(Ping, "%d", GReportedClient->Players(i).Ping);
        DOUBLE Seconds = Now - GReportedClient->Players(i).JoinTime;
        DOUBLE Hours = floor(Seconds * (1.0 / 3600.0));
        Seconds -= Hours * 3600.0;
        DOUBLE Minutes = floor(Seconds * (1.0 / 60.0));
        Seconds = floor(Seconds - Minutes * 60.0);
        if (Hours != 0.0)
            sprintf(Time, "%.0f:%02.0f:%02.0f", Hours, Minutes, Seconds);
        else
            sprintf(Time, "%02.0f:%02.0f", Minutes, Seconds);
        Score[0] = 0;
        const ANSICHAR *Team = 0;
        if (GReportedClient->Owner->GameInfo) {
            for (INT j = 0; j < GReportedClient->Owner->GameInfo->PRIArray.Num(); j++) {
                if (appStricmp(*GReportedClient->Owner->GameInfo->PRIArray(j)->PlayerName, Name)
                    == 0) {
                    APlayerReplicationInfo *PRI = GReportedClient->Owner->GameInfo->PRIArray(j);
                    if (PRI->bOnlySpectator)
                        Team = "Spectator";
                    else if (PRI->Team)
                        Team = PRI->Team->TeamIndex == 0 ? "Spy" : "Mercenary";
                    sprintf(Score, "%d (%d)", PRI->GlobalLevel, PRI->GlobalScore);
                }
            }
        }
        AseWritePlayer(appToAnsi(Name, 0), Team, 0, Score, Ping, Time);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_ReportPlayers()
{
    AseReportPlayers();
}
