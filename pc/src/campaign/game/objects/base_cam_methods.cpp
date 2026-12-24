// base_cam_methods.cpp -- AEBaseCam: a camera on a wall
#include "../../level/level.h"
#include "../../object/class.h"
#include "base_cam.h"

// AEBaseCam::PostBeginPlay: overrides the function of AESensor. A camera that sees heat gets a cone
// that shows only in night vision.
void AEBaseCam::PostBeginPlay()
{
    AESensor::PostBeginPlay();

    if (SensorType != 1)
        return;
    IRCone = Cast<AEGameplayObject>(XLevel->SpawnActor(
        AEGameplayObject::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0)));
    IRCone->SetCollision(0);
    IRCone->SetStaticMesh(IRConeMesh);
    IRCone->SetDrawScale(IRConeScale);
    IRCone->bHidden = 1;
    IRCone->bJustVisibleNight = 1;
    AttachToBone(IRCone, HeadBone);
    IRCone->SetRelativeLocation(VisionOffset);
    IRCone->SetDrawScale(VisibilityMaxDistance * 0.02f);
    FLOAT Width = VisibilityConeAngle * 0.025f;
    IRCone->SetDrawScale3D(FVector(1.0f, Width, Width));
}
