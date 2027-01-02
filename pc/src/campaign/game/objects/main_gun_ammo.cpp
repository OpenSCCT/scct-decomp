// main_gun_ammo.cpp -- AEMainGun: the ammunition of the gun and of what is attached to it
// The names of the methods are those of the script natives, or of the virtual functions of AEWeapon they replace.

#include "../../object/class.h"
#include "main_gun.h"
#include "secondary_ammo.h"
#include "launcher_attach.h"
#include "shotgun_attach.h"
#include "sniper_attach.h"

// AEMainGun::AddAmmo (0x2f6530) -- adds whole clips or single bullets to the attachment that uses them, or to the gun.
void AEMainGun::AddAmmo(eBulletType bulletType, INT nbClip, INT nbAmmo)
{
    switch (bulletType) {
    case BU_Sniper:
        if (Sniper && nbClip)
            Sniper->AmmoPool.TotalAmmo += Sniper->AmmoPool.ClipCapacity * nbClip;
        else if (Sniper && nbAmmo)
            Sniper->AmmoPool.TotalAmmo += nbAmmo;
        break;
    case BU_Shotgun:
        if (ShotGun && nbClip)
            ShotGun->AmmoPool.TotalAmmo += ShotGun->AmmoPool.ClipCapacity * nbClip;
        else if (ShotGun && nbAmmo)
            ShotGun->AmmoPool.TotalAmmo += nbAmmo;
        break;
    default:
        AEWeapon::AddAmmo(bulletType, nbClip, nbAmmo);
        break;
    }
}

// AEMainGun::RemoveAmmo (0x2f65d0) -- takes whole clips or single bullets from the attachment, or from the gun.
void AEMainGun::RemoveAmmo(eBulletType bulletType, INT nbClip, INT nbAmmo)
{
    switch (bulletType) {
    case BU_Sniper:
        if (Sniper && nbClip)
            Sniper->AmmoPool.TotalAmmo -= Sniper->AmmoPool.ClipCapacity * nbClip;
        else if (Sniper && nbAmmo)
            Sniper->AmmoPool.TotalAmmo -= nbAmmo;
        break;
    case BU_Shotgun:
        if (ShotGun && nbClip)
            ShotGun->AmmoPool.TotalAmmo -= ShotGun->AmmoPool.ClipCapacity * nbClip;
        else if (ShotGun && nbAmmo)
            ShotGun->AmmoPool.TotalAmmo -= nbAmmo;
        break;
    default:
        AEWeapon::RemoveAmmo(bulletType, nbClip, nbAmmo);
        break;
    }
}

// AEMainGun::GetSecondaryAmmo (0x2f6670) -- the ammunition of the attachment in use. Tells whether there is one.
bool AEMainGun::GetSecondaryAmmo(INT &iCurrentPackAmmo, INT &iTotalAmmo)
{
    if (!ActiveAttach)
        return false;

    if (ActiveAttach == ShotGun) {
        iCurrentPackAmmo = ShotGun->AmmoPool.ClipAmmo;
        iTotalAmmo = ShotGun->AmmoPool.TotalAmmo - ShotGun->AmmoPool.ClipAmmo;
    } else if (ActiveAttach == Sniper) {
        iCurrentPackAmmo = Sniper->AmmoPool.ClipAmmo;
        iTotalAmmo = Sniper->AmmoPool.TotalAmmo - Sniper->AmmoPool.ClipAmmo;
    } else if (ActiveAttach == Launcher && Launcher->SecondaryAmmo) {
        iCurrentPackAmmo = Launcher->SecondaryAmmo->Quantity;
        iTotalAmmo = -1;
    }
    return true;
}

// AEMainGun::DefaultAmmo (0x2f7000) -- gives the attachment, or the gun, the ammunition it starts with.
void AEMainGun::DefaultAmmo(eBulletType bulletType)
{
    switch (bulletType) {
    case BU_Sniper:
        if (Sniper)
            Sniper->AmmoPool = ((AESniperAttach *)Sniper->GetClass()->Defaults.Data)->AmmoPool;
        break;
    case BU_Shotgun:
        if (ShotGun)
            ShotGun->AmmoPool = ((AEShotgunAttach *)ShotGun->GetClass()->Defaults.Data)->AmmoPool;
        break;
    default:
        AEWeapon::DefaultAmmo(bulletType);
        break;
    }
}
