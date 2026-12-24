// scroll_text_pre_draw.cpp -- the scrolling text wraps its content into lines
#include "scroll_text_layout.h"
#include "../core/app_memzero.h"
#include "list_elem_destroy.h"

// UGUIScrollBarBase::eventAlignThumb
inline void UGUIScrollBarBase::eventAlignThumb()
{
    ProcessEvent(FindFunctionChecked(NAME_AlignThumb, 0), 0, 0);
}

// Kept out of line.
template<> __declspec(noinline) TArray<FString>::~TArray() { Remove(0, ArrayNum); }

// Puts another text in place of Dest. The name is invented.
inline FString &ReplaceText(FString &Dest, const FString &Text)
{
    Dest = Text;
    return Dest;
}

// The name is invented.
inline INT AddZeroedItem(TArray<FGUIListElem> &Array, INT Count = 1)
{
    INT Index = Array.Add(Count);
    appMemzero(&Array(Index), Count * sizeof(FGUIListElem));
    return Index;
}

// UGUIScrollText::PreDraw: wraps the content again when it or the width changed, then appends the
// new text and drops the oldest lines over the history limit
void UGUIScrollText::PreDraw(UCanvas *Canvas)
{
    if (bVisible && Style) {
        ItemCount = Elements.Num();
        UGUIList::PreDraw(Canvas);

        INT Width = (INT)(Bounds[2] - Bounds[0] - Style->BorderOffsets[0]
            - Style->BorderOffsets[2]);
        UFont *Font = Style->Fonts[0]->eventGetFont(Canvas->SizeX);
        if (bNewContent || Width != oldWidth) {
            TArray<FString> Lines;
            Canvas->WrapStringToArray(*Content, &Lines, Width, Font, **Separator);
            Elements.Empty(0);
            for (INT i = 0; i < Lines.Num(); i += 2) {
                Elements.AddZeroed();
                Elements(i).Item = Lines(i);
                if (i < Lines.Num() - 1) {
                    Elements.AddZeroed();
                    Elements(i + 1).Item = Lines(i + 1);
                }
            }
            ItemCount = Elements.Num();
            VisibleLines = ItemCount ? 0 : -1;
            VisibleChars = 0;
            oldWidth = Width;
            bNewContent = 0;
        }

        UBOOL bAtEnd = 0;
        if (ItemCount - 1 < Top + ItemsPerPage)
            bAtEnd = 1;
        if (NewText != FString("") && ItemsPerPage > 0) {
            Content += *(Separator + NewText);
            TArray<FString> Lines;
            Canvas->WrapStringToArray(*NewText, &Lines, Width, Font, **Separator);
            for (INT i = 0; i < Lines.Num(); i++) {
                INT Item = AddZeroedItem(Elements);
                Elements(Item).Item = Lines(i);
            }
            INT Excess = Elements.Num() - MaxHistory;
            if (MaxHistory > 0 && Excess > 0) {
                INT Count = 0;
                for (INT i = 0; i < Excess; i++)
                    Count += Elements(i).Item.Len() + 1;
                Elements.Remove(0, Excess);
                ReplaceText(Content, Content.Mid(Count));
            }
            ItemCount = Elements.Num();
            if (bAtEnd) {
                Top = Max(ItemCount - ItemsPerPage + 1, 0);
                if (MyScrollBar && ItemCount > 0)
                    MyScrollBar->eventAlignThumb();
            }
            ReplaceText(NewText, FString(""));
        }
    }
}
