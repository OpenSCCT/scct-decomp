// lobby_match_found.cpp -- what the page of the lobby does for each match that the online service finds
#include "lobby_page.h"
#include "lobby_calls.h"
#include "map_list.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"

// CLobbyPage::MatchFound: lists the match, or joins it when the player looks for one like it, the name is invented
void CLobbyPage::MatchFound(void *Context, INT InMatch, INT InLobby, const ANSICHAR *Name, INT PlayerCount,
                            const FFoundSettings *Found, const ANSICHAR *Version)
{
    CLobbyPage *Page = (CLobbyPage *)Context;
    INT Count = Page->MatchList->GetLineCount();
    if (!InLobby || InLobby != Page->MatchLobby)
        return;
    if (Page->FilterPage->bFilterChosen) {
        FMatchSettings Filter;
        TCHAR *FilterName = Filter.Name;
        LoadSearchFilter(&Filter.Voice, &Filter.Difficulty, &Filter.MapId, &Filter.Mode, &FilterName);
        if (Found->Settings.Voice != Filter.Voice && Filter.Voice > 0)
            return;
        if (Found->Settings.Difficulty != Filter.Difficulty && Filter.Difficulty)
            return;
        if (Found->Settings.MapId != Filter.MapId && Filter.MapId != -1)
            return;
        if (Found->Settings.Mode != Filter.Mode && Filter.Mode)
            return;
        if (appStricmp(Found->Settings.Name, Filter.Name) && appStrcmp(Filter.Name, L""))
            return;
    }
    INT Line = -1;
    for (INT i = 0; Count > i; i++) {
        if (InMatch == GetLineNumber(Page->MatchList, i)) {
            Line = i;
            break;
        }
    }
    if (Line == -1) {
        INT LineCount = Page->MatchList->GetLineCount();
        for (INT i = 0; i < LineCount; i++) {
            if (!appStricmp(appFromAnsi(Name), *Page->Matches(i)->Name)) {
                Line = i;
                break;
            }
        }
    }
    ANSICHAR OwnVersion[33];
    GetProgramVersion(OwnVersion);
    FFoundMatch *Entry;
    if (Line == -1) {
        INT Index = -1;
        INT MatchCount = Page->Matches.Num();
        for (INT i = 0; MatchCount > i; i++) {
            if (InMatch == Page->Matches(i)->Match) {
                Index = i;
                break;
            }
        }
        if (Index == -1) {
            Entry = new FFoundMatch;
            Page->Matches.AddItem(Entry);
        } else {
            Entry = Page->Matches(Index);
        }
        Entry->Name = appFromAnsi(Name);
        Entry->Mode = Found->Settings.Mode;
        Entry->MapId = Found->Settings.MapId;
        Entry->Ping = Found->Ping;
        Entry->Match = InMatch;
        Entry->State = PlayerCount >= 2 ? FFoundMatch::STATE_Full : FFoundMatch::STATE_Open;
        Entry->bPassword = Found->bPassword != 0;
        if (appStricmp(Version, OwnVersion))
            Entry->State = FFoundMatch::STATE_OtherVersion;
        if (Page->MatchList->GetLineCount() >= MATCHES_PerPage) {
            Page->UpdatePageText();
            return;
        }
        Line = Page->MatchList->AddLine(L"", (magma::Material *)0);
    } else {
        Entry = Page->Matches(Line);
        Entry->Name = appFromAnsi(Name);
        Entry->Mode = Found->Settings.Mode;
        Entry->MapId = Found->Settings.MapId;
        Entry->Ping = Found->Ping;
        Entry->Match = InMatch;
        Entry->State = PlayerCount >= 2 ? FFoundMatch::STATE_Full : FFoundMatch::STATE_Open;
        Entry->bPassword = Found->bPassword != 0;
        if (appStricmp(Version, OwnVersion))
            Entry->State = FFoundMatch::STATE_OtherVersion;
        Page->Matches(Page->FirstMatch + Line) = Entry;
    }
    Page->MatchList->SetCellMaterial(Line, 0, Entry->bPassword ? Page->KeyIcon : 0);
    Page->MatchList->SetCellText(Line, 1, *Entry->Name);
    Page->MatchList->SetCellText(Line, 2, *GetModeName(Entry->Mode, 0));
    Page->MatchList->SetCellText(Line, 3, *GetMapTitle(Entry->MapId, 0));
    if (Entry->Ping < 124)
        Page->MatchList->SetCellMaterial(Line, 4, Page->GoodPing);
    else if (Entry->Ping < 200)
        Page->MatchList->SetCellMaterial(Line, 4, Page->MediumPing);
    else
        Page->MatchList->SetCellMaterial(Line, 4, Page->BadPing);
    SetLineNumber(Page->MatchList, Line, Entry->Match);
    if (Entry->State) {
        if (Page->MatchList->selected == Line)
            Page->MatchList->Select(-1, true, false);
        Page->MatchList->DisableLine(Line);
    } else {
        Page->MatchList->EnableLine(Line);
    }
    Page->UpdatePageText();
    if ((GMatchSearchRunning || GMatchSearchWanted) && PlayerCount < 2 && !appStricmp(Version, OwnVersion) &&
        !Entry->State && !Entry->bPassword) {
        if (GMatchSearchRunning) {
            ((CMenuManagerProgress *)Page->Manager)
                ->ShowProgress(true, Localize(L"COMMON", L"JoiningMsg", L"Localization\\PreGameMenus", 0, 0, 1), 0);
            Page->ListenToFriends(false);
            Page->StopSearch();
            JoinOnlineMatch(InMatch, appToAnsi(L""));
            Page->bProgressShown = true;
            Page->Search = GMatchSearchRunning ? SEARCH_Running : SEARCH_Wanted;
        } else {
            FMatchSettings Filter;
            TCHAR *FilterName = Filter.Name;
            LoadSearchFilter(&Filter.Voice, &Filter.Difficulty, &Filter.MapId, &Filter.Mode, &FilterName);
            if (Found->Settings.Voice != Filter.Voice && Filter.Voice > 0)
                return;
            if (Found->Settings.Difficulty != Filter.Difficulty && Filter.Difficulty)
                return;
            if (Found->Settings.MapId != Filter.MapId && Filter.MapId != -1)
                return;
            if (Found->Settings.Mode != Filter.Mode && Filter.Mode)
                return;
            if (appStricmp(Found->Settings.Name, Filter.Name) && appStrcmp(Filter.Name, L""))
                return;
            if (Entry->State || Entry->bPassword)
                return;
            ((CMenuManagerProgress *)Page->Manager)
                ->ShowProgress(true, Localize(L"COMMON", L"JoiningMsg", L"Localization\\PreGameMenus", 0, 0, 1), 0);
            Page->ListenToFriends(false);
            Page->StopSearch();
            JoinOnlineMatch(InMatch, appToAnsi(L""));
            Page->bProgressShown = true;
            Page->Search = SEARCH_Wanted;
        }
    }
}
