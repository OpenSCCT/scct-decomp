// option_list.cpp -- a list whose lines are options, each with a title and a value
//
// The names are invented. Each line of the list keeps its option in the place of a material.

#include "option_list.h"
#include "option_values.h"
#include "widget_access.h"
#include "../core/compiled_out_check.h"

// GetLineOption: the option of a line
static inline COption *GetLineOption(const magma::List *List, short Line)
{
    return (COption *)List->lines[Line].material;
}

// COptionList::OfferValues
void COptionList::OfferValues(const TArray<FString> &Values, INT Selected,
                              COptionListener *InListener)
{
    Manager->OfferValues(Values, Selected, InListener);
}

// COptionList::AskText
void COptionList::AskText(const FString &Text, INT MaxLength, COptionListener *InListener)
{
    Manager->AskText(Text, MaxLength, InListener);
}

// COptionList::ToProfile
void COptionList::ToProfile(CPlayerProfile *Profile)
{
    for (INT i = 0; i < Options.Num(); i++)
        Options(i)->ToProfile(Profile);
}

// COptionList::FromProfile
void COptionList::FromProfile(CPlayerProfile *Profile)
{
    for (INT i = 0; i < Options.Num(); i++)
        Options(i)->FromProfile(Profile);
}

// COptionList::LoadOptions
void COptionList::LoadOptions(const FSessionOptions *SessionOptions)
{
    for (INT i = 0; i < Options.Num(); i++)
        Options(i)->LoadOptions(SessionOptions);
}

// COptionList::LoadSettings
void COptionList::LoadSettings(const FSessionSettings *Settings)
{
    for (INT i = 0; i < Options.Num(); i++)
        Options(i)->LoadSettings(Settings);
}

// COptionList::Store
void COptionList::Store(FSessionOptions *SessionOptions)
{
    for (INT i = 0; i < Options.Num(); i++)
        Options(i)->Store(SessionOptions);
}

// COptionList::Edit: offers the values of the selected option
void COptionList::Edit(magma::List *List, COptionListListener *InListener)
{
    if (List && List->GetLineCount()) {
        COption *Option = GetLineOption(List, List->selected);
        if (Option) {
            EditedList = List;
            Listener = InListener;
            Option->Edit();
        }
    }
}

// COptionList::ShowValues
void COptionList::ShowValues(magma::List *List)
{
    if (List) {
        for (INT Line = 0; Line < List->GetLineCount(); Line++) {
            COption *Option = GetLineOption(List, Line);
            if (Option && List->GetColumnCount() > 1) {
                FString Value = Option->GetValue();
                List->SetCellText(Line, 1, *Value.Caps());
            }
        }
    }
}

// COptionList::Show
void COptionList::Show(magma::List *List)
{
    if (List) {
        List->Clear();
        for (INT i = 0; i < Options.Num(); i++) {
            short Line = List->AddLine(L"", 0);
            check(i < Options.Num());
            if (List->GetColumnCount() > 0) {
                FString Title = Options(i)->GetTitle();
                List->SetCellText(Line, 0, *Title.Caps());
            }
            List->lines[Line].material = (magma::Material *)Options(i);
        }
        // FAKEMATCH: a text whose use is not known, only its destructor is left
        FString Unused;
    }
}

// COptionList::SelectNext: gives the selected option its next value
void COptionList::SelectNext(magma::List *List)
{
    if (List) {
        if (List->GetLineCount()) {
            COption *Option = GetLineOption(List, List->selected);
            if (Option)
                Option->SelectNext();
        }
        ShowValues(List);
    }
}

// COptionList::SelectPrevious: gives the selected option its previous value
void COptionList::SelectPrevious(magma::List *List)
{
    if (List) {
        if (List->GetLineCount()) {
            COption *Option = GetLineOption(List, List->selected);
            if (Option)
                Option->SelectPrevious();
        }
        ShowValues(List);
    }
}

// COptionList::Empty
void COptionList::Empty()
{
    for (INT i = 0; i < Options.Num(); i++)
        delete Options(i);
    Options.Empty();
}

// COptionList::COptionList
COptionList::COptionList(CMenuManager *InManager)
    : EditedList(0), Listener(0), Manager(InManager)
{
}

// COptionList::~COptionList
COptionList::~COptionList()
{
    Empty();
}

// COptionList::Refresh: a value was chosen
void COptionList::Refresh()
{
    if (EditedList) {
        ShowValues(EditedList);
        EditedList = 0;
        if (Listener)
            Listener->OnOptionsChanged();
        Listener = 0;
    }
}

// COptionList::AddOption
void COptionList::AddOption(COption *Option)
{
    Option->SetList(this);
    Options.AddItem(Option);
}
