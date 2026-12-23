// versus_player_cam_view.cpp -- where the player camera is and where it looks
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_player_cam_level.h"

extern "C" int __cdecl abs(int Value);

// How far to turn towards an angle that is Delta away when a step is at most Step. Name invented.
__forceinline INT StepTo(INT Delta, FLOAT Step)
{
    Delta = (INT)(Delta > Step ? Step : Delta);
    Delta = (INT)(Delta < -Step ? -Step : Delta);
    return abs(Delta);
}

// ASPlayerCam::SmoothAngle: the angle that lies between Current and Target after DeltaTime, the
// short way round. Name invented.
INT ASPlayerCam::SmoothAngle(INT Current, INT Target, FLOAT Speed, FLOAT DeltaTime)
{
    FLOAT Step = Speed * DeltaTime;
    Current &= 0xffff;
    Target &= 0xffff;
    if (!m_SmoothIsAlwaysActive && Target == Current)
        m_SmoothDisplacement = 0;
    if (Target > Current) {
        if (Target - Current > 0x7fff) {
            Target = StepTo(Current - Target + 0x10000, Step);
            goto TurnBack;
        }
        Target = (Current + StepTo(Target - Current, Step)) & 0xffff;
    } else if (Current > Target) {
        if (Current - Target > 0x7fff)
            return (Current + StepTo(Target - Current + 0x10000, Step)) & 0xffff;
        Target = StepTo(Current - Target, Step);
        goto TurnBack;
    }
    return Target;

TurnBack:
    return (Current - Target) & 0xffff;
}

// Scaffolding for the link, not part of the unit.
void Driver_SmoothAngle(ASPlayerCam *Camera, INT *Angles, FLOAT *Times)
{
    Angles[2] = Camera->SmoothAngle(Angles[0], Angles[1], Times[0], Times[1]);
    Angles[3] = Camera->SmoothAngle(Angles[4], Angles[5], Times[2], Times[3]);
}
