// versus_gui_controller_frame.cpp -- GUI.GUIController: input, drawing and the map natives
#include "versus_gui_controller_layout.h"
#include "versus_engine_globals.h"

__declspec(nothrow) void appClipboardCopy(const TCHAR *Text);

// The game-wide state the current level hangs from; identity unknown.
struct UnkType_3923C0 {
    BYTE          unk_0[0x130];
    class ULevel *Level;
};
extern UnkType_3923C0 *unk_3923c0;

// The loader of a level's package, up to the number that marks amateur maps.
class ULinkerLoad : public UObject {
public:
    BYTE unk_28[0xa8 - 0x28];
    INT  unk_a8;
};

class ULevel : public UObject {
};

// The key state of the frame's last input event.

// UGUIController::NativePostRender
// Draws the open page, the mouse cursor and the two debugging overlays.
void UGUIController::NativePostRender(UCanvas *Canvas)
{
    if (!Canvas || !Master || !Master->Client || !Master->Client->Viewports.Num()
        || !Master->Client->Viewports(0))
        return;

    Canvas->CurX = 0.0f;
    Canvas->Style = 1;
    if (ActivePage) {
        if (ActivePage->ParentPage)
            ActivePage->ParentPage->Draw(Canvas);
        ActivePage->Draw(Canvas);
    }

    if (!Master->Client->Viewports(0)->bWindowsMouseAvailable) {
        UMaterial *Cursor;
        FVector Offset;
        if (ActiveControl) {
            Cursor = MouseCursors(ActiveControl->MouseCursorIndex);
            Offset = MouseCursorOffset(ActiveControl->MouseCursorIndex);
        } else {
            Cursor = MouseCursors(0);
            Offset = MouseCursorOffset(0);
        }
        if (Cursor) {
            Canvas->DrawColor = FColor(128, 128, 128, 255);
            Canvas->Style = 5;
            FLOAT Scale = Canvas->SizeX * 0.00078125;
            if (Canvas->SizeX < 640)
                Scale = 1.0f;
            INT X = Clamp<INT>(MouseX, 0, Canvas->SizeX);
            INT Y = Clamp<INT>(MouseY, 0, Canvas->SizeY);
            FLOAT Width = Cursor->MaterialUSize() * Scale;
            FLOAT Height = Cursor->MaterialVSize() * Scale;
            INT DrawX = (INT)(X - Offset.X * Width);
            INT DrawY = (INT)(Y - Offset.Y * Height);
            LastMouseX = MouseX;
            LastMouseY = MouseY;
            MouseX = X;
            MouseY = Y;
            Canvas->DrawTile(Cursor, DrawX, DrawY, Width, Height, 0.0f, 0.0f,
                Cursor->MaterialUSize(), Cursor->MaterialVSize(), Canvas->Z, Canvas->DrawColor);
        }
    } else if (ActiveControl) {
        ViewportOwner->SelectedCursor = ActiveControl->MouseCursorIndex;
    }

    if (bDesignMode) {
        Canvas->CurX = 0.0f;
        Canvas->CurY = 0.0f;
        UGUIFont *MenuFont = eventGetMenuFont(L"GUIVerySmallDenFont");
        if (MenuFont) {
            UFont *Font = MenuFont->eventGetFont(640);
            if (!Font)
                return;
            Canvas->Font = Font;
        }
        INT XL, YL;
        Canvas->StrLen(Canvas->Font, 1.0f, 1.0f, XL, YL, L"W");
        if (MoveControl) {
            if (ShiftPressed)
                return;
            Canvas->DrawTile(DefaultPens[0], 0.0f, 0.0f, Canvas->SizeX, YL, 0.0f, 0.0f, 32.0f, 32.0f,
                0.0f, FColor(0, 0, 0, 255));
            Canvas->DrawTextJustified(2, 0.0f, 0.0f, Canvas->SizeX, YL, L"%s  :Move",
                MoveControl->GetFullName());
            if (bHighlightCurrent)
                Canvas->DrawTileStretched(WhiteBorder, MoveControl->Bounds[0],
                    MoveControl->Bounds[1], MoveControl->Bounds[2] - MoveControl->Bounds[0],
                    MoveControl->Bounds[3] - MoveControl->Bounds[1]);
        }
        if (ShiftPressed)
            return;
        Canvas->DrawTile(DefaultPens[0], 0.0f, YL, Canvas->SizeX, YL, 0.0f, 0.0f, 32.0f, 32.0f, 0.0f,
            FColor(0, 0, 0, 255));
        if (FocusedControl)
            Canvas->DrawTextJustified(0, 0.0f, YL, Canvas->SizeX, YL * 2, L"%s (%i) :focus",
                FocusedControl->GetFullName(), FocusedControl->bCaptureMouse);
        else
            Canvas->DrawTextJustified(0, 0.0f, YL, Canvas->SizeX, YL * 2, L"None  :Focus");
        Canvas->DrawTile(DefaultPens[0], 0.0f, Canvas->SizeY - YL, Canvas->SizeX, YL, 0.0f, 0.0f,
            32.0f, 32.0f, 0.0f, FColor(0, 0, 0, 255));
        if (ActiveControl)
            Canvas->DrawTextJustified(0, 0.0f, Canvas->SizeY - YL, Canvas->SizeX, Canvas->SizeY,
                L"%s (%i) (%i)  :Active", ActiveControl->GetFullName(), ActiveControl->MenuState,
                ActiveControl->bCaptureMouse);
        else
            Canvas->DrawTextJustified(0, 0.0f, Canvas->SizeY - YL, Canvas->SizeX, Canvas->SizeY,
                L"None  :Active");
    }

    if (bDebugMode) {
        FLOAT Y = 40.0f;
        INT XL, YL;
        Canvas->CurX = 0.0f;
        Canvas->CurY = 0.0f;
        Canvas->DrawColor.G = 128;
        Canvas->DrawColor.B = 128;
        Canvas->DrawColor.A = 255;
        Canvas->Font = Canvas->TinyFont;
        Canvas->StrLen(Canvas->Font, 1.0f, 1.0f, XL, YL, L"W");
        for (INT i = 0; i < MenuStack.Num(); i++) {
            if (!MenuStack(i))
                return;
            Canvas->DrawColor.R = 128;
            Canvas->DrawTextJustified(0, 10.0f, Y, Canvas->SizeX, Y + YL, MenuStack(i)->GetName());
            Canvas->DrawColor.R = 255;
            Canvas->DrawTextJustified(0, 400.0f, Y, Canvas->SizeX, Y + YL,
                *MenuStack(i)->TitlePage);
            Y += YL + 1;
        }
    }
}

// UGUIController::execGetCurrentRes
// Returns the size of the game window as text, "800x600".
void UGUIController::execGetCurrentRes(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (!Master || !Master->Client || !Master->Client->Viewports.Num()
        || !Master->Client->Viewports(0))
        *(FString *)Result = FString::Printf(L"");
    else
        *(FString *)Result = FString::Printf(L"%ix%i",
            Master->Client->Viewports(0)->SizeX * Master->Client->Viewports(0)->ScaleX,
            Master->Client->Viewports(0)->SizeY * Master->Client->Viewports(0)->ScaleY);
}

// UGUIController::execIsAmateurMap
// Returns whether the current level's package carries the number 300.
void UGUIController::execIsAmateurMap(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    UBOOL bAmateur = 0;
    if (unk_3923c0->Level->Linker->unk_a8 == 300)
        bAmateur = 1;
    *(UBOOL *)Result = bAmateur;
}

// UGUIController::NativeKeyEvent
// Handles a key, button or axis: the design mode's own keys first, then the mouse, then the pages.
UBOOL UGUIController::NativeKeyEvent(BYTE &iKey, BYTE &State, FLOAT Delta)
{
    if (!Master || !Master->Client || !Master->Client->Viewports.Num()
        || !Master->Client->Viewports(0))
        return 0;

    UViewport *Viewport = Master->Client->Viewports(0);
    FLOAT ClipX = Viewport->SizeX;
    FLOAT ClipY = Viewport->SizeY;

    // A menu that waits for a raw key takes every key.
    if (__OnNeedRawKeyPress__Delegate.Object
        && !__OnNeedRawKeyPress__Delegate.Object->IsPendingKill()) {
        if (State == 3)
            delegateOnNeedRawKeyPress(iKey);
        return 1;
    }

    if (iKey == 0x10)
        ShiftPressed = State == 1;
    if (iKey == 0x12)
        AltPressed = State == 1;
    if (iKey == 0x11)
        CtrlPressed = State == 1;

    if (bModAuthor && CtrlPressed && AltPressed && iKey == 'D' && State == 1) {
        bDesignMode = !bDesignMode;
        MoveControl = 0;
    }
    if ((bModAuthor && CtrlPressed && AltPressed && iKey == 'B' && State == 1)
        || (bModAuthor && iKey == 0xd0 && State == 1))
        bDebugMode = !bDebugMode;

    if (bDesignMode) {
        if (CtrlPressed && iKey == 'H' && State == 3)
            bHighlightCurrent = !bHighlightCurrent;

        if (CtrlPressed && iKey == 1 && State == 1 && ActivePage) {
            UGUIComponent *OldControl = MoveControl;
            if (OldControl) {
                MoveControl = 0;
                OldControl->VirtualSlot41();
                if (MoveControl != OldControl)
                    MoveControl = 0;
            }
            if (!ActivePage->VirtualSlot41() || MoveControl == OldControl)
                MoveControl = 0;
            return 1;
        }

        if (MoveControl && CtrlPressed && State == 1) {
            if (iKey == 0x25) {
                eventMoveFocused(MoveControl, -1, 0, 0, 0, ClipX, ClipY);
                return 1;
            } else if (iKey == 0x27) {
                eventMoveFocused(MoveControl, 1, 0, 0, 0, ClipX, ClipY);
                return 1;
            } else if (iKey == 0x26) {
                eventMoveFocused(MoveControl, 0, -1, 0, 0, ClipX, ClipY);
                return 1;
            } else if (iKey == 0x28) {
                eventMoveFocused(MoveControl, 0, 1, 0, 0, ClipX, ClipY);
                return 1;
            } else if (iKey == 0x6b) {
                eventMoveFocused(MoveControl, 0, 0, 1, 0, ClipX, ClipY);
                return 1;
            } else if (iKey == 0x6d) {
                eventMoveFocused(MoveControl, 0, 0, -1, 0, ClipX, ClipY);
                return 1;
            } else if (iKey == 0x6a) {
                eventMoveFocused(MoveControl, 0, 0, 0, 1, ClipX, ClipY);
                return 1;
            } else if (iKey == 0x6f) {
                eventMoveFocused(MoveControl, 0, 0, 0, -1, ClipX, ClipY);
                return 1;
            } else if (iKey == 0xec && MoveControl->MenuOwner && MoveControl != ActivePage) {
                MoveControl = MoveControl->MenuOwner;
            }
        }

        if (CtrlPressed && iKey == 'C')
            appClipboardCopy(*FString::Printf(
                L"\t\tWinWidth=%f\n\t\tWinHeight=%f\n\t\tWinLeft=%f\n\t\tWinTop=%f\n",
                MoveControl->WinWidth, MoveControl->WinHeight, MoveControl->WinLeft,
                MoveControl->WinTop));
        if (CtrlPressed && iKey == 'T')
            appClipboardCopy(*FString::Printf(L"\t\tWinTop=%f\n", MoveControl->WinTop));
    }

    if (iKey == 0xe4 || iKey == 0xe5 || bForceMouseCheck) {
        bForceMouseCheck = 0;
        FLOAT DeltaX = 0.0f;
        FLOAT DeltaY = 0.0f;
        if (iKey == 0xe4) {
            DeltaX = appFloor(Delta);
            MouseX = (INT)(DeltaX * MenuMouseSens + MouseX);
            if (bDesignMode && MoveControl && CtrlPressed && AltPressed) {
                if (Delta > 0.0f)
                    eventMoveFocused(MoveControl, 1, 0, 0, 0, ClipX, ClipY);
                else
                    eventMoveFocused(MoveControl, -1, 0, 0, 0, ClipX, ClipY);
                return 1;
            }
        } else {
            DeltaY = appFloor(Delta);
            MouseY = (INT)(MouseY - DeltaY * MenuMouseSens);
            if (bDesignMode && MoveControl && CtrlPressed && AltPressed) {
                if (Delta * -1.0f > 0.0f)
                    eventMoveFocused(MoveControl, 0, 1, 0, 0, ClipX, ClipY);
                else
                    eventMoveFocused(MoveControl, 0, -1, 0, 0, ClipX, ClipY);
                return 1;
            }
        }
        MouseMove(DeltaX, DeltaY);
    }

    GGUIRepeatAction = State;
    if (iKey == 1) {
        if (State == 1) {
            MousePressed(0);
            return 1;
        } else if (State == 2) {
            if (!bIgnoreNextRelease) {
                MousePressed(1);
                return 1;
            }
        } else if (State == 3) {
            if (!bIgnoreNextRelease)
                MouseReleased();
            bIgnoreNextRelease = 0;
        }
        return 1;
    }

    if (iKey == RepeatKey && State != 1 && State != 2) {
        RepeatKey = 0;
        RepeatTime = 0.0f;
        RepeatDelta = 0.0f;
    } else if (iKey != RepeatKey && State == 1 && iKey != 0x10 && iKey != 0x11 && iKey != 0x12) {
        RepeatKey = iKey;
        RepeatDelta = Delta;
        RepeatTime = ButtonRepeatDelay * 3.0f;
    }

    if (ActivePage && ActivePage->NativeKeyEvent(iKey, State, Delta))
        return 1;
    for (INT i = MenuStack.Num() - 1; i >= 0; i--)
        if (MenuStack(i) != ActivePage && MenuStack(i)->NativeKeyEvent(iKey, State, Delta))
            return 1;
    return 1;
}

// Scaffolding for the link, not part of the unit: the controller's tick hands the last action
// back to the key handler by reference.
void RepeatLastKey(UGUIController *Controller)
{
    Controller->NativeKeyEvent(Controller->RepeatKey, GGUIRepeatAction, 1.0f);
}

// UGUIController::NativeKeyType
// Offers a typed character to the active page, then to the pages below it.
UBOOL UGUIController::NativeKeyType(BYTE &iKey, TCHAR Unicode)
{
    RepeatKey = 0;
    RepeatTime = 0.0f;
    RepeatDelta = 0.0f;
    if (!ActivePage)
        return 1;
    if (ActivePage->NativeKeyType(iKey, Unicode))
        return 1;
    for (INT i = MenuStack.Num() - 1; i >= 0; i--)
        if (MenuStack(i) != ActivePage && MenuStack(i)->NativeKeyType(iKey, Unicode))
            return 1;
    return 1;
}

// UGUIController::execPlaySound
void UGUIController::execPlaySound(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(USound, Sound);
    P_FINISH;
    if (Sound)
        PlaySound(Sound);
}

// UGUIController::MouseMove
// Finds the control under the mouse and tells the old and the new one that it moved.
void UGUIController::MouseMove(FLOAT XDelta, FLOAT YDelta)
{
    FLOAT Y = MouseY;
    FLOAT X = MouseX;
    UGUIComponent *NewControl = ActivePage ? ActivePage->UnderCursor(X, Y) : 0;

    if (ActiveControl) {
        if (ActiveControl->MenuState == 3 && ActiveControl->bCaptureMouse) {
            ActiveControl->MouseMove((INT)XDelta, (INT)YDelta);
            return;
        }
        if (ActiveControl && ActiveControl != NewControl && ActiveControl->MenuState == 1)
            ActiveControl->eventMenuStateChange(0);
        if (NewControl) {
            if (NewControl && NewControl->MenuState == 0) {
                NewControl->eventMenuStateChange(1);
                if (NewControl->bMouseOverSound && ActiveControl != NewControl)
                    PlaySound(MouseOverSound);
            }
        }
        ActiveControl = NewControl;
        if (ActivePage) {
            if (!NewControl)
                ActivePage->eventChangeHint(L"");
            else
                ActivePage->eventChangeHint(NewControl->Hint);
        }
        if (ActiveControl)
            ActiveControl->MouseHover();
    } else if (NewControl) {
        ActiveControl = NewControl;
        if (NewControl->MenuState == 0) {
            NewControl->eventMenuStateChange(1);
            if (ActiveControl->bMouseOverSound)
                PlaySound(MouseOverSound);
        }
        if (ActivePage) {
            if (!ActiveControl)
                ActivePage->eventChangeHint(L"");
            else
                ActivePage->eventChangeHint(ActiveControl->Hint);
        }
        if (ActiveControl)
            ActiveControl->MouseHover();
    }
}
