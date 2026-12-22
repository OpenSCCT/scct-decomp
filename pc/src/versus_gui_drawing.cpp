// versus_gui_drawing.cpp -- how the GUI controls draw themselves
#include "versus_gui_script_layout.h"

// UGUIVertList::Draw
void UGUIVertList::Draw(UCanvas *Canvas)
{
    if (bVisible && Style && (ItemCount || bVisibleWhenEmpty)) {
        Style->Draw(Canvas, MenuState, ActualLeft(), ActualTop(), ActualWidth(), ActualHeight());

        INT Y = (INT)ClientBounds[1];
        if (bHotTrack && Controller->HasMouseMoved()
            && PerformInBounds(Controller->MouseX, Controller->MouseY)) {
            Index = appFloor((Controller->MouseY - ClientBounds[1]) / ItemHeight) + Top;
            if (Index >= ItemCount)
                Index = ItemCount - 1;
        }

        for (INT i = 0; i < ItemsPerPage; i++) {
            BYTE OldState = MenuState;
            if (Top + i < ItemCount) {
                UBOOL bSelected = Top + i == Index;
                if (__OnDrawItem__Delegate.Object
                    && !__OnDrawItem__Delegate.Object->IsPendingKill()) {
                    if (MenuState == 3)
                        MenuState = 2;
                    delegateOnDrawItem(Canvas, Top + i, ClientBounds[0], (FLOAT)Y,
                        ClientBounds[2] - ClientBounds[0], (FLOAT)ItemHeight, bSelected);
                } else {
                    if (bSelected) {
                        if (MenuState == 2 || MenuState == 3) {
                            if (!SelectedImage) {
                                Canvas->DrawTile(Controller->DefaultPens[0], ClientBounds[0],
                                    (FLOAT)Y, ClientBounds[2] - ClientBounds[0], (FLOAT)ItemHeight,
                                    0.f, 0.f, 32.f, 32.f, 0.f, SelectedBKColor);
                            } else {
                                Canvas->DrawColor = SelectedBKColor;
                                Canvas->DrawTileStretched(SelectedImage, ClientBounds[0], (FLOAT)Y,
                                    ClientBounds[2] - ClientBounds[0], (FLOAT)ItemHeight);
                                SelLeft = ClientBounds[0];
                                SelTop = (FLOAT)Y;
                                SelWidth = ClientBounds[2] - ClientBounds[0];
                                SelHeight = (FLOAT)ItemHeight;
                            }
                        }
                        MenuState = 3;
                    } else if (MenuState == 3)
                        MenuState = 2;
                    if (OldState == 4)
                        MenuState = 4;
                    DrawItem(Canvas, Top + i, ClientBounds[0], (FLOAT)Y,
                        ClientBounds[2] - ClientBounds[0], (FLOAT)ItemHeight);
                }
            }
            MenuState = OldState;
            Y += ItemHeight;
        }
    }
}

// UGUIMultiColumnListHeader::Draw
void UGUIMultiColumnListHeader::Draw(UCanvas *Canvas)
{
    if (bVisible && Style) {
        UGUIComponent::Draw(Canvas);
        FLOAT X = ActualLeft();
        for (INT i = 0; i < MyList->ColumnWidths.Num(); i++) {
            FLOAT Width = Min(MyList->ColumnWidths(i), ActualLeft() + ActualWidth() - X);
            if (Width > 0.f) {
                BYTE State;
                if (i == MyList->SortColumn)
                    State = 2;
                else
                    State = i == ClickingCol ? 3 : 0;
                Style->Draw(Canvas, State, X, ActualTop(), Width, ActualHeight());
                Style->DrawText(Canvas, State, X + Style->BorderOffsets[0],
                    ActualTop() + Style->BorderOffsets[1],
                    Width - Style->BorderOffsets[0] - Style->BorderOffsets[2],
                    ActualHeight() - Style->BorderOffsets[1] - Style->BorderOffsets[3],
                    1, *MyList->ColumnHeadings[i]);
                X += Width;
            }
        }
        FLOAT Right = ActualLeft() + ActualWidth();
        if (X < Right)
            Style->Draw(Canvas, 0, X, ActualTop(), Right - X, ActualHeight());
    }
}

// UGUIScrollText::DrawItem -- the line being typed ends in a cursor
void UGUIScrollText::DrawItem(UCanvas *Canvas, INT Item, FLOAT X, FLOAT Y, FLOAT Width,
    FLOAT Height)
{
    if (!bStopped && Item == VisibleLines) {
        Style->DrawText(Canvas, MenuState, X, Y, Width, Height, TextAlign,
            *Elements(Item).Item.Left(VisibleChars));
        INT XL, YL;
        Style->TextSize(Canvas, MenuState, *Elements(Item).Item.Left(VisibleChars), XL, YL);
        switch (TextAlign) {
        case 0:
            X += XL;
            break;
        case 1:
            X += (XL + Width) * 0.5f;
            break;
        case 2:
            X += Width;
            break;
        }
        Canvas->Style = 5;
        Canvas->DrawTile(Controller->DefaultPens[0], X, Y, YL / 2, YL, 0.f, 0.f, 1.f, 1.f, 0.f,
            FColor(0x49, 0x70, 0x56, (BYTE)Controller->FastCursorFade));
    } else
        Style->DrawText(Canvas, MenuState, X, Y, Width, Height, TextAlign, *Elements(Item).Item);
}

// UGUICheckBox::Draw
void UGUICheckBox::Draw(UCanvas *Canvas)
{
    if (bVisible && Style) {
        UGUIComponent::Draw(Canvas);

        FLOAT Width, Height;
        if (fGraphWidth != 0.f && fGraphHeigth != 0.f) {
            Width = fGraphWidth;
            Height = fGraphHeigth;
        } else {
            UFont *Font = Style->Fonts[MenuState]->eventGetFont(Canvas->SizeX);
            if (Font) {
                INT XL, YL;
                Canvas->StrLen(Font, 1.f, 1.f, XL, YL, L"A");
                Width = Height = (FLOAT)YL;
            } else {
                Width = 16.f;
                Height = 16.f;
            }
        }

        FLOAT X = 0.f;
        FLOAT Y = ActualTop() + (ActualHeight() - Height) * 0.5f;
        if (BoxAlign == 0)
            X = ActualLeft() + 10.f;
        else if (BoxAlign == 2)
            X = ActualLeft() + ActualWidth() - 1.f - Width;
        else if (BoxAlign == 1)
            X = ActualLeft() + (ActualWidth() - Width) * 0.5f;

        if (bValue) {
            FLOAT UL = (FLOAT)tGraphic->MaterialUSize();
            FLOAT VL = (FLOAT)tGraphic->MaterialVSize();
            Canvas->DrawColor = Style->ImgColors[MenuState];
            Canvas->DrawTile(tGraphic, X, Y, Width, Height, 0.f, 0.f, UL, VL, 0.f,
                Canvas->DrawColor);
        } else {
            FLOAT UL = (FLOAT)tGraphicUnChecked->MaterialUSize();
            FLOAT VL = (FLOAT)tGraphicUnChecked->MaterialVSize();
            Canvas->DrawColor = Style->ImgColors[MenuState];
            Canvas->DrawTile(tGraphicUnChecked, X, Y, Width, Height, 0.f, 0.f, UL, VL, 0.f,
                Canvas->DrawColor);
        }

        Style->Draw(Canvas, MenuState, ActualLeft(), ActualTop(), ActualWidth(), ActualHeight());
        Style->DrawText(Canvas, MenuState, ActualLeft() + Width, ActualTop(), ActualWidth(),
            ActualHeight(), TextAlign, *Caption);
    }
}

// UGUIVertScrollBarLabel::Draw
void UGUIVertScrollBarLabel::Draw(UCanvas *Canvas)
{
    if (bVisible && MyLabel && MyLabel->ItemCount) {
        UGUIMultiComponent::Draw(Canvas);
        if (Style)
            Style->Draw(Canvas, MenuState, ActualLeft(), ActualTop(), ActualWidth(),
                ActualHeight());
    }
}

// UGUIChatBox::PreDraw
void UGUIChatBox::PreDraw(UCanvas *Canvas)
{
    UGUIMultiComponent::PreDraw(Canvas);
    if (bVisible && Style && TypeBox) {
        FLOAT Width = ActualWidth();
        FLOAT Height = ActualHeight();
        INT XL = 0, YL;
        Controls(2)->Style->TextSize(Canvas, MenuState, *TypeBox->Caption, XL, YL);
        XL += Style->BorderOffsets[0] + Style->BorderOffsets[2];
        Controls(0)->SetPosition(Width, Height - ChatHeight, ActualLeft(), ActualTop());
        Controls(1)->SetPosition(Width - XL, ChatHeight, ActualLeft() + XL,
            ActualTop() + Controls(0)->ActualHeight());
        Controls(2)->SetPosition(XL, ChatHeight, ActualLeft(),
            ActualTop() + Controls(0)->ActualHeight());
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Drawing(UGUIVertList *List, UGUIMultiColumnListHeader *Header, UGUIScrollText *Text,
    UGUICheckBox *Check, UGUIVertScrollBarLabel *Bar, UGUIChatBox *Box, UCanvas *Canvas, INT Item,
    FLOAT X, FLOAT Y)
{
    List->UGUIVertList::Draw(Canvas);
    Header->UGUIMultiColumnListHeader::Draw(Canvas);
    Text->UGUIScrollText::DrawItem(Canvas, Item, X, Y, Y, X);
    Check->UGUICheckBox::Draw(Canvas);
    Bar->UGUIVertScrollBarLabel::Draw(Canvas);
    Box->UGUIChatBox::PreDraw(Canvas);
}
