// Work item 0323: AActor vtable slots 58 and 35, AMover slot 35.
// Field names are neutral (offsets) where UE2 evidence is not conclusive.

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "actor_state_record.h"
#include "mover.h"

class ULevel
{
public:
    BYTE  unk_0[0x3a48];
    void *Obj3A48;
};

void __stdcall FUN_10a19a20(void *Obj, AActor *Actor);



// RVA 0x8f010, AActor vtable slot 58
FLOAT AActor::GetAmbientVolume(FLOAT Volume)
{
    return (FLOAT)SoundVolume * Volume * (1.f / 255.f);
}

// RVA 0x8f030, AActor vtable slot 35
void AActor::PreNetReceive(FActorStateRecord *Out)
{
    Out->Location = Location;
    Out->Rotation = Rotation;
    Out->RelativeLocation = RelativeLocation;
    Out->RelativeRotation = RelativeRotation;
    Out->Base = Base;
    Out->bCollideActors = bCollideActors;
    Out->SimAnim = SimAnim;
    Out->DrawScale = DrawScale;
    Out->DrawScale3D = DrawScale3D;
    Out->DrawType = DrawType;
    Out->RepSkin = RepSkin;
    Out->StaticMesh = StaticMesh;
    if (bCollideActors)
        FUN_10a19a20(XLevel->Obj3A48, this);
}

// RVA 0x8f160, AMover vtable slot 35
void AMover::PreNetReceive(FActorStateRecord *Out)
{
    Out->SimInterpolate = SimInterpolate;
    AActor::PreNetReceive(Out);
}
