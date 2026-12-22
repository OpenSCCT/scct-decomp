// versus_pawn_attaque_tick.cpp -- the glass effect of the spy pawn's stealth suit
#include "versus_sbase_items_helpers.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl cos(double);
extern "C" __declspec(dllimport) int __cdecl rand(void);
#pragma intrinsic(sqrt, cos)

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
inline FLOAT appCos(FLOAT Value) { return (FLOAT)cos(Value); }
inline INT appRand() { return rand(); }

inline INT Clamp(INT Value, INT Low, INT High)
{
    return Value < Low ? Low : Value < High ? Value : High;
}

// The square of the length of a vector.
inline FLOAT GetSizeSquared(const FVector &V)
{
    return V.X * V.X + V.Y * V.Y + V.Z * V.Z;
}

// TestAndSetEMFVisible
inline void ASBasePawn::eventTestAndSetEMFVisible()
{
    ProcessEvent(FindFunctionChecked(NAME_TestAndSetEMFVisible, 0), 0, 0);
}

// TickNative: moves the glass effect to its wanted value; a perturbation makes it flicker.
void ASPawnAttaque::execTickNative(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(DeltaTime);
    P_FINISH;

    if (Controller && Controller->RemoteRole != ROLE_AutonomousProxy && DesiredGlassEffect) {
        if (CurrentRainVolume || (appSqrt(GetSizeSquared(Velocity)) > 240.0f && Physics != PHYS_RootMotion)
            || bStickyShocking) {
            eventSetDesiredGlassValue(0, 1.0f);
            eventTestAndSetEMFVisible();
        }
    }

    if (GlassEffect > DesiredGlassEffect) {
        FLOAT Effect = (Level->TimeSeconds + 0.1) * SlopeGlassEffect + BGlassEffect;
        if (DesiredGlassEffect > Effect || Effect < 0.0f || Effect > 255.0f)
            GlassEffect = DesiredGlassEffect;
        else
            GlassEffect = (BYTE)Effect;
    } else if (GlassEffect < DesiredGlassEffect) {
        FLOAT Effect = (Level->TimeSeconds + 0.1) * SlopeGlassEffect + BGlassEffect;
        if (Effect < 0.0f || Effect > 255.0f)
            GlassEffect = DesiredGlassEffect;
        else
            GlassEffect = (BYTE)Effect;
    }

    if (Level->TimeSeconds - PerturbationStartTime < PerturbationDuration
        && appCos(PerturbationValue * Level->TimeSeconds) > 0.0f) {
        FLOAT Rate = 1.0f / PerturbationDuration;
        FLOAT Slope = Rate * -510.0f;
        FLOAT Origin = (PerturbationStartTime + PerturbationDuration) * (Rate * 510.0f);
        INT Range = Clamp((INT)(Slope * Level->TimeSeconds + Origin), 10, 510);
        FLOAT Noise = appRand() % Range - Range * 0.5;
        if (Noise > 0.0f) {
            Noise += GlassEffect;
            if (Noise > 255.0f)
                Noise = 254.0f;
        } else {
            Noise += GlassEffect;
            if (Noise < 0.0f)
                Noise = 1.0f;
        }
        GlassEffect = (BYTE)Noise;
        if (GlassEffect == DesiredGlassEffect)
            GlassEffect = 125;
    }
    Invalidate();
}
