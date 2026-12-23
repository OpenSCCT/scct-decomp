// tex_triggered_matrix.cpp -- texture animations that a trigger starts
//
// Member names and offsets come from the script class index.
#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "material.h"

template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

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
