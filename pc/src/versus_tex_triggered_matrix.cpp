// versus_tex_triggered_matrix.cpp -- texture animations that a trigger starts
//
// Member names and offsets come from the script class index.
#include "versus_build.h"
#include "unreal_types.h"

template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

struct FMatrix { FLOAT M[4][4]; };

// Engine.Material: 0x4c bytes. The slots before the last are not named here.
class UMaterial {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent();
    virtual void ProcessDelegate();
    virtual void ProcessState();
    virtual void ProcessRemoteFunction();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize();
    virtual void VirtualSlot11();
    virtual void GotoState();
    virtual void GotoLabel();
    virtual void InitExecution();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void VirtualSlot17();
    virtual void ScriptConsoleExec();
    virtual void Register();
    virtual void LanguageChange();
    virtual void VirtualSlot21();
    virtual void CheckCircularReferences();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();

    BYTE unk_04[0x4c - 4];
};

// Engine.TexModifier: 0x58 bytes
class UTexModifier : public UMaterial {
public:
    virtual FMatrix *GetMatrix(FLOAT TimeSeconds);

    BYTE unk_4c[0x58 - 0x4c];
};

// Engine.TexPanner: 0xa8 bytes
class UTexPanner : public UTexModifier {
public:
    virtual FMatrix *GetMatrix(FLOAT TimeSeconds);

    INT PanDirection[3];
    FLOAT PanRate;
    FMatrix M;
};

// Engine.TexPannerTriggered: 0xb8 bytes
class UTexPannerTriggered : public UTexPanner {
public:
    virtual FMatrix *GetMatrix(FLOAT TimeSeconds);

    BYTE RetriggerAction;
    FLOAT StopAfterPeriod;
    FLOAT TriggeredTime;
    BITFIELD Reverse : 1;
    BITFIELD Triggered : 1;
};

// Engine.TexOscillator: 0xcc bytes
class UTexOscillator : public UTexModifier {
public:
    virtual FMatrix *GetMatrix(FLOAT TimeSeconds);

    FLOAT UOscillationRate;
    FLOAT VOscillationRate;
    BYTE unk_60[0x7c - 0x60];
    FMatrix M;
    BYTE unk_bc[0xcc - 0xbc];
};

// Engine.TexOscillatorTriggered: 0xdc bytes
class UTexOscillatorTriggered : public UTexOscillator {
public:
    virtual FMatrix *GetMatrix(FLOAT TimeSeconds);

    BYTE RetriggerAction;
    FLOAT StopAfterPeriod;
    FLOAT TriggeredTime;
    BITFIELD Reverse : 1;
    BITFIELD Triggered : 1;
};

// UTexPannerTriggered::GetMatrix
FMatrix *UTexPannerTriggered::GetMatrix(FLOAT TimeSeconds)
{
    FLOAT Time;
    if (TriggeredTime < 0.0f)
        Time = 0.0f;
    else {
        FLOAT Duration = StopAfterPeriod / PanRate;
        if (Reverse) {
            Time = Duration - (TimeSeconds - TriggeredTime);
            if (Time < 0.0f)
                Time = 0.0f;
        } else {
            Time = TimeSeconds - TriggeredTime;
            if (Time > Duration)
                Time = Duration;
        }
    }
    return UTexPanner::GetMatrix(Time);
}

// UTexOscillatorTriggered::GetMatrix
FMatrix *UTexOscillatorTriggered::GetMatrix(FLOAT TimeSeconds)
{
    FLOAT Time;
    if (TriggeredTime < 0.0f)
        Time = 0.0f;
    else {
        FLOAT Duration = StopAfterPeriod / Max(UOscillationRate, VOscillationRate);
        if (Reverse) {
            Time = Duration - (TimeSeconds - TriggeredTime);
            if (Time < 0.0f)
                Time = 0.0f;
        } else {
            Time = TimeSeconds - TriggeredTime;
            if (Time > Duration)
                Time = Duration;
        }
    }
    return UTexOscillator::GetMatrix(Time);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int Size, void *Where) { return Where; }
void Driver_TriggeredTextures(void *Where)
{
    Escape(new (Where) UTexPannerTriggered);
    Escape(new (Where) UTexOscillatorTriggered);
}
