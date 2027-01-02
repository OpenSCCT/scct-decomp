// sticky_camera.h -- AEStickyCamera
#ifndef CAMPAIGN_GAME_OBJECTS_STICKY_CAMERA_H
#define CAMPAIGN_GAME_OBJECTS_STICKY_CAMERA_H

#include "secondary_ammo.h"
#include "../ingredient_event_names.h"

class AActor;
class AEPlayerController;
class AEmitter;

// EchelonIngredient.EStickyCamera: 0x46c bytes, 181 virtual functions
class AEStickyCamera : public AESecondaryAmmo {
public:
    FRotator camera_rotation;
    AEPlayerController *EPC;
    FLOAT MaxDamping;
    FLOAT MinFov;
    FLOAT MaxFov;
    FLOAT ZoomSpeed;
    FLOAT ZoomSpeedMouseWheel;
    FLOAT Damping;
    AEmitter *Gaz;
    DWORD bPendingIn : 1;
    DWORD bUsedUp : 1;
    DWORD bControllable : 1;
    DWORD bUnaccessible : 1;
    INT RenderingMode;
    DWORD bExitCamera : 1;
    FLOAT current_fov;

    virtual ~AEStickyCamera() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual EValidToActorReturn ValidToActor(AActor *actor, INT currentStep = 0,
        UBOOL bCheckLuminosity = 1, INT *NextStep = 0);
    virtual UBOOL AmmoContact(const FVector &hitDirection, const FVector &hitNormal,
        UBOOL bInvalidShot, AActor *hit);
    virtual void processHitWall(FVector HitNormal, AActor *HitActor);

    // Events that the scripts define.
    void eventReleaseGaz(FRotator gazRotation)
    {
        struct {
            FRotator gazRotation;
        } Parms;
        Parms.gazRotation = gazRotation;
        ProcessEvent(FindFunctionChecked(INGREDIENT_ReleaseGaz), &Parms);
    }
    FLOAT eventGetMaxFOV()
    {
        struct {
            FLOAT ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(INGREDIENT_GetMaxFOV), &Parms);
        return Parms.ReturnValue;
    }
    FLOAT eventGetCurrentFOV()
    {
        struct {
            FLOAT ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(INGREDIENT_GetCurrentFOV), &Parms);
        return Parms.ReturnValue;
    }

    DECLARE_LAZY_CLASS_IN(AEStickyCamera, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_STICKY_CAMERA_H
