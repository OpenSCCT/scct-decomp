// w4_item_0136.cpp -- UGUIMultiComponent input, hit-test, and invalidation methods (Versus)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "gui_core.h"

struct FGuid;
struct FStateFrame;
class UClass;
class UFunction;

enum EMenuState {
    MSAT_Blurry   = 0,
    MSAT_Watched  = 1,
    MSAT_Focused  = 2,
    MSAT_Pressed  = 3,
    MSAT_Disabled = 4
};

// UGUIMultiComponent::NativeKeyEvent (RVA 0x159b70)
UBOOL UGUIMultiComponent::NativeKeyEvent(BYTE &iKey, BYTE &State, FLOAT Delta)
{
    if (FocusedControl && FocusedControl->NativeKeyEvent(iKey, State, Delta))
        return 1;

    if (MenuState != MSAT_Disabled)
        return UGUIComponent::NativeKeyEvent(iKey, State, Delta);

    return 0;
}

// UGUIMultiComponent::NativeKeyType (RVA 0x159bd0)
UBOOL UGUIMultiComponent::NativeKeyType(BYTE &iKey, TCHAR Unicode)
{
    if (FocusedControl && FocusedControl->NativeKeyType(iKey, Unicode))
        return 1;

    if (MenuState != MSAT_Focused)
        return UGUIComponent::NativeKeyType(iKey, Unicode);

    return 0;
}

// UGUIComponent::UnderCursor (inlined into UGUIMultiComponent::UnderCursor)
UGUIComponent *UGUIComponent::UnderCursor(FLOAT MouseX, FLOAT MouseY)
{
    if (bVisible && MenuState != MSAT_Disabled && PerformHitTest((INT)MouseX, (INT)MouseY))
        return this;

    return 0;
}

// UGUIMultiComponent::UnderCursor (RVA 0x159c20)
UGUIComponent *UGUIMultiComponent::UnderCursor(FLOAT MouseX, FLOAT MouseY)
{
    UGUIComponent *t;

    if (FocusedControl) {
        t = FocusedControl->UnderCursor(MouseX, MouseY);
        if (t)
            return t;
    }

    for (INT i = Controls.Num(); i > 0; i--) {
        if (Controls(i - 1)->bVisible && Controls(i - 1)->MenuState != MSAT_Disabled) {
            t = Controls(i - 1)->UnderCursor(MouseX, MouseY);
            if (t)
                return t;
        }
    }

    return UGUIComponent::UnderCursor(MouseX, MouseY);
}

// UGUIMultiComponent::NativeInvalidate (RVA 0x159cc0)
void UGUIMultiComponent::NativeInvalidate()
{
    delegateOnInvalidate();
    if (FocusedControl)
        FocusedControl->NativeInvalidate();
}

// UGUIMultiComponent::SpecialHit (RVA 0x159d00)
UBOOL UGUIMultiComponent::SpecialHit()
{
    if (UGUIComponent::SpecialHit())
        return 1;

    for (INT i = 0; i < Controls.Num(); i++) {
        if (Controls(i) && Controls(i)->SpecialHit())
            return 1;
    }

    return 0;
}
