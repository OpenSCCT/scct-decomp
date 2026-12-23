// mover_physics.cpp -- AMover::physMover: moves a mover between its key positions
#include "mover_physics.h"

// AMover::physMover: carries the mover from its old position towards the current key frame,
// stepping again with the time left over when it reaches the key.
void AMover::physMover(FLOAT DeltaTime)
{
    FVector OldLocation = Location;
    INT KeyIndex = Clamp<INT>(KeyNum, 0, 8);
    FLOAT InitialTime = DeltaTime;

    while (bInterpolating && DeltaTime > 0.f) {
        FLOAT NewAlpha = PhysAlpha + DeltaTime * PhysRate;
        if (NewAlpha > 1.f) {
            DeltaTime *= (NewAlpha - 1.f) / (NewAlpha - PhysAlpha);
            NewAlpha = 1.f;
        } else {
            DeltaTime = 0.f;
        }

        FLOAT GlideAlpha;
        if (MoverGlideType == MV_GlideByTime)
            GlideAlpha = 3.f * NewAlpha * NewAlpha - 2.f * NewAlpha * NewAlpha * NewAlpha;
        else
            GlideAlpha = NewAlpha;

        FCheckResult Hit(1.f);
        FRotator NewRotation = OldRot + (BaseRot + KeyRot[KeyIndex] - OldRot) * GlideAlpha;
        FVector NewLocation = OldPos + (BasePos + KeyPos[KeyIndex] - OldPos) * GlideAlpha;
        if (GetLevel()->MoveActor(this, NewLocation - Location, NewRotation, Hit)) {
            PhysAlpha = NewAlpha;
            if (NewAlpha == 1.f) {
                bInterpolating = 0;
                eventKeyFrameReached();
            }
        }
    }

    Velocity = (Location - OldLocation) / InitialTime;
    if (Abs(Velocity.Z) < 0.1f)
        fLastTimeMoverMoves = Level->TimeSeconds;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *);
void Driver_PhysMover(AMover *A, AMover *B, FLOAT DeltaTime)
{
    Escape(GMath_Zero.Vector);
    A->physMover(DeltaTime);
    B->physMover(DeltaTime + 1.f);
}
