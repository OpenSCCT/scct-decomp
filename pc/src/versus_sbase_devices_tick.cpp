// versus_sbase_devices_tick.cpp -- the tick of the spy mine of SBase, the network relevance of its
// surveillance camera and the limits of its torch
#include "versus_sbase_devices_layout.h"

#define LASER_UPDATE_PERIOD 2.0             // seconds; names invented
#define CAMERA_FAR_MARGIN   6250000.0f      // the square of 2500 units
#define TORCH_MIN_SIZE      15.0f
#define TORCH_MAX_SIZE      200.0f

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

// ASMinePiegeSpy::Tick: the server looks for the beam's end again every two seconds, and the beam
// is shown or hidden with the mine's flag.
UBOOL ASMinePiegeSpy::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (Role == ROLE_Authority && Level->TimeSeconds - fLastUpadtedLaser > LASER_UPDATE_PERIOD)
        FindLaserEnd();
    if (Laser && bLaserHidden != Laser->bHidden)
        Laser->bHidden = bLaserHidden;
    return 1;
}

// ASCamera::IsNetRelevantFor
UBOOL ASCamera::IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                 const FVector &SrcLocation)
{
    if (bAlwaysRelevant)
        return 1;
    if (bHidden)
        return 0;
    FVector Delta = Location - SrcLocation;
    if (Delta.X * Delta.X + Delta.Y * Delta.Y + Delta.Z * Delta.Z
            - VisibilityMaxDistance * VisibilityMaxDistance
        < CAMERA_FAR_MARGIN)
        return 1;
    if (bHighVisibilityRange && GetLevel()->Model->FastLineCheck(Location, SrcLocation))
        return 1;
    return 0;
}

// ASGadTorche::VirtualSlot77
void ASGadTorche::VirtualSlot77(FLOAT &Radius, FLOAT &Height)
{
    Radius = Clamp(Radius, TORCH_MIN_SIZE, TORCH_MAX_SIZE);
    Height = Clamp(Height, TORCH_MIN_SIZE, TORCH_MAX_SIZE);
}

// Scaffolding for the link, not part of the unit.
void Driver_DevicesTick(ASMinePiegeSpy *Mine, ASCamera *Camera, ASGadTorche *Torch, FVector *V)
{
    Mine->ASMinePiegeSpy::Tick(V->X, LEVELTICK_All);
    Camera->ASCamera::IsNetRelevantFor(0, 0, *V);
    Torch->ASGadTorche::VirtualSlot77(V->X, V->Y);
}
