// versus_spy_bullet_launch_link.cpp -- the event the spy bullet launcher sends, linked in as context
//
// Never a unit of its own: retail has the function at 0x1a2cf0, recorded from
// versus_script_event_parameter_thunks.cpp under a placeholder class. The launcher passes this in
// the register the link chooses for this body.
#include "versus_spy_bullet_launch.h"

struct ASSpyBulletLauncher_eventThrowBullet_Parms {
    FVector GrOrigin;
    FVector GrRotation;
};

// ASSpyBulletLauncher::eventThrowBullet, 0x1a2cf0
__declspec(noinline) void ASSpyBulletLauncher::eventThrowBullet(FVector GrOrigin,
                                                                FVector GrRotation)
{
    ASSpyBulletLauncher_eventThrowBullet_Parms Parms;
    Parms.GrOrigin = GrOrigin;
    Parms.GrRotation = GrRotation;
    ProcessEvent(FindFunctionChecked(NAME_ThrowBullet, 0), &Parms, 0);
}
