// versus_splayercontroller_find_target_to_snap.cpp -- the opponent the pad's aim is drawn to
#include <stdlib.h>
#include "versus_splayer_geometry.h"

// ASBasePawn's own class object.
extern UClass ASBasePawn_PrivateStaticClass;

// Every class has a prime number, and the product of its own and its parents' numbers.
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

class UMesh : public UObject {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class USkeletalMeshInstance {
public:
    INT FindBoneIndex(FName Name);
    FCoords GetBoneCoords(DWORD Bone, DWORD bForce);
};

// SBase.SWeapon, as far as this needs it.
class ASWeapon : public AActor {};

// The level's actors. Name invented.
// FAKEMATCH: the original is a member of ULevel, which the shared header does not have yet.
inline TArray<AActor *> &ActorsOf(ULevel *Level)
{
    return *(TArray<AActor *> *)((BYTE *)Level + 0x5c);
}

// SBase.SPlayerController.NativeFindTargetToSnap
void ASPlayerController::execNativeFindTargetToSnap(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    bool bFound = false;
    TargetPawn = 0;
    if (fNormePadCam < 0.82 && fNormePadCam > 0.1) {
        for (INT i = 0; i < ActorsOf(GetLevel()).Num();) {
            AActor *Actor = ActorsOf(GetLevel())(i++);
            if (Actor && !Actor->bHidden && Actor->IsA(&ASBasePawn_PrivateStaticClass)) {
                ASBasePawn *Target = (ASBasePawn *)Actor;
                if (Target->SPawnType != SPawnType &&
                    (Target->Velocity.SizeSquared() > 4.0f
                     || Pawn->Velocity.SizeSquared() > 4.0f)) {
                    Target->Mesh->MeshGetInstance(Target);
                    INT Bone = ((USkeletalMeshInstance *)Target->MeshInstance)
                                   ->FindBoneIndex(NAME_B_Spine1);
                    FCoords Spine = ((USkeletalMeshInstance *)Target->MeshInstance)
                                        ->GetBoneCoords(Bone < 0 ? 0 : Bone, 1);
                    FVector Start;
                    FRotator Facing;
                    FVector Reach;
                    if (SPawnType == 1) {
                        Start = Pawn->Location;
                        Facing = MyDesiredRotation;
                        Reach = Spine.Origin - Start;
                        Reach.Z -= 10.0f;
                    } else {
                        Start = SBPawn->MyWeapon->Location;
                        Facing = SBPawn->MyWeapon->Rotation;
                        Reach = Spine.Origin - Start;
                    }
                    FCoords View = GMath.UnitCoords / Facing;
                    FVector Direction = Reach;
                    Direction.Normalize();
                    if ((View.XAxis | Direction) > 0.98) {
                        FCheckResult Hit(1.0f);
                        GetLevel()->SingleLineCheck(Hit, this, Spine.Origin, Start, 0x286,
                                                    GMath_Zero);
                        if (!Hit.Actor || Hit.Actor == Target) {
                            DOUBLE Length = Reach.Size();
                            fSnapCoef = Length;
                            if (fSnapCoef < 400.0f) {
                                fSnapCoef = 400.0f;
                            } else if (fSnapCoef > 2000.0f) {
                                fSnapCoef = 2000.0f;
                            }
                            FLOAT Coef = 1.0f - (fSnapCoef - 400.0f) * 0.000625f;
                            fSnapCoef = Coef;
                            FRotator Turn;
                            Turn = Reach.Rotation();
                            Turn.Pitch -= Facing.Pitch;
                            Turn.Yaw -= Facing.Yaw;
                            fSnapAngleX = Turn.Yaw;
                            if (fSnapAngleX < Coef * -100.0f) {
                                fSnapAngleX = Coef * -100.0f;
                            } else if (fSnapAngleX > Coef * 100.0f) {
                                fSnapAngleX = Coef * 100.0f;
                            }
                            if (abs((INT)Target->Velocity.Z) < 2.0f) {
                                fSnapAngleY = 0.0f;
                            } else {
                                fSnapAngleY = Turn.Pitch;
                                if (fSnapAngleY < Coef * -100.0f) {
                                    fSnapAngleY = Coef * -100.0f;
                                } else if (fSnapAngleY > Coef * 100.0f) {
                                    fSnapAngleY = Coef * 100.0f;
                                }
                            }
                            TargetPawn = Target;
                            bFound = true;
                            break;
                        }
                    }
                }
            }
        }
    }
    *(UBOOL *)Result = bFound;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_find_target()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execNativeFindTargetToSnap);
}
