// versus_gameservice_matches.cpp -- TArray::AddItem for the matches a query found
//
// UGameServiceSubsystem::MatchQuery adds each match it keeps with it.
#include "versus_gameservice.h"

// Scaffolding for the link, not part of the unit: the linker expands AddItem in place in a
// small caller, so this one filters the matches as MatchQuery does.
INT Driver_AddListed(UGameServiceSubsystem *Service, FString Name, INT GameModes, INT LadderGame,
                     INT Level, INT LobbyIndex, FString ServerName, INT bLocked, INT bFull)
{
    if (LobbyIndex == -1)
        return 0;
    TArray<FUbiLobby> &Lobbies = *Service->Client->Lobbies;
    if (LobbyIndex < Lobbies.Num() && Lobbies.Num() > 0) {
        FRoomList &List = Lobbies(LobbyIndex).Rooms;
        FRoomNode *Node;
        for (Node = List.Begin(); Node != List.End(); Node = Node->Next) {
            if (GameModes != -1 && !(GameModes & (1 << (Node->GameMode - 4))))
                continue;
            if (!bFull && Node->NumPlayers == Node->MaxPlayers)
                continue;
            if (!bLocked && Node->bLocked)
                continue;
            if (Node->unk_f8)
                continue;
            if (Node->HostLevel + Node->LevelRange < Level)
                continue;
            if (Node->HostLevel - Node->LevelRange > Level)
                continue;
            if (LadderGame != -1 && LadderGame != Node->LadderGame)
                continue;
            Service->Matches.AddItem(*Node);
        }
    }
    return Service->Matches.Num();
}
