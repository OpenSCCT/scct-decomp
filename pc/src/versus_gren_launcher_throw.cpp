// versus_gren_launcher_throw.cpp -- spawns the grenade a launcher throws
// ULevel::SpawnActor was compiled with FName declared a structure, which its caller here follows.
struct FName;

#include "versus_sbase_launchers_layout.h"

struct ASProjGrenade_eventLaunch_Parms {
    INT   Force;
    UBOOL bQuickLaunch;
};

// ASProjGrenade::eventLaunch
inline void ASProjGrenade::eventLaunch(INT Force, UBOOL bQuickLaunch)
{
    ASProjGrenade_eventLaunch_Parms Parms;
    Parms.Force = Force;
    Parms.bQuickLaunch = bQuickLaunch;
    ProcessEvent(FindFunctionChecked(NAME_Launch, 0), &Parms, 0);
}

// SBase.SGadGrenLauncher.ThrowGren: spawns the launcher's projectile and launches it
void ASGadGrenLauncher::execThrowGren(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Force);
    P_GET_VECTOR(GrOrigin);
    P_GET_ROTATOR(GrRotation);
    P_GET_UBOOL(QuickLaunch);
    P_FINISH;

    FVector Origin = GrOrigin;
    FRotator Direction = GrRotation;
    AActor *Thrower = Owner;
    UClass *GrenadeClass = ProjectileClass;
    if (GrenadeClass) {
        ASProjGrenade *Grenade = (ASProjGrenade *)GetLevel()->SpawnActor(
            GrenadeClass, NAME_None, Origin, Direction, 0, 0, 0, Thrower, Instigator);
        if (Grenade)
            Grenade->eventLaunch(Force, QuickLaunch);
    }
}

// Scaffolding for the link, not part of the unit.
typedef void (ASGadGrenLauncher::*GrenNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(GrenNative);
void Driver_ThrowGren()
{
    EscapeNative(&ASGadGrenLauncher::execThrowGren);
}
