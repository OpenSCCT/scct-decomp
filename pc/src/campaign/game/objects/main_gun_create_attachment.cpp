// main_gun_create_attachment.cpp -- AEMainGun: creates what is attached to the gun
// The name comes from the list of methods.

#include "../../level/level.h"
#include "main_gun.h"
#include "foregrip_attach.h"
#include "launcher_attach.h"
#include "reflex_sight_attach.h"
#include "shotgun_attach.h"
#include "sniper_attach.h"

// AEMainGun::CreateAttachment (0x2f7830) -- creates the chosen attachments and the sight every gun has.
void AEMainGun::CreateAttachment(UBOOL bForegrip, UBOOL bLauncher, UBOOL bSniper, UBOOL bShotgun)
{
    if (bForegrip && !ForeGrip)
        ForeGrip = (AEForegripAttach *)GiveAttach(AEForegripAttach::StaticClass());
    if (bLauncher && !Launcher)
        Launcher = (AELauncherAttach *)GiveAttach(AELauncherAttach::StaticClass());
    if (bSniper && !Sniper)
        Sniper = (AESniperAttach *)GiveAttach(AESniperAttach::StaticClass());
    if (bShotgun && !ShotGun)
        ShotGun = (AEShotgunAttach *)GiveAttach(AEShotgunAttach::StaticClass());
    if (!DefaultScope)
        DefaultScope = (AEReflexSightAttach *)XLevel->SpawnActor(AEReflexSightAttach::StaticClass(), NAME_None,
            GDefaultVector, FRotator(0, 0, 0), 0, 0, 0, this);
    DefaultScope->ToggleScope(0);
    ApplyAttach();
    Stock->SetRelativeLocation(FVector(Stock->AttachOffset.X + 7.3f, Stock->AttachOffset.Y, Stock->AttachOffset.Z));
}
