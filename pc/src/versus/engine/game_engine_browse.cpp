// game_engine_browse.cpp -- UGameEngine::Browse

#include "game_engine_layout.h"

#define MAX_PATH_TEXT 256
#define NOTICE_SECONDS 6.f

inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }

// UGameEngine::Browse: goes to an address. The options of the URL ask for the entry level, a level
// of the hub stack, a restart or a saved game. Otherwise the URL names a level on this machine, a
// server to join or a page for the web browser. Returns whether a level was entered.
UBOOL UGameEngine::Browse(FURL URL, const FTravelInfo *TravelInfo, FString &Error)
{
    const TCHAR *Position = 0;

    Error = L"";
    if (Audio)
        Audio->LeaveVoiceChat();

    if (!URL.Valid) {
        Error = FString::Printf(L"Invalid URL: %s", *URL.String());
        return 0;
    } else if (URL.HasOption(L"failed") || URL.HasOption(L"entry")) {
        if (GLevel && GLevel != GEntry)
            UObject::ResetLoaders(GLevel->GetOuter(), 1, 0);
        NotifyLevelChange();
        GLevel = GEntry;
        GLevel->GetLevelInfo()->LevelAction = LEVACT_None;
        SpawnViewportActors(Client, GLevel, URL);
        if (Audio)
            Audio->SetViewport(Audio->GetViewport());
        if (URL.HasOption(L"failed")) {
            if (!GPendingLevel)
                SetProgress(L"Connection Failed", L"", NOTICE_SECONDS);
        }
        return 1;
    } else if (URL.HasOption(L"pop")) {
        if (GLevel && GLevel->GetLevelInfo()->HubStackLevel > 0) {
            TCHAR Filename[MAX_PATH_TEXT], SavedPortal[MAX_PATH_TEXT];
            appSprintf(Filename, L"%s\\Game%i.usa", *GSys->SavePath,
                       GLevel->GetLevelInfo()->HubStackLevel - 1);
            wcscpy(SavedPortal, *URL.Portal);
            URL = FURL(&URL, Filename, TRAVEL_Partial);
            URL.Portal = SavedPortal;
        } else
            return 0;
    } else if (URL.HasOption(L"restart")) {
        URL = LastURL;
    } else if ((Position = URL.GetOption(L"load=", 0)) != 0) {
        FString LoadError;
        FString Text = FString::Printf(L"%s\\Save%i.usa?load", *GSys->SavePath,
                                       appAtoi(Position));
        if (LoadMap(FURL(&LastURL, *Text, TRAVEL_Partial), 0, 0, LoadError, 0)) {
            INT i;
            for (i = 0; i < GLevel->GetLevelInfo()->HubStackLevel; i++) {
                TCHAR Src[MAX_PATH_TEXT], Dest[MAX_PATH_TEXT];
                appSprintf(Src, L"%s\\Save%i%i.usa", *GSys->SavePath,
                           appAtoi(Position), i);
                appSprintf(Dest, L"%s\\Game%i.usa", *GSys->SavePath, i);
                GFileManager->Copy(Src, Dest);
            }
            while (1) {
                Text = FString::Printf(L"%s\\Game%i.usa", *GSys->SavePath, i++);
                if (GFileManager->FileSize(*Text) <= 0)
                    break;
                GFileManager->Delete(*Text);
            }
            LastURL = GLevel->URL;
            return 1;
        } else
            return 0;
    }

    if (URL.IsLocalInternal()) {
        return LoadMap(URL, 0, TravelInfo, Error, 0) != 0;
    } else if (URL.IsInternal() && GIsClient) {
        if (GPendingLevel)
            CancelPending();
        GPendingLevel = new (GetTransientPackage()) UNetPendingLevel(this, URL);
        if (!GPendingLevel->NetDriver) {
            SetProgress(L"Networking Failed", *GPendingLevel->Error, NOTICE_SECONDS);
            delete GPendingLevel;
            GPendingLevel = 0;
        }
        return 0;
    } else if (URL.IsInternal()) {
        Error = L"Connection Failed";
        return 0;
    } else {
        appLaunchURL(*URL.String(), L"", &Error);
        return 0;
    }
}

// Scaffolding for the link, not part of the units.
void Driver_Browse(UGameEngine *Engine, FURL *URL, FString &Error)
{
    Engine->UGameEngine::Browse(*URL, 0, Error);
}

// The allocator is the function of the unit at 0xedec0. The constructor is a FAKEMATCH: it stands
// for retail's, which also starts the connection. Both give the game engine
// retail's register conventions. Never a unit of its own.

// The link reads the functions below as context. Other sources record them.

void *UNetPendingLevel::operator new(unsigned int Size, UObject *Outer, FName Name, DWORD Flags)
{
    return StaticAllocateObject(StaticClass(), Outer, Name, Flags, 0, GError, 0, 0);
}

// The constructor of the unit at 0xf4e30, without the level's other lists.
__declspec(noinline) ULevelBase::ULevelBase(UEngine *InEngine, const FURL &InURL)
    : Engine(InEngine), URL(InURL)
{
}

inline UPendingLevel::UPendingLevel(UEngine *InEngine, const FURL &InURL)
    : ULevelBase(InEngine, InURL)
{
}

UNetPendingLevel::UNetPendingLevel(UEngine *InEngine, const FURL &InURL)
    : UPendingLevel(InEngine, InURL)
{
    Error = L"";
    NetDriver = 0;
    UClass *NetDriverClass = StaticLoadClass(StaticClass(), 0, NAME_None, NAME_None, NAME_None, 0,
                                             1, 0);
    NetDriver = (UNetDriver *)StaticAllocateObject(NetDriverClass, GetTransientPackage(),
                                                   NAME_None, 0, 0, GError, 0, 0);
    if (NetDriver && !NetDriver->ServerConnection) {
        delete NetDriver;
        NetDriver = 0;
    }
}
