// w4_item_0137.cpp -- Versus RVA 0x15a3b0 (UGUIPage::UpdateTimers)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_remove.h"
#include "gui_core.h"

typedef unsigned __int64   QWORD;

struct FGuid;
class UFunction;

#pragma pack(push, 4)
struct FStateFrame {
    BYTE  unk_0[0x1c];
    QWORD ProbeMask;
};

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return (ProbeName.GetIndex() < NAME_ProbeFirst ||
            ProbeName.GetIndex() >= NAME_ProbeEnd ||
            !StateFrame ||
            (StateFrame->ProbeMask &
             ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst))) != 0);
}
#pragma pack(pop)

// UGUIComponent::eventTimer
inline void UGUIComponent::eventTimer()
{
    if (IsProbing(NAME_Timer))
        ProcessEvent(FindFunctionChecked(NAME_Timer), 0);
}

// UGUIPage::UpdateTimers (RVA 0x15a3b0)
void UGUIPage::UpdateTimers(FLOAT DeltaTime)
{
    INT Num = Timers.Num();
    for (INT i = 0; i < Num; i++) {
        UGUIComponent *Timer = Timers(i);
        Timer->TimerIndex = i;
        Timer->TimerCountdown -= DeltaTime;
        if (Timer->TimerCountdown <= 0.0 && Timer->TimerInterval > 0.0) {
            Timer->eventTimer();
            if (Timer->bTimerRepeat) {
                Timer->TimerCountdown += Timer->TimerInterval;
                if (Timer->TimerCountdown <= 0.0)
                    Timer->TimerCountdown = Timer->TimerInterval;
            } else {
                Timer->TimerInterval = 0.0f;
                Timer->TimerCountdown = 0.0f;
            }
        }
        if (Timer->TimerInterval <= 0.0) {
            Timer->TimerIndex = -1;
            Timers.Remove(i);
            i--;
            Num--;
        }
    }
}

// Scaffolding for the LTCG link, not part of the unit.
void Driver_15a3b0(UGUIPage *A, UGUIPage *B, FLOAT Dt)
{
    A->UpdateTimers(Dt);
    B->UpdateTimers(Dt);
}
