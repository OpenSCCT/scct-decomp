// versus_fade_color.cpp -- the colour that fades between two others
//
// Member names and offsets come from the script class index.
#include "versus_build.h"
#include "unreal_types.h"

extern "C" __declspec(dllimport) double floor(double);
extern "C" double cos(double);
#pragma intrinsic(cos)

#define PI 3.1415926535897932f

inline INT appTrunc(FLOAT F) { return (INT)F; }
inline INT appFloor(FLOAT F) { return appTrunc((FLOAT)floor(F)); }
inline FLOAT appCos(FLOAT Value) { return (FLOAT)cos(Value); }

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor operator+(FColor C) const;
    FColor Brighten(FLOAT Amount) const;
};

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

// Engine.ConstantMaterial
class UConstantMaterial : public UMaterial {
public:
    virtual FColor GetColor(FLOAT TimeSeconds);
};

enum EColorFadeType {
    FC_Linear,
    FC_Sinusoidal
};

// Engine.FadeColor: 0x60 bytes
class UFadeColor : public UConstantMaterial {
public:
    virtual FColor GetColor(FLOAT TimeSeconds);

    FColor Color1;
    FColor Color2;
    FLOAT FadePeriod;
    FLOAT FadePhase;
    BYTE ColorFadeType;
};

// UFadeColor::GetColor
FColor UFadeColor::GetColor(FLOAT TimeSeconds)
{
    FLOAT Alpha = (TimeSeconds + FadePhase) / FadePeriod;
    FColor Color;
    if (ColorFadeType == FC_Sinusoidal) {
        Alpha = 0.5f * (appCos(0.5f * PI * Alpha) + 1.0f);
        Color = Color1.Brighten(Alpha) + Color2.Brighten(1.0f - Alpha);
        return Color;
    } else if (ColorFadeType == FC_Linear) {
        INT Period = appFloor(Alpha);
        if (Period % 2)
            Alpha = Alpha - Period;
        else
            Alpha = 1.0f - (Alpha - Period);
        Color = Color1.Brighten(Alpha) + Color2.Brighten(1.0f - Alpha);
        return Color;
    } else {
        return Color1;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int Size, void *Where) { return Where; }
void Driver_FadeColor(void *Where)
{
    Escape(new (Where) UFadeColor);
}
