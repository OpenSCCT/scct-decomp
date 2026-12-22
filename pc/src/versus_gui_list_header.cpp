// versus_gui_list_header.cpp -- the header of a column list and the frame of a scrolling text
#include "versus_gui_script_layout.h"

// UGUIMultiColumnListHeader::PreDraw -- as high as a line of text
void UGUIMultiColumnListHeader::PreDraw(UCanvas *Canvas)
{
    UGUIComponent::PreDraw(Canvas);
    if (Style) {
        INT XL, YL;
        Style->TextSize(Canvas, MenuState, L"A", XL, YL);
        WinHeight = YL * 1.2;
    }
}

// UGUIMultiColumnListHeader::MousePressed -- starts to size a column or sorts by it
UBOOL UGUIMultiColumnListHeader::MousePressed(UBOOL IsRepeat)
{
    UGUIComponent::MousePressed(IsRepeat);
    if (!IsRepeat) {
        ClickingCol = -1;
        SizingCol = -1;
        FLOAT X = ActualLeft();
        INT i;
        for (i = 0; i < MyList->ColumnWidths.Num(); i++) {
            X += MyList->ColumnWidths(i);
            if (X >= Controller->MouseX - 2.f && X <= Controller->MouseX + 2.f) {
                bCaptureMouse = 1;
                SizingCol = i;
            } else if (SizingCol >= 0)
                return 1;
        }

        X = ActualLeft();
        for (i = 0; i < MyList->ColumnWidths.Num(); i++) {
            if (Controller->MouseX >= X + 5.f
                && Controller->MouseX <= X + MyList->ColumnWidths(i) - 5.f
                && MyList->ColumnWidths(i) > 10.f) {
                ClickingCol = i;
                if (MyList->SortColumn == i) {
                    MyList->SortDescending = !MyList->SortDescending;
                    if (MyList->SortDescending)
                        Controller->PlayInterfaceSound(4);
                    else
                        Controller->PlayInterfaceSound(3);
                } else if (MyList->SortColumn != -1) {
                    MyList->SortColumn = i;
                    MyList->SortDescending = 0;
                    Controller->PlayInterfaceSound(3);
                }
                MyList->eventOnSortChanged();
                return 1;
            }
            X += MyList->ColumnWidths(i);
        }
    }
    return 1;
}

// UGUIScrollText::Draw -- while the text is typed, only the lines so far count
void UGUIScrollText::Draw(UCanvas *Canvas)
{
    if (bVisible && Style) {
        if (!bStopped) {
            INT NewTop = Max(VisibleLines - ItemsPerPage + 1, 0);
            if (Top != NewTop) {
                Top = NewTop;
                if (MyScrollBar && Elements.Num() > 0)
                    MyScrollBar->eventAlignThumb();
            }
            INT OldCount = ItemCount;
            ItemCount = VisibleLines + 1;
            Index = -1;
            UGUIVertList::Draw(Canvas);
            ItemCount = OldCount;
        } else {
            ItemCount = Elements.Num();
            Index = -1;
            UGUIVertList::Draw(Canvas);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_ListHeader(UGUIScrollText *Text, UGUIMultiColumnListHeader *Header, UCanvas *Canvas,
    UBOOL bRepeat)
{
    Text->UGUIScrollText::Draw(Canvas);
    Header->UGUIMultiColumnListHeader::PreDraw(Canvas);
    Header->UGUIMultiColumnListHeader::PreDraw(Canvas);
    Header->UGUIMultiColumnListHeader::MousePressed(bRepeat);
}
