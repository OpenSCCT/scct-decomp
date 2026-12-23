// versus_travel_launcher_text.cpp -- what the host answers to a player who wants to travel there
#include "versus_travel.h"
#include "versus_travel_globals.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);

inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FString &Value);

UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value);

// FAKEMATCH: the original is Parse with an INT, which the link expanded at the first three calls
// below and called at the others. The name is ours.
inline void ParseNumber(const TCHAR *Stream, const TCHAR *Match, INT &Value)
{
    const TCHAR *Found = appStrfind(Stream, Match);
    if (Found)
        Value = appAtoi(Found + appStrlen(Match));
}

// FTravelLauncher::ReceivedText: true if the text was meant for the launcher.
bool FTravelLauncher::ReceivedText(UNetConnection *From, const TCHAR *Text)
{
    if (ParseCommand(&Text, L"TRAVELLAUNCHER")) {
        if (ParseCommand(&Text, L"ACCEPT")) {
            INT Key1, Key2, Version;
            ParseNumber(Text, L"Key1=", Key1);
            ParseNumber(Text, L"Key2=", Key2);
            ParseNumber(Text, L"pandoraversion=", Version);
            if (Version == TRAVEL_VERSION) {
                Launch(Key1, Key2);
            } else {
                GTravelNotifyObject->eventTravelError(TRAVELNOTICE_Refused);
                bAnswered = true;
            }
            return true;
        } else if (ParseCommand(&Text, L"INFOANSWER")) {
            FString MapName, ServerName;
            INT Room, Lobby, Group, Locked, Version, PunkBuster;
            Parse(Text, L"roomid=", Room);
            Parse(Text, L"lobbyid=", Lobby);
            Parse(Text, L"parentlobbyid=", Group);
            Parse(Text, L"pwd=", Locked);
            Parse(Text, L"version=", Version);
            Parse(Text, L"pb=", PunkBuster);
            Parse(Text, L"mapname=", MapName);
            Parse(Text, L"servername=", ServerName);
            GKnownMatch = Room;
            GKnownLobby = Lobby;
            GKnownGroup = Group;
            _server_locked = Locked;
            _server_version = Version;
            GKnownMapName = MapName;
            _server_punkbuster = PunkBuster;
            GKnownServerName = ServerName;
            GTravelNotifyObject->eventTravelInfo(TRAVELNOTICE_HostInfo);
            bAnswered = true;
            return true;
        } else if (ParseCommand(&Text, L"BLACKLIST")) {
            GTravelNotifyObject->eventTravelError(TRAVELNOTICE_Blacklisted);
            bAnswered = true;
            return true;
        }
    }
    return false;
}

// Scaffolding for the link, not part of the unit.
void Driver_travel_launcher_text(FTravelLauncher **Launchers, UNetConnection *From, TCHAR *Text)
{
    INT Value = 0;
    if (Launchers[0]->ReceivedText(From, Text) && Parse(Text, Text + 5, Value))
        Launchers[1]->ReceivedText(From + 1, Text + Value);
    if (Parse(Text + 1, Text, Value))
        GTravelNotifyObject->eventTravelError(Value);
}
