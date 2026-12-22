// versus_gui_control_drawing.cpp -- how panels, sliders and the lists across draw themselves
//
// Member names and offsets are those the script packages record for the GUI package.
#include "versus_gui_control_layout.h"

enum { MSAT_Blurry, MSAT_Watched, MSAT_Focused, MSAT_Pressed };     // states of a control

// UGUIPanel::Draw: the background and the box around it, then the controls
void UGUIPanel::Draw(UCanvas *Canvas)
{
    if (!bVisible)
        return;
    if (delegateOnDraw(Canvas))
        return;
    if (!MenuOwner)
        return;

    if (Background)
        Canvas->DrawTileFull_102590(Background, ActualLeft(), ActualTop(), ActualWidth(),
            ActualHeight());
    if (Style && bDrawBoundingBox)
        Style->Draw(Canvas, 0, ActualLeft(), ActualTop(), ActualWidth(), ActualHeight() - 2.f);
    UGUIMultiComponent::Draw(Canvas);
}

// UGUIHorzList::Draw
void UGUIHorzList::Draw(UCanvas *Canvas)
{
    if (bVisible && Style && ItemCount) {
        Style->Draw(Canvas, MenuState, ActualLeft(), ActualTop(), ActualWidth(), ActualHeight());

        ItemsPerPage = (INT)floor((ClientBounds[2] - ClientBounds[0]) / ItemWidth);
        INT X = (INT)ClientBounds[0];
        FLOAT Selected = (FLOAT)Index;
        if (bHotTrack && PerformInBounds(Controller->MouseX, Controller->MouseY))
            Selected = (FLOAT)(Top + appFloor((Controller->MouseX - ClientBounds[0]) / ItemWidth));

        for (INT i = 0; i < ItemsPerPage; i++) {
            BYTE OldState = MenuState;
            FLOAT Item = (FLOAT)(Top + i);
            if (Top + i < ItemCount) {
                UBOOL bSelected = Item == Selected;
                if (__OnDrawItem__Delegate.Object
                    && !__OnDrawItem__Delegate.Object->IsPendingKill()) {
                    delegateOnDrawItem(Canvas, (INT)Item, (FLOAT)X, ClientBounds[1],
                        (FLOAT)ItemWidth, ClientBounds[3] - ClientBounds[1], bSelected);
                } else {
                    if (bSelected) {
                        if (MenuState == MSAT_Focused) {
                            if (!SelectedImage)
                                Canvas->DrawTile(Controller->DefaultPens[0], (FLOAT)X,
                                    ClientBounds[1], (FLOAT)ItemWidth,
                                    ClientBounds[3] - ClientBounds[1], 0.f, 0.f, 32.f, 32.f, 0.f,
                                    SelectedBKColor);
                            else
                                Canvas->DrawTileStretched(SelectedImage, (FLOAT)X, ClientBounds[1],
                                    (FLOAT)ItemWidth, ClientBounds[3] - ClientBounds[1]);
                        }
                        MenuState = MSAT_Watched;
                    }
                    DrawItem(Canvas, (INT)Item, (FLOAT)X, ClientBounds[1], (FLOAT)ItemWidth,
                        ClientBounds[3] - ClientBounds[1]);
                }
            }
            MenuState = OldState;
            X += ItemWidth;
        }
    }
}

// UGUICircularList::Draw: the items go round, spread over the bounds when asked to
void UGUICircularList::Draw(UCanvas *Canvas)
{
    if (bVisible && Style && ItemCount && Controller) {
        Style->Draw(Canvas, MenuState, ActualLeft(), ActualTop(), ActualWidth(), ActualHeight());

        if (FixedItemsPerPage > 0)
            ItemsPerPage = FixedItemsPerPage;
        else
            ItemsPerPage = appFloor((ClientBounds[2] - ClientBounds[0]) / ItemWidth);

        INT X = (INT)ClientBounds[0];
        INT Width = (INT)(ClientBounds[2] - ClientBounds[0]);
        if (bCenterInBounds && ItemsPerPage * ItemWidth < Width)
            X += (Width - ItemsPerPage * ItemWidth) / 2;
        FLOAT Gap = 0.f;
        if (bFillBounds)
            Gap = (FLOAT)((Width - ItemsPerPage * ItemWidth) / ItemsPerPage);

        FLOAT Selected = (FLOAT)Index;
        if (bHotTrack && PerformInBounds(Controller->MouseX, Controller->MouseY))
            Selected = (FLOAT)(Top + appFloor((Controller->MouseX - ClientBounds[0]) / ItemWidth));

        for (INT i = 0; i < ItemsPerPage; i++) {
            BYTE OldState = MenuState;
            FLOAT Item = (FLOAT)((Top + i) % ItemCount);
            UBOOL bSelected = Item == Selected;
            if (__OnDrawItem__Delegate.Object
                && !__OnDrawItem__Delegate.Object->IsPendingKill()) {
                delegateOnDrawItem(Canvas, (INT)Item, (FLOAT)X, ClientBounds[1], (FLOAT)ItemWidth,
                    ClientBounds[3] - ClientBounds[1], bSelected);
            } else {
                if (bSelected) {
                    if (MenuState == MSAT_Focused) {
                        if (!SelectedImage)
                            Canvas->DrawTile(Controller->DefaultPens[0], (FLOAT)X, ClientBounds[1],
                                (FLOAT)ItemWidth, ClientBounds[3] - ClientBounds[1], 0.f, 0.f,
                                32.f, 32.f, 0.f, SelectedBKColor);
                        else
                            Canvas->DrawTileStretched(SelectedImage, (FLOAT)X, ClientBounds[1],
                                (FLOAT)ItemWidth, ClientBounds[3] - ClientBounds[1]);
                    }
                    MenuState = MSAT_Watched;
                }
                DrawItem(Canvas, (INT)Item, (FLOAT)X, ClientBounds[1], (FLOAT)ItemWidth,
                    ClientBounds[3] - ClientBounds[1]);
            }
            MenuState = OldState;
            if (!bFillBounds)
                X += ItemWidth;
            else
                X = (INT)((FLOAT)X + ItemWidth + Gap);
        }
    }
}

// UGUIListFriends::DrawItem: the name, after an icon that tells how the friend is connected
void UGUIListFriends::DrawItem(UCanvas *Canvas, INT Item, FLOAT X, FLOAT Y, FLOAT Width,
    FLOAT Height)
{
    const TCHAR *Text = *Elements(Item).Item;
    if (Elements(Item).ExtraStrData.Num()) {
        const TCHAR *Status = (const TCHAR *)Elements(Item).ExtraStrData.Data;
        if (Status[0] == 'O') {
            UTexture *Icon = TexOnline;
            if (Status[1] == 'I')
                Icon = TexInvited;
            FLOAT USize = (FLOAT)Icon->MaterialUSize();
            FLOAT VSize = (FLOAT)Icon->MaterialVSize();
            Canvas->DrawColor = Style->ImgColors[MenuState];
            Canvas->DrawTile(Icon, X + 5.f, Y + (Height - 16.f) * 0.5f, 16.f, 16.f, 0.f, 0.f,
                USize, VSize, 0.f, Canvas->DrawColor);
        }
    }
    Style->DrawText(Canvas, MenuState, X, Y, Width, Height, 1, Text);
}

// UGUIComboBox::PreDraw: places the edit box, the button and the list that drops down
void UGUIComboBox::PreDraw(UCanvas *Canvas)
{
    UGUIMultiComponent::PreDraw(Canvas);
    if (!bVisible)
        return;

    FLOAT Width = ActualWidth();
    FLOAT ListWidth = ActualWidth();
    Controls(0)->SetPosition(Width, ActualHeight(), ActualLeft(), ActualTop());
    Controls(1)->SetPosition(ActualHeight() * 0.5f, ActualHeight() * 0.5f,
        ActualLeft() + ActualHeight() * 0.25f, ActualTop() + ActualHeight() * 0.25f);
    if (!List)
        return;

    INT Count = List->Elements.Num();
    if (Count > MaxVisibleItems)
        Count = MaxVisibleItems;
    if (Count < 0)
        Count = 8;
    if (Count > 0 && List->Style) {
        INT ListHeight = Count * List->ItemHeight + List->Style->BorderOffsets[0]
            + List->Style->BorderOffsets[2];
        INT Y = (INT)(ActualTop() - ListHeight / 4);
        if (Y < 35)
            Y = 35;
        if (Y + ListHeight > Canvas->ClipY)
            Y = (INT)(ActualTop() - ListHeight - 1.f);
        FLOAT Right = Canvas->ClipX - 22.f;
        if (ActualLeft() + ActualWidth() * (1.f / 6.f) + ActualWidth() > Right)
            ListWidth = Right - (ActualLeft() + ActualWidth() * (1.f / 6.f));
        Controls(2)->SetPosition(ListWidth, (FLOAT)ListHeight,
            ActualLeft() + ActualWidth() * (1.f / 6.f), (FLOAT)Y);
    }
}

// UGUITabControl::PreDraw: lays the tabs out in rows
void UGUITabControl::PreDraw(UCanvas *Canvas)
{
    UGUIMultiComponent::PreDraw(Canvas);

    FLOAT Height = TabHeight;
    if (Height < 1.f)
        Height *= Controller->Master->Client->Viewports(0)->SizeY;
    FLOAT Width = ActualWidth();
    if (BackgroundStyle)
        Width = Width - BackgroundStyle->BorderOffsets[0] - BackgroundStyle->BorderOffsets[2];
    WinHeight = 0.f;

    INT XL, YL;
    INT First = 0, Extra, X, i;
    FLOAT RowWidth = 0.f, Bottom = 0.f, TabWidth;
    INT Y = BackgroundStyle ? BackgroundStyle->BorderOffsets[1] : 0;
    INT Count = 0;
    for (i = 0; i < TabStack.Num(); i++) {
        TabStack(i)->Style->TextSize(Canvas, TabStack(i)->MenuState, *TabStack(i)->Caption, XL,
            YL);
        TabWidth = (FLOAT)(XL + TabStack(i)->Style->BorderOffsets[0]
            + TabStack(i)->Style->BorderOffsets[2] + 10);
        if (RowWidth + TabWidth > Width) {
            Extra = bFillSpace ? (INT)floor((Width - RowWidth) / Count) : 0;
            X = BackgroundStyle ? BackgroundStyle->BorderOffsets[0] : 0;
            for (; Count > 0; Count--) {
                TabStack(First)->Style->TextSize(Canvas, TabStack(First)->MenuState,
                    *TabStack(First)->Caption, XL, YL);
                FLOAT W = (FLOAT)(XL + TabStack(First)->Style->BorderOffsets[0]
                    + TabStack(First)->Style->BorderOffsets[2] + Extra + 10);
                TabStack(First)->SetPosition(W, Height, (FLOAT)X, (FLOAT)Y);
                X = (INT)(X + W);
                First++;
                Bottom = ActualTop() + Y + Height;
            }
            Y = (INT)(Y + (Height - 3.f));
            WinHeight += Height - 3.f;
            RowWidth = 0.f;
        }
        RowWidth += TabWidth;
        Count++;
    }
    if (Count > 0) {
        Extra = bFillSpace ? (INT)floor((Width - RowWidth) / Count) : 0;
        X = BackgroundStyle ? BackgroundStyle->BorderOffsets[0] : 0;
        for (; Count > 0; Count--) {
            TabStack(First)->Style->TextSize(Canvas, TabStack(First)->MenuState,
                *TabStack(First)->Caption, XL, YL);
            FLOAT W = (FLOAT)(XL + TabStack(First)->Style->BorderOffsets[0]
                + TabStack(First)->Style->BorderOffsets[2] + Extra + 10);
            TabStack(First)->SetPosition(W, Height, (FLOAT)X, (FLOAT)Y);
            X = (INT)(X + W);
            First++;
            Bottom = ActualTop() + Y + Height;
        }
        WinHeight += Height - 3.f;
    }

    if (bDockPanels && ActiveTab && ActiveTab->MyPanel)
        ActiveTab->MyPanel->WinTop = Bottom;
    for (i = 0; i < TabStack.Num(); i++)
        TabStack(i)->PreDraw(Canvas);
    if (BackgroundStyle)
        WinHeight += (FLOAT)BackgroundStyle->BorderOffsets[2] + BackgroundStyle->BorderOffsets[0];
    if (FocusedControl)
        FocusedControl->PreDraw(Canvas);
}

// UGUISlider::Draw: the track, the marker at the value and the caption below
void UGUISlider::Draw(UCanvas *Canvas)
{
    if (!Style || !bVisible || (MinValue == 0.f && MaxValue == 0.f))
        return;

    UGUIComponent::Draw(Canvas);
    FLOAT MarkerWidth = Canvas->SizeX * 0.025f;
    FLOAT Half = MarkerWidth * 0.5f;
    Style->Draw(Canvas, 0, (ActualLeft() + Half), (ActualTop() + ActualHeight() * 0.25f),
        ActualWidth() - MarkerWidth, (ActualHeight() * 0.5f));

    FLOAT Offset = (ActualWidth() - MarkerWidth) * ((Value - MinValue) / (MaxValue - MinValue));
    FLOAT X = ActualLeft() + Offset + Half - Half;
    FLOAT Y = ActualTop();
    FLOAT H = ActualHeight();
    Style->Draw(Canvas, MenuState, X, Y, MarkerWidth, H);
    if (CaptionStyle) {
        INT XL, YL;
        CaptionStyle->TextSize(Canvas, 0, L"WQ,", XL, YL);
        CaptionStyle->DrawText(Canvas, 0, ActualLeft(), Y + H, ActualWidth(), (FLOAT)YL, 1,
            *delegateOnDrawCaption());
    }
}
