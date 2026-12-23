// versus_esb_patch_inertia.cpp -- the soft body patch's particles lag behind when its owner moves
#include "versus_engine_math.h"

#include "versus_asm_transform_vector.h"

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

    // One turn at a time: about the Z axis, about the Y axis, then about the X axis.
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, S, 0.f), FVector(-S, C, 0.f), GMath_UnitZ);

    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, 0.f, S), GMath_UnitY, FVector(-S, 0.f, C));

    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.f, C, -S), FVector(0.f, S, C));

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
