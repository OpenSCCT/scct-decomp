// mouse_release.cpp -- what a click does to a control
#include "script_layout.h"
#include "../input/input_globals.h"
#include "component_on_click.h"

// When the mouse was last released over a control. The name is invented.

// UGUIComponent::MouseReleased
UBOOL UGUIComponent::MouseReleased()
{
    if (MenuState == 4)
        return 1;

    if (!bRequireReleaseClick && !PerformHitTest(Controller->MouseX, Controller->MouseY)) {
        UBOOL bFocused = MenuOwner && Cast<UGUIMultiComponent>(MenuOwner)
            && Cast<UGUIMultiComponent>(MenuOwner)->FocusedControl == this;
        if (bFocused)
            eventMenuStateChange(2);
        else
            eventMenuStateChange(0);
    } else {
        if (bNeverFocus)
            eventMenuStateChange(1);
        else
            eventSetFocus(0);

        if (!bRepeatClick) {
            Controller->PlayClickSound(OnClickSound);
            UBOOL bDoubleClick = __OnDblClick__Delegate.Object
                && !__OnDblClick__Delegate.Object->IsPendingKill()
                && appSeconds() < Controller->DblClickWindow + LastMouseReleaseTime
                && Controller->LastClickX == Controller->MouseX
                && Controller->LastClickY == Controller->MouseY;
            if (bDoubleClick) {
                delegateOnDblClick(this);
                Controller->LastClickX = -1;
                Controller->LastClickY = -1;
                LastMouseReleaseTime = 0.0;
            } else {
                delegateOnClick(this);
                Controller->LastClickX = Controller->MouseX;
                Controller->LastClickY = Controller->MouseY;
                LastMouseReleaseTime = appSeconds();
            }
        }
    }

    delegateOnMouseRelease(this);
    Controller->LookUnderCursor(0, 0);
    return 1;
}

// UGUIVertList::MouseReleased -- selects the item under the mouse
UBOOL UGUIVertList::MouseReleased()
{
    if (MenuState == 4)
        return 1;

    if (!bRequireReleaseClick && !PerformHitTest(Controller->MouseX, Controller->MouseY)) {
        UBOOL bFocused = MenuOwner && Cast<UGUIMultiComponent>(MenuOwner)
            && Cast<UGUIMultiComponent>(MenuOwner)->FocusedControl == this;
        if (bFocused)
            eventMenuStateChange(2);
        else
            eventMenuStateChange(0);
    } else {
        if (bNeverFocus)
            eventMenuStateChange(1);
        else
            eventSetFocus(0);

        if (!bRepeatClick) {
            Controller->PlayClickSound(OnClickSound);
            INT OldItem = (INT)floor((Controller->LastClickY - ClientBounds[1]) / ItemHeight) + Top;
            INT NewItem = (INT)floor((Controller->MouseY - ClientBounds[1]) / ItemHeight) + Top;
            if (OldItem >= ItemCount)
                OldItem = ItemCount - 1;
            if (OldItem < 0)
                OldItem = 0;
            if (NewItem >= ItemCount)
                NewItem = ItemCount - 1;
            if (NewItem < 0)
                NewItem = 0;

            if (bCanUnselect) {
                if (Index >= 0 && Index / 3 == NewItem / 3)
                    NewItem = -1;
                Index = NewItem;
                Controller->LastClickX = Controller->MouseX;
                Controller->LastClickY = Controller->MouseY;
                LastMouseReleaseTime = appSeconds();
                delegateOnChange(this);
            } else {
                UBOOL bDoubleClick =
                    appSeconds() - LastMouseReleaseTime < Controller->DblClickWindow
                    && NewItem == OldItem;
                if (bDoubleClick) {
                    delegateOnClick(this);
                    Controller->LastClickX = -1;
                    Controller->LastClickY = -1;
                    LastMouseReleaseTime = 0.0;
                } else {
                    Index = NewItem;
                    Controller->LastClickX = Controller->MouseX;
                    Controller->LastClickY = Controller->MouseY;
                    LastMouseReleaseTime = appSeconds();
                    delegateOnChange(this);
                }
            }
        }
    }

    delegateOnMouseRelease(this);
    Controller->LookUnderCursor(0, 0);
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_MouseRelease(UGUIVertList *List, UGUIComponent *Component)
{
    Escape(&LastMouseReleaseTime);
    List->UGUIVertList::MouseReleased();
    Component->UGUIComponent::MouseReleased();
}
