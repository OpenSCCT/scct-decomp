// w4_item_0137.cpp -- Versus RVA 0x15a3b0 (UGUIPage::UpdateTimers)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../object/object.h"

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

class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    INT Num() const { return ArrayNum; }
    void Remove(INT Index, INT Count, INT ElementSize);
};

template<class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    void Remove(INT Index, INT Count = 1)
    {
        FArray::Remove(Index, Count, sizeof(T));
    }
};

class UGUI : public UObject {
public:
    BYTE unk_28[0x4];
};

class UGUIComponent : public UGUI {
public:
    BYTE     unk_2c[0x98];
    INT      TimerIndex;
    BITFIELD bTimerRepeat : 1;
    FLOAT    TimerCountdown;
    FLOAT    TimerInterval;
    BYTE     unk_d4[0xbc];

    void eventTimer()
    {
        if (IsProbing(NAME_Timer))
            ProcessEvent(FindFunctionChecked(NAME_Timer), 0);
    }
};

class UGUIMultiComponent : public UGUIComponent {
public:
    BYTE unk_190[0x10];
};

class UGUIPage : public UGUIMultiComponent {
public:
    BYTE                   unk_1a0[0x5c];
    TArray<UGUIComponent *> Timers;
    BYTE                   unk_208[0xd8];

    void UpdateTimers(FLOAT DeltaTime);
};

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
