// w4_item_0135.cpp -- UGUIComponent mouse hit/hover and timer methods (Versus 0x159800-0x1599dd)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_add_item.h"
#include "gui_core.h"

#define RESULT_DECL void *const Result

struct FGuid;
struct FFrame;
struct FStateFrame;
class UClass;
class UProperty;
class UStruct;

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];

struct FFrame : public FOutputDevice {
    UStruct *Node;
    UObject *Object;
    BYTE    *Code;
    BYTE    *Locals;

    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

#define P_GET_UBOOL(Var) DWORD Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_UBOOL_OPTX(Var, Def) DWORD Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

enum eMenuState {
    MSAT_Blurry   = 0,
    MSAT_Watched  = 1,
    MSAT_Focused  = 2,
    MSAT_Pressed  = 3,
    MSAT_Disabled = 4
};

// UGUIComponent::MouseHover (RVA 0x159800, vtable slot 41; exact method name open)
UBOOL UGUIComponent::SpecialHit()
{
    if (bVisible && Controller && this != Controller->ActivePage) {
        FLOAT X = (FLOAT)Controller->MouseX;
        if (X >= Bounds[0] && X <= Bounds[2]) {
            FLOAT Y = (FLOAT)Controller->MouseY;
            if (Y >= Bounds[1] && Y <= Bounds[3]) {
                if (Controller->MoveControl == this) {
                    Controller->MoveControl = 0;
                    return 0;
                }
                if (Controller->MoveControl == 0) {
                    Controller->MoveControl = this;
                    return 1;
                }
            }
        }
    }
    return 0;
}

// UGUIComponent::UnderCursor (RVA 0x159890, vtable slot 32)
UGUIComponent *UGUIComponent::UnderCursor(FLOAT MouseX, FLOAT MouseY)
{
    if (bVisible && MenuState != MSAT_Disabled) {
        if (PerformHitTest((INT)MouseX, (INT)MouseY)) {
            return this;
        }
    }
    return 0;
}

// UGUIComponent::Timer (RVA 0x1598d0, vtable slot 42)
void UGUIComponent::NativeInvalidate()
{
    ProcessDelegate(NAME_OnInvalidate, &__OnInvalidate__Delegate, 0);
}

// UGUIComponent::execSetTimer (RVA 0x1598f0)
void UGUIComponent::execSetTimer(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(Interval);
    P_GET_UBOOL_OPTX(bRepeat, 0);
    P_FINISH;

    UGUIComponent *Owner = this;
    while (Owner->MenuOwner) {
        Owner = Owner->MenuOwner;
    }

    if (TimerIndex < 0 && Interval > 0.0f) {
        TimerIndex = ((UGUIPage *)Owner)->Timers.AddItem(this);
    }

    TimerInterval = Interval;
    TimerCountdown = Interval;
    bTimerRepeat = 0;
    if (Interval > 0.0f) {
        bTimerRepeat = bRepeat;
    }
}
