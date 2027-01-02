// lobby_calls.h -- what the menus ask of the online service: the lobby, its chat and the matches in it
//
// The names are invented, apart from the keys of the filter in the configuration file.
#ifndef CAMPAIGN_MENUS_LOBBY_CALLS_H
#define CAMPAIGN_MENUS_LOBBY_CALLS_H

#include "../core/containers.h"

// The online service calls this for each message in the chat of the lobby.
typedef void (*LobbyChatFunction)(void *Context, const ANSICHAR *Name, const ANSICHAR *Text);

void SetLobbyChatFunction(void *Context, LobbyChatFunction Function);       // 0x1a45e0
void SendLobbyChat(const ANSICHAR *Text);                                   // 0x1a4600
bool IsInLobby();                                                           // 0x1a4620
bool GetLobby(INT *Lobby, INT *unk_2, INT *unk_3, ANSICHAR *Name);          // 0x1a43c0

// What the player looks for. The settings lie in the section SEARCHFILTERS.
void SaveSearchFilter(INT Voice, INT Difficulty, INT Mission, INT Mode, const TCHAR *Name);         // 0x1a4b80
void LoadSearchFilter(INT *Voice, INT *Difficulty, INT *Mission, INT *Mode, TCHAR **Name);          // 0x1a4cc0

extern bool GMatchSearchWanted;                     // 0x111fa6e1, the next page looks for a match at once

#endif // CAMPAIGN_MENUS_LOBBY_CALLS_H
