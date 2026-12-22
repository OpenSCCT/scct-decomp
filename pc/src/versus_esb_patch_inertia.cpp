// versus_esb_patch_inertia.cpp -- the soft body patch's particles lag behind when its owner moves
#include "versus_engine_math.h"

// The engine's vector transform is a block of x87 assembly that callers expand; retail also has
// one copy of it on its own (0x40ab0).
__forceinline void ASMTransformVector(const FCoords &Coords, const FVector &InVector,
                                      FVector &OutVector)
{
    __asm {
        mov esi, InVector
        mov edx, Coords
        mov edi, OutVector
        fld dword ptr [esi]
        fld dword ptr [esi + 4]
        fxch
        fld dword ptr [esi + 8]
        fxch
        fld st(0)
        fmul dword ptr [edx + 12]
        fld st(1)
        fmul dword ptr [edx + 24]
        fxch st(2)
        fmul dword ptr [edx + 36]
        fxch st(4)
        fld st(0)
        fmul dword ptr [edx + 16]
        fld st(1)
        fmul dword ptr [edx + 28]
        fxch st(2)
        fmul dword ptr [edx + 40]
        fxch
        faddp st(3), st(0)
        faddp st(5), st(0)
        faddp st(2), st(0)
        fxch st(2)
        fld st(0)
        fmul dword ptr [edx + 20]
        fld st(1)
        fmul dword ptr [edx + 32]
        fxch st(2)
        fmul dword ptr [edx + 44]
        fxch
        faddp st(4), st(0)
        faddp st(4), st(0)
        faddp st(1), st(0)
        fxch
        fstp dword ptr [edi]
        fstp dword ptr [edi + 4]
        fstp dword ptr [edi + 8]
    }
}

struct FESBParticle {            // 0x48 bytes
    BYTE bFixed : 1;             // +0x00
    FVector Location;            // +0x04
    FVector OldLocation;         // +0x10
    FVector Acceleration;        // +0x1c
    FVector ConstantForce;       // +0x28
    FVector Force;               // +0x34
    BYTE unk_40[8];
};

template<class T> class TArray {
public:
    T &operator()(INT Index) { return Data[Index]; }
    INT Num() const { return ArrayNum; }

    T *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class AActor {
public:
    BYTE unk_00[0x80];
    FVector Location;            // +0x80
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;           // +0xe0
};

class UESBPatch {
public:
    virtual void AddInertia();

    BYTE unk_04[0x54 - 4];
    AActor *Owner;                    // +0x54
    BYTE unk_58[0x70 - 0x58];
    TArray<FESBParticle> Particles;   // +0x70
    BYTE unk_7c[0x138 - 0x7c];
    FLOAT Inertia;                    // +0x138
    FVector OldOwnerLocation;         // +0x13c
    FRotator OldOwnerRotation;        // +0x148
};

// UESBPatch::AddInertia: a force that pulls each free particle back to where it was in the world
// before the owner moved.
void UESBPatch::AddInertia()
{
    for (INT i = 0; i < Particles.Num(); i++) {
        FESBParticle &Particle = Particles(i);
        if (!Particle.bFixed) {
            FCoords NewAxes = GMath.UnitCoords * Owner->Rotation;
            FVector NewLocation = Owner->Location + Particle.Location.TransformVectorBy(NewAxes);
            FCoords OldAxes = GMath.UnitCoords * OldOwnerRotation;
            FVector OldLocation = OldOwnerLocation + Particle.Location.TransformVectorBy(OldAxes);
            FCoords ToOwner = GMath.UnitCoords / Owner->Rotation;
            FVector Pull = (OldLocation - NewLocation) * Inertia;
            Particles(i).Force += Pull.TransformVectorBy(ToOwner);
        }
    }
}

// Scaffolding for the link, not part of the unit. FCoords::operator*(FRotator) is recorded on its
// own; its body is here so that the link gives the calls above the convention of the executable.
extern const FVector &GMath_Zero, &GMath_UnitX, &GMath_UnitY, &GMath_UnitZ;
struct FScaffoldCoords : public FCoords {
    FScaffoldCoords(const FCoords &Coords) : FCoords(Coords) {}
    FCoords &operator*=(const FCoords &Coords);
    FCoords &operator*=(const FRotator &Rot);
};
__declspec(noinline) FCoords &FScaffoldCoords::operator*=(const FRotator &Rot)
{
    FLOAT S, C;

    // Apply yaw rotation.
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, +S, 0.f), FVector(-S, +C, 0.f), GMath_UnitZ);

    // Apply pitch rotation.
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, 0.f, +S), GMath_UnitY, FVector(-S, 0.f, +C));

    // Apply roll rotation.
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.f, +C, -S), FVector(0.f, +S, +C));

    return *this;
}
__declspec(noinline) FCoords FCoords::operator*(const FRotator &Rot) const
{
    return FScaffoldCoords(*this) *= Rot;
}

void Escape(void *);
void *operator new(unsigned int Size, void *Where) { return Where; }
void Driver_Patch(void *Where)
{
    Escape(new (Where) UESBPatch);
}
