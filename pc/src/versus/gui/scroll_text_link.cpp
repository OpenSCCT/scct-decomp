// scroll_text_link.cpp -- what the scrolling text calls, linked in as context
#include "script_layout.h"
#include "list_elem_destroy.h"

// FString::operator!=: the texts differ, without regard to case
__declspec(noinline) UBOOL FString::operator!=(const FString &Other) const
{
    return _wcsicmp(**this, *Other) != 0;
}

// Scaffolding for the link: holds the operator to the convention its class declares.
UBOOL (FString::*GLinkNotEqual)(const FString &) const = &FString::operator!=;

// TArray<FGUIListElem>::Empty
template<> __declspec(noinline) void TArray<FGUIListElem>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FGUIListElem();
    FArray::Empty(sizeof(FGUIListElem), Slack);
}

// Scaffolding for the link, not part of the unit.
void Driver_ScrollTextLink(TArray<FGUIListElem> *Items, INT Slack)
{
    Items->Empty(Slack);
    Items[1].Empty(Slack + 1);
}
