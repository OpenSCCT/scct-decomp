// session_attributes.cpp -- the settings of a match as attributes of the session's description
#include "session_object_views.h"

// IsSet: whether the text of a switch says that it is on. The name is invented.
static __forceinline bool IsSet(const TCHAR *Text)
{
    return appStrcmp(Text, L"0") != 0;
}

// ReadMatchSettings (0x5d250): takes the settings of a match from the description of its session.
// The name is invented.
UBOOL ReadMatchSettings(const Quazal::SessionDescription *Description, FMatchSettings *Settings)
{
    Quazal::StationURL Url(Description->GetHostUrl());
    appStrncpy(Settings->Address, Url.GetAddress().GetText(), 0x200);
    Settings->Port = Url.GetPort();
    Settings->unk_448 = Description->unk_20;
    Settings->Version = Description->ProductVersion;
    appStrncpy(Settings->Name, Description->GetName(), 20);
    appStrncpy(Settings->Url, Url.GetText(), 0x200);

    TCHAR Text[128];
    appMemzero(Text, sizeof(Text));
    if (Description->GetAttribute(L"SessionMaxPlayers", Text, 128))
        Settings->MaxPlayers = appAtoi(Text);
    if (Description->GetAttribute(L"SessionNumPlayers", Text, 128))
        Settings->NumPlayers = appAtoi(Text);
    if (Description->GetAttribute(L"SessionPrivate", Text, 128))
        Settings->bPrivate = IsSet(Text);
    if (Description->GetAttribute(L"SessionPassword", Text, 128))
        appStrncpy(Settings->Password, Text, 16);
    if (Description->GetAttribute(L"SessionMission", Text, 128))
        Settings->Mission = appAtoi(Text);
    if (Description->GetAttribute(L"SessionDifficulty", Text, 128))
        Settings->Difficulty = appAtoi(Text);
    if (Description->GetAttribute(L"SessionSkills", Text, 128))
        Settings->Skills = appAtoi(Text);
    if (Description->GetAttribute(L"SessionMode", Text, 128))
        Settings->Mode = appAtoi(Text);
    if (Description->GetAttribute(L"SessionPrefLanguage", Text, 128))
        Settings->PrefLanguage = appAtoi(Text);
    if (Description->GetAttribute(L"SessionVoiceOnly", Text, 128))
        Settings->bVoiceOnly = IsSet(Text);
    if (Description->GetAttribute(L"SessionFriendlyFire", Text, 128))
        Settings->bFriendlyFire = IsSet(Text);
    if (Description->GetAttribute(L"SessionSaved", Text, 128))
        Settings->bSaved = IsSet(Text);
    if (Description->GetAttribute(L"SessionSavedId", Text, 128) && Settings->bSaved) {
        Quazal::String KeyText(Text);
        Quazal::EncryptionKey Key(KeyText);
        appMemcpy(Settings->SavedId, Key.GetData(), sizeof(Settings->SavedId));
    }
    if (Description->GetAttribute(L"SessionMassiveName", Text, 19))
        appStrncpy(Settings->MassiveName, Text, 19);
    if (Description->GetAttribute(L"SessionOnline", Text, 128))
        Settings->bOnline = IsSet(Text);
    if (Description->GetAttribute(L"SessionLobbyServerID", Text, 128))
        Settings->LobbyServerID = appAtoi(Text);
    if (Description->GetAttribute(L"SessionLobbyID", Text, 128))
        Settings->LobbyID = appAtoi(Text);
    if (Description->GetAttribute(L"SessionRoomID", Text, 128))
        Settings->RoomID = appAtoi(Text);
    return 1;
}

// WriteMatchSettings (0x60080): puts the settings of a match into the description of the session.
// The name is invented.
UBOOL WriteMatchSettings(const FMatchSettings *Settings)
{
    if (!Quazal::CurrentSessionDescription::Get())
        return 0;
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionMaxPlayers", *FString::Printf(L"%i", Settings->MaxPlayers));
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionNumPlayers", *FString::Printf(L"%i", Settings->NumPlayers));
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionPrivate", *FString::Printf(L"%d", Settings->bPrivate));
    Quazal::CurrentSessionDescription::Get()->SetAttribute(L"SessionPassword", Settings->Password);
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionMission", *FString::Printf(L"%i", Settings->Mission));
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionDifficulty", *FString::Printf(L"%i", Settings->Difficulty));
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionSkills", *FString::Printf(L"%i", Settings->Skills));
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionMode", *FString::Printf(L"%i", Settings->Mode));
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionPrefLanguage", *FString::Printf(L"%i", Settings->PrefLanguage));
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionVoiceOnly", *FString::Printf(L"%d", Settings->bVoiceOnly));
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionFriendlyFire", *FString::Printf(L"%d", Settings->bFriendlyFire));
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionSaved", *FString::Printf(L"%d", Settings->bSaved));
    if (Settings->bSaved) {
        if (appMemcmp(Settings->SavedId, GNoSavedId, sizeof(Settings->SavedId))) {
            Quazal::EncryptionKey Key((const BYTE *)Settings->SavedId, sizeof(Settings->SavedId));
            Quazal::String Text = Key.GetText();
            Quazal::CurrentSessionDescription::Get()->SetAttribute(
                L"SessionSavedId", Text.GetText());
        }
    }
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionMassiveName", Settings->MassiveName);
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionOnline", *FString::Printf(L"%d", Settings->bOnline));
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionLobbyServerID", *FString::Printf(L"%d", Settings->LobbyServerID));
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionLobbyID", *FString::Printf(L"%d", Settings->LobbyID));
    Quazal::CurrentSessionDescription::Get()->SetAttribute(
        L"SessionRoomID", *FString::Printf(L"%d", Settings->RoomID));
    return 1;
}
