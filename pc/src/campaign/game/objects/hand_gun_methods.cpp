// hand_gun_methods.cpp -- AEHandGun: the pistol of the player
#include "../../object/class.h"
#include "../../actor/level_infos.h"
#include "../../level/level.h"
#include "weapon_attachment.h"
#include "hand_gun.h"

// AEHandGun::PostBeginPlay: overrides the function of AEOneHandedWeapon. Makes the slider, the glow
// of the light and the jammer, which the maps for two players do not have.
void AEHandGun::PostBeginPlay()
{
    AEOneHandedWeapon::PostBeginPlay();

    Slider = Cast<AEWeaponAttachment>(XLevel->SpawnActor(
        AEWeaponAttachment::StaticClass(), NAME_None, Location, Rotation, 0, 0, 0, this));
    Slider->bCheckSum = 0;
    Slider->SetStaticMesh(SliderMesh);

    LightGlow = Cast<AEWeaponAttachment>(XLevel->SpawnActor(
        AEWeaponAttachment::StaticClass(), NAME_None, Location, Rotation, 0, 0, 0, this));
    LightGlow->SetStaticMesh(LightGlowMesh);
    LightGlow->bHidden = 1;

    bOCPMode = !Level->bMultiplayerMap;
    if (!bOCPMode) {
        Jammer = Cast<AEWeaponAttachment>(XLevel->SpawnActor(
            AEWeaponAttachment::StaticClass(), NAME_None, Location, Rotation, 0, 0, 0, this));
        Jammer->SetStaticMesh(JammerMesh);
    }
}
