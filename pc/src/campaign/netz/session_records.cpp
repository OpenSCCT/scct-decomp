// session_records.cpp -- the settings of a match
#include "session_object_views.h"

// FMatchSettings::operator= (0x5c6d0): copies the settings of a match. The name is invented.
FMatchSettings &FMatchSettings::operator=(const FMatchSettings &Other)
{
    appStrcpy(Url, Other.Url);
    appStrcpy(Name, Other.Name);
    appStrcpy(Password, Other.Password);
    unk_448 = Other.unk_448;
    Version = Other.Version;
    MaxPlayers = Other.MaxPlayers;
    NumPlayers = Other.NumPlayers;
    bPrivate = Other.bPrivate;
    Mission = Other.Mission;
    Difficulty = Other.Difficulty;
    Skills = Other.Skills;
    Mode = Other.Mode;
    PrefLanguage = Other.PrefLanguage;
    bVoiceOnly = Other.bVoiceOnly;
    bFriendlyFire = Other.bFriendlyFire;
    bSaved = Other.bSaved;
    appMemcpy(SavedId, Other.SavedId, sizeof(SavedId));
    appStrcpy(MassiveName, Other.MassiveName);
    appStrcpy(Address, Other.Address);
    Port = Other.Port;
    bOnline = Other.bOnline;
    RoomID = Other.RoomID;
    LobbyID = Other.LobbyID;
    LobbyServerID = Other.LobbyServerID;
    return *this;
}

// FMatchSettings::Reset (0x5c840): the settings of a match that nobody has chosen. The name is
// invented.
void FMatchSettings::Reset()
{
    appMemset(Url, 0, sizeof(Url));
    appMemset(Name, 0, sizeof(Name));
    appMemset(Password, 0, sizeof(Password));
    unk_448 = -1;
    Version = 5;
    MaxPlayers = 2;
    NumPlayers = 1;
    bPrivate = 0;
    Mission = -1;
    Difficulty = -1;
    Skills = -1;
    Mode = -1;
    PrefLanguage = -1;
    bVoiceOnly = -1;
    bFriendlyFire = 0;
    bSaved = 0;
    appMemzero(SavedId, sizeof(SavedId));
    appMemset(MassiveName, 0, sizeof(MassiveName));
    appMemset(Address, 0, sizeof(Address));
    Port = 0;
    bOnline = 0;
    RoomID = 0;
    LobbyID = 0;
    LobbyServerID = 0;
}
