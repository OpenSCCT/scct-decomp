// match_option_list.cpp -- the list with the options of a match that is hosted or looked for
#include "match_option_list.h"
#include "widget_access.h"
#include "../core/app_memory.h"

// The names of the widgets, as numbers.
extern const magma::Id RoomOptionsList;             // Lst_RoomOptions
extern const magma::Id OptionNameColumn;            // L_OptionName
extern const magma::Id OptionValueColumn;           // L_OptionValue

// CMatchOptions::Reset: nothing is chosen, the name is invented
void CMatchOptions::Reset()
{
    appMemzero(Name, sizeof(Name));
    appMemzero(Password, sizeof(Password));
    bPrivate = 0;
    MapId = -1;
    Difficulty = 0;
    Mode = 0;
    Language = 0;
    Voice = -1;
    FriendlyFire = -1;
    unk_68 = 0;
    appMemzero(unk_6c, sizeof(unk_6c));
}

// CMatchOptionList::~CMatchOptionList: the class and its name are invented
CMatchOptionList::~CMatchOptionList()
{
}

// CMatchOptionList::AddOptions: the names of the options are those of the allocations, the other names are invented
bool CMatchOptionList::AddOptions(bool bPassword, bool bName, bool bPlayerName)
{
    if (List)
        List->Clear();
    Values.Reset();
    if (bName || bPlayerName) {
        NameOption = new(L"CSessionOptionServerName") CSessionNameOption(bOffersAll);
        Options.AddOption(NameOption);
    }
    if (bPassword) {
        PasswordOption = new(L"CSessionOptionServerPassword") CSessionPasswordOption(bOffersAll);
        Options.AddOption(PasswordOption);
    }
    CSessionModeOption *ModeOption = new(L"CSessionOptionMode") CSessionModeOption(bOffersAll);
    Options.AddOption(ModeOption);
    CSessionMapOption *MapOption = new(L"CSessionOptionMap") CSessionMapOption(bOffersAll);
    Options.AddOption(MapOption);
    reinterpret_cast<CMatchModeOption *>(ModeOption)->SetMapOption(MapOption);
    Options.AddOption(new(L"CSessionOptionDifficulty") CSessionDifficultyOption(bOffersAll));
    return true;
}

// CMatchOptionList::CMatchOptionList: the class and its name are invented
CMatchOptionList::CMatchOptionList(CMenuManager *InManager)
    : bStored(0), List(0), NameOption(0), PasswordOption(0), Options(InManager), Manager(InManager), bOffersAll(false)
{
}

// CMatchOptionList::FindWidgets: the names of the widgets are the program's, that of the method is invented
bool CMatchOptionList::FindWidgets(magma::Page *Page)
{
    List = (magma::List *)FindChild(Page, RoomOptionsList)->content;
    List->AddColumn(OptionNameColumn);
    List->AddColumn(OptionValueColumn);
    return true;
}

// CMatchOptionList::OnActivate: offers the values of the chosen option, the name is invented
bool CMatchOptionList::OnActivate(magma::Widget &Widget)
{
    if (RoomOptionsList == Widget.GetId()) {
        Options.Edit(List, 0);
        return true;
    }
    return false;
}
