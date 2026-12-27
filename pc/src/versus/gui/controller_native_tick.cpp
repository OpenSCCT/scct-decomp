/* w4_item_0115.cpp -- UGUIController::NativeTick and UGUIController::NativePreRender */

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../engine/engine_globals.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_remove.h"
#include "../core/qword.h"
#include "../actor/info.h"
#include "../actor/controller.h"
#include "../engine/player.h"
#include "../script/frame.h"

struct FGuid;

class UCanvas;
class UClass;
class UFunction;

class UViewport : public UObject {
public:
    BYTE unk_28[0x08];
    APlayerController *Actor;
    BYTE unk_34[0x04];
    UBOOL bWindowsMouseAvailable:1;
    UBOOL bShowWindowsMouse:1;
    FLOAT WindowsMouseX;
    FLOAT WindowsMouseY;
};

class UClient : public UObject {
public:
    BYTE unk_28[0x04];
    TArray<UViewport *> Viewports;
};

#include "controller_types.h"
#include "gui_core.h"

/* Originally a static local/file BYTE initialized to IST_Hold (2). */

/* UGUIController::NativeTick */
void UGUIController::NativeTick(FLOAT DeltaTime)
{
    if (!ViewportOwner || !ViewportOwner->Actor || !ViewportOwner->Actor->Level)
        return;

    DeltaTime /= ViewportOwner->Actor->Level->TimeDilation;

    if (RepeatKey) {
        RepeatTime -= DeltaTime;
        if (RepeatTime <= 0.0f) {
            NativeKeyEvent(RepeatKey, GGUIRepeatAction, RepeatDelta);
            RepeatTime = ButtonRepeatDelay;
        }
    }

    CursorFade += (CursorStep * DeltaTime) * 255.0f;
    if (CursorFade <= 0.0) {
        CursorFade = 0.0f;
        CursorStep = 1;
    } else if (CursorFade >= 255.0) {
        CursorFade = 255.0f;
        CursorStep = -1;
    }

    FastCursorFade += (FastCursorStep * DeltaTime) * 8192.0f;
    if (FastCursorFade <= 0.0) {
        FastCursorFade = 0.0f;
        FastCursorStep = 1;
    } else if (FastCursorFade >= 255.0) {
        FastCursorFade = 255.0f;
        FastCursorStep = -1;
    }

    if (ActivePage)
        ActivePage->UpdateTimers(DeltaTime);
    if (ActivePage)
        ActivePage->ProcessState(DeltaTime);
    if (ActivePage)
        ActivePage->eventOnTick(DeltaTime);
}

/* UGUIController::NativePreRender */
void UGUIController::NativePreRender(UCanvas *Canvas)
{
    if (!Canvas || !Master || !Master->Client || !Master->Client->Viewports.Num()
        || !Master->Client->Viewports(0))
        return;

    if (Master->Client->Viewports(0)->bWindowsMouseAvailable) {
        LastMouseX = MouseX;
        LastMouseY = MouseY;
        MouseX = (INT)Master->Client->Viewports(0)->WindowsMouseX;
        MouseY = (INT)Master->Client->Viewports(0)->WindowsMouseY;
        Master->Client->Viewports(0)->bShowWindowsMouse = 1;
    } else {
        Master->Client->Viewports(0)->bShowWindowsMouse = 0;
    }

    if (ActivePage) {
        if (ActivePage->ParentPage)
            ActivePage->ParentPage->PreDraw(Canvas);
        ActivePage->PreDraw(Canvas);
    }
}

/* Callees compiled in the same LTCG link so the linker assigns their retail
 * custom calling conventions (this in EAX for UpdateTimers, ESI for eventOnTick). */
void UGUIPage::UpdateTimers(FLOAT DeltaTime)
{
    INT Count = Timers.Num();
    for (INT i = 0; i < Count; i++) {
        UGUIComponent *Comp = Timers(i);
        Comp->TimerIndex = i;
        Comp->TimerCountdown -= DeltaTime;
        if (Comp->TimerCountdown <= 0.0 && Comp->TimerInterval > 0.0) {
            Comp->eventTimer();
            if (Comp->bTimerRepeat) {
                Comp->TimerCountdown += Comp->TimerInterval;
                if (Comp->TimerCountdown <= 0.0)
                    Comp->TimerCountdown = Comp->TimerInterval;
            } else {
                Comp->TimerCountdown = 0.0f;
                Comp->TimerInterval = 0.0f;
            }
        }
        if (Comp->TimerInterval <= 0.0) {
            Comp->TimerIndex = -1;
            Timers.Remove(i);
            i--;
            Count--;
        }
    }
}

void UGUIPage::eventOnTick(FLOAT DeltaTime)
{
    struct { FLOAT DeltaTime; } Parms;
    Parms.DeltaTime = DeltaTime;
    if (!StateFrame || (StateFrame->ProbeMask & ((QWORD)1 << 36)))
        ProcessEvent(FindFunctionChecked(FName(NAME_Tick)), &Parms);
}
