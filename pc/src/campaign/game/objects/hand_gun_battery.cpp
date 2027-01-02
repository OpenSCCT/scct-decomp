// hand_gun_battery.cpp -- AEHandGun: the battery of the device that disturbs other devices
// The names are those of the virtual functions of AEWeapon and AActor that these methods replace.

#include "../../math/app_math.h"
#include "hand_gun.h"
#include "weapon_attachment.h"

// AEHandGun::Tick (0x2faee0) -- charges the battery, or uses it while the player jams a device.
UBOOL AEHandGun::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    AEWeapon::Tick(DeltaTime, TickType);
    if (bOCPMode) {
        if (fBatteryLife < 1.0f) {
            fBatteryLife += DeltaTime / fOCPChargeTime;
            if (fBatteryLife >= 1.0f) {
                fBatteryLife = 1.0f;
                LightGlow->bHidden = 1;
                ProcessTarget(0);
            }
        }
    } else if (bJamming && Controller->bAltFire && fBatteryLife > 0.0f) {
        ProcessTarget(1);
        fBatteryLife = Clamp(fBatteryLife - DeltaTime / fJamUseTime, 0.0f, 1.0f);
    } else {
        bJamming = 0;
        LightGlow->bHidden = 1;
        ProcessTarget(0);
        fBatteryLife = Clamp(fBatteryLife + DeltaTime / fJamChargeTime, 0.0f, 1.0f);
    }
    return 1;
}

// AEHandGun::AltFireWeapon (0x2fb060) -- starts to disturb the device the player aims at.
void AEHandGun::AltFireWeapon()
{
    AEWeapon::AltFireWeapon();
    if (bOCPMode && fBatteryLife < 1.0f)
        return;

    bJamming = 1;
    LightGlow->bHidden = 0;
    fBatteryLife = bOCPMode ? 0.0f : fBatteryLife;
    PlayActorSound(AltFireSound, 0, 0.0f, 0, 0.0f, 0);
    ProcessTarget(1, 1);
}
