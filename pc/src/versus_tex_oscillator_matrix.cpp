// versus_tex_oscillator_matrix.cpp -- UTexOscillator's texture matrix
#include "versus_build.h"
#include "versus_unreal_object.h"

#define PI 3.1415926535897932f

extern "C" __declspec(dllimport) double floor(double);
extern "C" double sin(double);
#pragma intrinsic(sin)

inline INT appTrunc(FLOAT F) { return (INT)F; }
// FAKEMATCH: the original calls one appFloor everywhere, and the compiler expands every call but
// the two that follow a random number. Here those two use the declaration, the others the copy.
INT appFloor(FLOAT F);
inline INT appFloorInline(FLOAT F) { return appTrunc((FLOAT)floor(F)); }
inline FLOAT appFractional(FLOAT Value) { return Value - appFloorInline(Value); }
inline FLOAT appSin(FLOAT Value) { return (FLOAT)sin(Value); }
FLOAT appFrand();

struct FPlane {
    FLOAT X, Y, Z, W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW)
    {
        X = InX;
        Y = InY;
        Z = InZ;
        W = InW;
    }
};

struct FMatrix {
    union {
        struct { FPlane XPlane, YPlane, ZPlane, WPlane; };
        FLOAT M[4][4];
    };

    FMatrix() {}
    FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW);
    FMatrix operator*(const FMatrix &Other) const;
};
extern FMatrix GIdentityMatrix;

// The next two are recorded on their own. Their bodies are here so that the link gives the calls
// below the register conventions of the executable.
__declspec(noinline) FMatrix::FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ,
                                      const FPlane &InW)
    : XPlane(InX), YPlane(InY), ZPlane(InZ), WPlane(InW)
{
}
__declspec(noinline)
#include "versus_matrix_product.inl"

// Engine.Material and Engine.Modifier: 0x58 bytes
class UTexModifier : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void PreSetMaterial(FLOAT TimeSeconds);
    virtual INT MaterialUSize();
    virtual INT MaterialVSize();
    virtual UBOOL RequiresSorting();
    virtual void VirtualSlot29();
    virtual BYTE RequiredUVStreams();
    virtual void VirtualSlot31();
    virtual UBOOL VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual FMatrix *GetMatrix(FLOAT TimeSeconds);

    BYTE unk_28[0x58 - 0x28];
};

enum ETexOscillationType {
    OT_Pan,
    OT_Stretch,
    OT_StretchRepeat,
    OT_Jitter
};

// Engine.TexOscillator: 0xcc bytes
class UTexOscillator : public UTexModifier {
public:
    virtual FMatrix *GetMatrix(FLOAT TimeSeconds);

    FLOAT UOscillationRate;         // +0x58
    FLOAT VOscillationRate;
    FLOAT UOscillationPhase;
    FLOAT VOscillationPhase;
    FLOAT UOscillationAmplitude;
    FLOAT VOscillationAmplitude;
    BYTE UOscillationType;          // +0x70
    BYTE VOscillationType;
    FLOAT UOffset;
    FLOAT VOffset;
    FMatrix M;                      // +0x7c
    FLOAT LastSu;
    FLOAT LastSv;
    FLOAT CurrentUJitter;
    FLOAT CurrentVJitter;
};

// UTexOscillator::GetMatrix
FMatrix *UTexOscillator::GetMatrix(FLOAT TimeSeconds)
{
    FLOAT Su = TimeSeconds * UOscillationRate;
    FLOAT Sv = TimeSeconds * VOscillationRate;
    M = GIdentityMatrix;

    switch (UOscillationType) {
    case OT_Jitter:
        if (LastSu < 1.0f || LastSu > Su + 1.0f)
            LastSu = appFloorInline(Su) + UOscillationPhase;
        if (Su - LastSu > 1.0f) {
            CurrentUJitter = appFrand() * UOscillationAmplitude;
            LastSu = appFloor(Su) + UOscillationPhase;
        }
        M.M[2][0] = CurrentUJitter;
        break;
    case OT_Pan:
        M.M[2][0] = UOscillationAmplitude
            * appSin(2.f * PI * (appFractional(Su) + UOscillationPhase));
        break;
    case OT_Stretch:
        M.M[0][0] = 1.0f + UOscillationAmplitude
            * appSin(2.f * PI * (appFractional(Su) + UOscillationPhase));
        break;
    case OT_StretchRepeat:
        M.M[0][0] = 1.0f + UOscillationAmplitude
            * appSin(0.5f * PI * appFractional(Su) + 2.f * PI * UOscillationPhase);
        break;
    }

    switch (VOscillationType) {
    case OT_Jitter:
        // BUG: compares with the U value, LastSu, where V keeps its own.
        if (LastSv < 1.0f || LastSu > Sv + 1.0f)
            LastSv = appFloorInline(Sv) + VOscillationPhase;
        if (Sv - LastSv > 1.0f) {
            CurrentVJitter = appFrand() * VOscillationAmplitude;
            LastSv = appFloor(Sv) + VOscillationPhase;
        }
        M.M[2][1] = CurrentVJitter;
        break;
    case OT_Pan:
        M.M[2][1] = VOscillationAmplitude
            * appSin(2.f * PI * (appFractional(Sv) + VOscillationPhase));
        break;
    case OT_Stretch:
        M.M[1][1] = 1.0f + VOscillationAmplitude
            * appSin(2.f * PI * (appFractional(Sv) + VOscillationPhase));
        break;
    case OT_StretchRepeat:
        M.M[1][1] = 1.0f + VOscillationAmplitude
            * appSin(0.5f * PI * appFractional(Sv) + 2.f * PI * VOscillationPhase);
        break;
    }

    if (UOffset != 0.0f || VOffset != 0.0f) {
        FLOAT du = UOffset / MaterialUSize();
        FLOAT dv = VOffset / MaterialVSize();
        M = FMatrix(FPlane(1, 0, 0, 0), FPlane(0, 1, 0, 0), FPlane(-du, -dv, 1, 0),
                    FPlane(0, 0, 0, 1))
            * M
            * FMatrix(FPlane(1, 0, 0, 0), FPlane(0, 1, 0, 0), FPlane(du, dv, 1, 0),
                      FPlane(0, 0, 0, 1));
    }
    return &M;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int Size, void *Where) { return Where; }
void Driver_TexOscillator(void *Where)
{
    Escape(new (Where) UTexOscillator);
}
