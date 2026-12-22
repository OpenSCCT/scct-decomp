// versus_gui_scroll_text_link.cpp -- what the scrolling text calls, linked in as context
//
// Retail keeps both functions out of line, each with the register convention the linker chooses
// from the body.
#include "versus_gui_script_layout.h"

// FString::operator!= (0x92bf0): the texts differ, without regard to case
__declspec(noinline) UBOOL FString::operator!=(const FString &Other) const
{
    return _wcsicmp(**this, *Other) != 0;
}

// Scaffolding for the link: holds the operator to the convention its class declares.
UBOOL (FString::*GLinkNotEqual)(const FString &) const = &FString::operator!=;

// TArray<FGUIListElem>::Empty (0x1637b0)
template<> __declspec(noinline) void TArray<FGUIListElem>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FGUIListElem();
    FArray::Empty(sizeof(FGUIListElem), Slack);
}

// Scaffolding for the link, not retail code: the callers that make the array function appear.
void Driver_ScrollTextLink(TArray<FGUIListElem> *Items, INT Slack)
{
    Items->Empty(Slack);
    Items[1].Empty(Slack + 1);
}
