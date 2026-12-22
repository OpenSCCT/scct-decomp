// versus_game_engine_browse.cpp -- UGameEngine::Browse
#include "versus_game_engine_layout.h"

#define MAX_PATH_TEXT 256
#define NOTICE_SECONDS 6.f

// FAKEMATCH: the original is FString::operator*, which reads the length through FString::Num.
inline INT TextNum(const FString &S) { return S.ArrayNum; }
inline const TCHAR *TextOf(const FString &S) { return TextNum(S) ? (const TCHAR *)S.Data : L""; }

inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }

// UGameEngine::Browse: goes to an address. The options of the URL ask for the entry level, a level
// of the hub stack, a restart or a saved game. Otherwise the URL names a level on this machine, a
// server to join or a page for the web browser. Returns whether a level was entered.
UBOOL UGameEngine::Browse(FURL URL, const FTravelInfo *TravelInfo, FString &Error)
{
    const TCHAR *Position = 0;

    Error = L"";
    if (Audio)
        Audio->unk_98();

    if (!URL.Valid) {
        Error = FString::Printf(L"Invalid URL: %s", TextOf(URL.String()));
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
            appSprintf(Filename, L"%s\\Game%i.usa", TextOf(GPlatformInfo->SavePath),
                       GLevel->GetLevelInfo()->HubStackLevel - 1);
            wcscpy(SavedPortal, TextOf(URL.Portal));
            URL = FURL(&URL, Filename, TRAVEL_Partial);
            URL.Portal = SavedPortal;
        } else
            return 0;
    } else if (URL.HasOption(L"restart")) {
        URL = LastURL;
    } else if ((Position = URL.GetOption(L"load=", 0)) != 0) {
        FString LoadError;
        FString Text = FString::Printf(L"%s\\Save%i.usa?load", TextOf(GPlatformInfo->SavePath),
                                       appAtoi(Position));
        if (LoadMap(FURL(&LastURL, TextOf(Text), TRAVEL_Partial), 0, 0, LoadError, 0)) {
            INT i;
            for (i = 0; i < GLevel->GetLevelInfo()->HubStackLevel; i++) {
                TCHAR Src[MAX_PATH_TEXT], Dest[MAX_PATH_TEXT];
                appSprintf(Src, L"%s\\Save%i%i.usa", TextOf(GPlatformInfo->SavePath),
                           appAtoi(Position), i);
                appSprintf(Dest, L"%s\\Game%i.usa", TextOf(GPlatformInfo->SavePath), i);
                GFileManager->Copy(Src, Dest);
            }
            while (1) {
                Text = FString::Printf(L"%s\\Game%i.usa", TextOf(GPlatformInfo->SavePath), i++);
                if (GFileManager->FileSize(TextOf(Text)) <= 0)
                    break;
                GFileManager->Delete(TextOf(Text));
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
            SetProgress(L"Networking Failed", TextOf(GPendingLevel->Error), NOTICE_SECONDS);
            delete GPendingLevel;
            GPendingLevel = 0;
        }
        return 0;
    } else if (URL.IsInternal()) {
        Error = L"Connection Failed";
        return 0;
    } else {
        appLaunchURL(TextOf(URL.String()), L"", &Error);
        return 0;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Browse(UGameEngine *Engine, FURL *URL, FString &Error)
{
    Engine->UGameEngine::Browse(*URL, 0, Error);
}
