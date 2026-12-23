// w4_item_0131.cpp -- UGUIComponent::PerformInBounds (Versus RVA 0x158f70)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../object/object.h"
#include "gui_core.h"

struct FGuid;
struct FStateFrame;
class UClass;

#define DELEGATE_IS_SET(del) \
    (__##del##__Delegate.Object != 0 && !__##del##__Delegate.Object->IsPendingKill())

// MenuState values (standard UE2 eMenuState convention)
enum eMenuState {
    MSAT_Blurry   = 0,
    MSAT_Watched  = 1,
    MSAT_Focused  = 2,
    MSAT_Pressed  = 3,
    MSAT_Disabled = 4
};

// GUI.GUIComponent (0x190 bytes, 44 virtual functions).
// Method and field names below follow standard UE2 GUI conventions where no symbol
// table names them directly.

// UGUIComponent::PerformInBounds (vtable slot 24, RVA 0x158f70)
UBOOL UGUIComponent::PerformHitTest(INT MouseX, INT MouseY)
{
    if (!bVisible || !bAcceptsInput || MenuState == MSAT_Disabled)
        return 0;

    if (DELEGATE_IS_SET(OnHitTest))
        delegateOnHitTest((FLOAT)MouseX, (FLOAT)MouseY);

    if (MouseX >= Bounds[0] && MouseX <= Bounds[2] &&
        MouseY >= Bounds[1] && MouseY <= Bounds[3])
        return 1;

    return 0;
}
