// sky_scene_node.cpp -- the level as seen from the zone of the sky (Versus)

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "../core/containers.h"

class AActor {
public:
    BYTE unk_00[0x80];
    FVector Location;           // 0x80
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;          // 0xe0
};

class AZoneInfo : public AActor {};
class ALevelInfo : public AZoneInfo {};

struct FZoneProperties {
    AZoneInfo *ZoneActor;
    BYTE unk_04[0x10 - 0x04];
};

class UModel {
public:
    BYTE unk_00[0x114];
    TArray<FZoneProperties> Zones; // 0x114
};

class ULevel {
public:
    BYTE unk_00[0x2c];
    TArray<AActor *> Actors;    // 0x2c
    BYTE unk_38[0x13c - 0x38];
    UModel *Model;              // 0x13c

    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }
    AZoneInfo *GetZoneActor(INT Zone)
    {
        AZoneInfo *ZoneActor = Zone < Model->Zones.Num() ? Model->Zones(Zone).ZoneActor : 0;
        if (!ZoneActor)
            return GetLevelInfo();
        return ZoneActor;
    }
};

class FSceneNode {
public:
    virtual ~FSceneNode() {}

    BYTE unk_04[0x194 - 0x04];
    FVector ViewOrigin;         // 0x194
    BYTE unk_1a0[0x1bc - 0x1a0];
};

class FLevelSceneNode : public FSceneNode {
public:
    FLevelSceneNode(FLevelSceneNode *InParent, INT InViewZone, FMatrix LocalToParent); // 0x115530

    ULevel *Level;              // 0x1bc
    BYTE unk_1c0[0x1d4 - 0x1c0];
};

class FSkySceneNode : public FLevelSceneNode {
public:
    FSkySceneNode(FLevelSceneNode *InParent, INT InZone);
};

// 0x1178e0: FSkySceneNode constructor. The parent's view moved into the frame of the actor that
// holds the sky zone.
FSkySceneNode::FSkySceneNode(FLevelSceneNode *InParent, INT InZone)
    : FLevelSceneNode(InParent, InZone,
        FTranslationMatrix(-InParent->Level->GetZoneActor(InZone)->Location) *
        FInverseRotationMatrix(InParent->Level->GetZoneActor(InZone)->Rotation) *
        FTranslationMatrix(InParent->ViewOrigin))
{
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);
void Driver_1178e0(void *Mem, FLevelSceneNode *Parent, INT Zone)
{
    Escape(new(Mem) FSkySceneNode(Parent, Zone));
}

// The link reads the functions below as context. Other sources record them.

// FTranslationMatrix::FTranslationMatrix
__declspec(noinline) FTranslationMatrix::FTranslationMatrix(const FVector &Delta)
    : FMatrix(FPlane(1, 0, 0, 0), FPlane(0, 1, 0, 0), FPlane(0, 0, 1, 0),
              FPlane(Delta.X, Delta.Y, Delta.Z, 1))
{
}

// FInverseRotationMatrix::FInverseRotationMatrix
__declspec(noinline) FInverseRotationMatrix::FInverseRotationMatrix(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(-Rot.Yaw, &S, &C);
    FPlane W(GMath_Zero, 1.f);
    *(FMatrix *)this = FMatrix(FPlane(+C, +S, 0.f, 0.f), FPlane(-S, +C, 0.f, 0.f),
                               FPlane(GMath_UnitZ, 0.f), W);
    GMath.SinCos(-Rot.Pitch, &S, &C);
    *this *= FMatrix(FPlane(+C, 0.f, +S, 0.f), FPlane(GMath_UnitY, 0.f), FPlane(-S, 0.f, +C, 0.f), W);
    GMath.SinCos(-Rot.Roll, &S, &C);
    *this *= FMatrix(FPlane(GMath_UnitX, 0.f), FPlane(0.f, +C, -S, 0.f), FPlane(0.f, +S, +C, 0.f), W);
}
