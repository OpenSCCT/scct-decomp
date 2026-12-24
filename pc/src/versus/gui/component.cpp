// Work item 0134: Versus RVA 0x159320-0x159794 (UGUIComponent input methods).

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../input/input_keys.h"
#include "../sound/audio_subsystem.h"
#include "../math/core_math.h"
#include "gui_core.h"
#include "component_on_click.h"

enum EMenuState
{
    MSAT_Blurry   = 0,
    MSAT_Watched  = 1,
    MSAT_Focused  = 2,
    MSAT_Pressed  = 3,
    MSAT_Disabled = 4,
};

class UClass;
class UFunction;
class USound;

class UClass
{
public:
    BYTE unk_00[0x28];
    UClass *SuperField;
};

extern DOUBLE __cdecl appSeconds();
extern DOUBLE MouseReleased_LastClickTime; // static DOUBLE inside MouseReleased (0x10c91238)

class UEngine
{
public:
    BYTE unk_00[0x34];
    UAudioSubsystem *Audio; // +0x34
};

class ULevel
{
public:
    BYTE unk_00[0xf0];
    UEngine *Engine; // +0xf0
};

class APlayerController
{
public:
    BYTE unk_00[0x1a4];
    ULevel *XLevel; // +0x1a4
};

class UPlayer
{
public:
    BYTE unk_00[0x30];
    APlayerController *Actor; // +0x30
};

void UGUIController::PlayInterfaceSound(USound *Sound)
{
    if (ViewportOwner->Actor &&
        ViewportOwner->Actor->XLevel &&
        ViewportOwner->Actor->XLevel->Engine &&
        ViewportOwner->Actor->XLevel->Engine->Audio)
    {
        ViewportOwner->Actor->XLevel->Engine->Audio->PlaySound(
            0, 0, Sound, GMath_Zero, 1.0f, 4096.0f, 1.0f, 0x10, 0.0f, 0.0f, -1);
    }
}

__declspec(noinline) void UGUIController::PlayClickSound(BYTE SoundNum)
{
    USound *Sound;
    switch (SoundNum)
    {
    case 1: Sound = ClickSound; break;
    case 2: Sound = EditSound; break;
    case 3: Sound = UpSound; break;
    case 4: Sound = DownSound; break;
    default: return;
    }
    if (Sound)
        PlayInterfaceSound(Sound);
}

template <class T>
T *Cast(UObject *Src)
{
    if (Src)
    {
        for (UClass *TempClass = Src->Class; TempClass; TempClass = TempClass->SuperField)
        {
            if (TempClass == T::StaticClass())
                return (T *)Src;
        }
    }
    return 0;
}

// RVA 0x159320: UGUIComponent::MousePressed
UBOOL UGUIComponent::MousePressed(UBOOL IsRepeat)
{
    eventSetFocus(0);
    eventMenuStateChange(MSAT_Pressed);
    delegateOnMousePressed(this, IsRepeat);
    if (bRepeatClick)
    {
        Controller->PlayClickSound(OnClickSound);
        delegateOnClick(this);
    }
    return 1;
}

// RVA 0x1593f0: UGUIComponent::MouseReleased
UBOOL UGUIComponent::MouseReleased()
{
    if (MenuState == MSAT_Disabled)
        return 1;

    if (!bRequireReleaseClick && !PerformHitTest(Controller->MouseX, Controller->MouseY))
    {
        if (MenuOwner && Cast<UGUIPage>(MenuOwner) && Cast<UGUIPage>(MenuOwner)->FocusedControl == this)
            eventMenuStateChange(MSAT_Focused);
        else
            eventMenuStateChange(MSAT_Blurry);
    }
    else
    {
        if (bNeverFocus)
            eventMenuStateChange(MSAT_Watched);
        else
            eventSetFocus(0);

        if (!bRepeatClick)
        {
            Controller->PlayClickSound(OnClickSound);

            if (__OnDblClick__Delegate.Object && !__OnDblClick__Delegate.Object->IsPendingKill() &&
                appSeconds() < Controller->DblClickWindow + MouseReleased_LastClickTime &&
                Controller->LastClickX == Controller->MouseX &&
                Controller->LastClickY == Controller->MouseY)
            {
                delegateOnDblClick(this);
                Controller->LastClickX = -1;
                Controller->LastClickY = -1;
                MouseReleased_LastClickTime = 0.0;
            }
            else
            {
                delegateOnClick(this);
                Controller->LastClickX = Controller->MouseX;
                Controller->LastClickY = Controller->MouseY;
                MouseReleased_LastClickTime = appSeconds();
            }
        }
    }

    delegateOnMouseRelease(this);
    Controller->LookUnderCursor(0, 0);
    return 1;
}

// RVA 0x1595b0: UGUIComponent::MouseMove
UBOOL UGUIComponent::MouseMove(INT Xdelta, INT Ydelta)
{
    if (MenuState == MSAT_Pressed && bCaptureMouse)
        return delegateOnCapturedMouseMove((FLOAT)Xdelta, (FLOAT)Ydelta);
    return 0;
}

// RVA 0x1595e0: UGUIComponent::NativeKeyEvent
UBOOL UGUIComponent::NativeKeyEvent(BYTE &iKey, BYTE &State, FLOAT Delta)
{
    if (SelTop == 0.f)
        SelTop = ActualTop();
    if (SelHeight == 0.f)
        SelHeight = ActualHeight();
    if (SelWidth == 0.f)
        SelWidth = ActualWidth();
    if (SelLeft == 0.f)
        SelLeft = ActualLeft();

    if (iKey == IK_Tab && Controller->CtrlPressed && (State == IST_Press || State == IST_Hold))
    {
        if (Controller->ShiftPressed)
        {
            if (eventPrevPage())
                return 1;
        }
        else
        {
            if (eventNextPage())
                return 1;
        }
    }

    return delegateOnKeyEvent(iKey, State, Delta);
}

// RVA 0x1596c0: UGUIComponent::NativeKeyType
UBOOL UGUIComponent::NativeKeyType(BYTE &iKey, TCHAR Unicode)
{
    if (iKey == IK_Tab && !bCaptureTabs)
    {
        if (Controller->ShiftPressed)
        {
            eventPrevControl(0);
            return 1;
        }
        else
        {
            if (!IsA(UGUIMultiComponent::StaticClass()))
                eventNextControl(0);
            return 1;
        }
    }

    return delegateOnKeyType(iKey, FString::Printf(L"%c", Unicode));
}

// UGUIComponent::delegateOnHitTest
void UGUIComponent::delegateOnHitTest(FLOAT MouseX, FLOAT MouseY)
{
    FGUIComponent_OnHitTest_Parms Parms;
    Parms.MouseX = MouseX;
    Parms.MouseY = MouseY;
    ProcessDelegate(NAME_OnHitTest, &__OnHitTest__Delegate, &Parms, 0);
}

// UGUIComponent::delegateOnCapturedMouseMove
BITFIELD UGUIComponent::delegateOnCapturedMouseMove(FLOAT DeltaX, FLOAT DeltaY)
{
    FGUIComponent_OnCapturedMouseMove_Parms Parms;
    Parms.ReturnValue = 0;
    Parms.DeltaX = DeltaX;
    Parms.DeltaY = DeltaY;
    ProcessDelegate(NAME_OnCapturedMouseMove, &__OnCapturedMouseMove__Delegate, &Parms, 0);
    return Parms.ReturnValue;
}

// UGUIComponent::delegateOnKeyEvent
__declspec(noinline) BITFIELD UGUIComponent::delegateOnKeyEvent(BYTE &Key, BYTE &State, FLOAT Delta)
{
    FGUIComponent_OnKeyEvent_Parms Parms;
    Parms.Key = Key;
    Parms.State = State;
    Parms.Delta = Delta;
    Parms.ReturnValue = 0;
    ProcessDelegate(NAME_OnKeyEvent, &__OnKeyEvent__Delegate, &Parms, 0);
    Key = Parms.Key;
    State = Parms.State;
    return Parms.ReturnValue;
}

// Scaffolding for the LTCG link, not part of the unit.
void Escape(void *);

void Driver_0134(UGUIComponent *C, UBOOL IsRepeat, INT X, INT Y, BYTE &Key, BYTE &State, FLOAT Delta, TCHAR Unicode)
{
    Escape(&MouseReleased_LastClickTime);
    Escape(&UGUIMultiComponent::PrivateStaticClass);
    Escape(&UGUIPage::PrivateStaticClass);
    Escape((void *)L"%c");
    C->UGUIComponent::MousePressed(IsRepeat);
    C->UGUIComponent::MouseReleased();
    C->UGUIComponent::MouseMove(X, Y);
    C->UGUIComponent::NativeKeyEvent(Key, State, Delta);
    C->UGUIComponent::NativeKeyType(Key, Unicode);
}
