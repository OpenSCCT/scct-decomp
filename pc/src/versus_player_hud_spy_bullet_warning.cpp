// versus_player_hud_spy_bullet_warning.cpp -- warns that the weapon points at a tagged player
#include "versus_engine_math.h"
#include "versus_hud_page_actors.h"
#include "versus_player_hud_classes.h"

// The members of a class that its class test reads; the HUD headers declare UClass without them.
// Names invented.
class UClassPrimes : public UClass {
public:
    BYTE unk_2c[0x10c - 0x2c];
    DWORD Prime;
    DWORD PrimeProduct;
};

// UObject::IsA (0x92b40, recorded from versus_leaf_092b40.cpp): whether the object is of a class or
// of one made from it. A class's product is divisible by the prime of each class it is made from.
inline UBOOL UObject::IsA(const UClass *Base) const
{
    if (!Base || Class == Base)
        return 1;
    return static_cast<const UClassPrimes *>(Class)->PrimeProduct
        % static_cast<const UClassPrimes *>(Base)->Prime == 0;
}

// FCheckResult::FCheckResult: a trace that has hit nothing yet
inline FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : FIteratorActorList(InNext, 0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0), unk_34(0)
{
}

// MgmPlayerHud::UpdateRadarTrap: shows the warning while the weapon points at a player whose
// bSpyBulletOn is set, and hides it otherwise. The name is invented.
void MgmPlayerHud::UpdateRadarTrap()
{
    FCheckResult Hit(1.0f);
    if (Pawn && Pawn->MyWeapon && Pawn->MyWeapon->Mesh && Pawn->WeaponLoaded) {
        Pawn->MyWeapon->Mesh->MeshGetInstance(Pawn->MyWeapon);
        INT Bone = static_cast<USkeletalMeshInstance *>(Pawn->MyWeapon->MeshInstance)
                       ->FindBoneIndex(NAME_FX);
        FCoords Coords = static_cast<USkeletalMeshInstance *>(Pawn->MyWeapon->MeshInstance)
                             ->GetBoneCoords(Bone < 0 ? 0 : Bone, 1);
        FVector End = Coords.Origin + Coords.XAxis * 15000.0f;
        Controller->XLevel->SingleLineCheck(Hit, Pawn->MyWeapon, End, Coords.Origin, 0xc00bf,
                                            GMath_Zero);
        AActor *Target = Hit.Actor;
        if (Target && Target->IsA(&ASBasePawn::PrivateStaticClass) &&
            static_cast<ASBasePawn *>(Target)->bSpyBulletOn) {
            if (!RadarTrap->Visible) {
                RadarTrap->SetVisible(1, 1);
                RadarTrap->SetPlaying(1);
            }
        } else if (RadarTrap->Visible) {
            RadarTrap->SetVisible(0, 1);
        }
    } else if (RadarTrap->Visible) {
        RadarTrap->SetVisible(0, 1);
    }
}
