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

// AEBaseCam::PostScriptDestroyed: overrides the virtual function in slot 61. The cone goes with the
// camera.
void AEBaseCam::PostScriptDestroyed()
{
    AESensor::PostScriptDestroyed();
    if (IRCone)
        XLevel->DestroyActor(IRCone);
}

// AEBaseCam::EnteredState: overrides the virtual function in slot 186. The state shows on the
// camera. The cone is seen at night while the camera works.
void AEBaseCam::EnteredState(const eSensorState &newState)
{
    AESensor::EnteredState(newState);
    switch (eState) {
    case STATE_Idle:
    case STATE_Patrol:
        ObjectState = 0;
        if (IRCone)
            IRCone->bJustVisibleNight = 1;
        break;
    case STATE_Alert:
        ObjectState = 1;
        if (IRCone)
            IRCone->bJustVisibleNight = 1;
        break;
    case STATE_Malfunctioning:
    case STATE_Deactivated:
    case STATE_Destructed:
        ObjectState = 2;
        if (IRCone)
            IRCone->bJustVisibleNight = 0;
        break;
    }
}
