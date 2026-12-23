// torch_tick.cpp -- ASGadTorche::execNativeTickTorche, the torch follows its holder
// The addition of a vector to another is a call in this function.
#define VERSUS_VECTOR_ADD_CALL __declspec(noinline)
#define VERSUS_VECTOR_ADD_TO_CALLED   // retail calls the copy out of line
#include "torch_tick.h"

// Retail calls this copy here; the link would expand it.
__declspec(noinline) inline FVector FVector::operator+=(const FVector &V)
{
    X += V.X;
    Y += V.Y;
    Z += V.Z;
    return *this;
}

// A camera a player looks through.
class ASCamNetwork : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

enum { LT_None, LT_Steady };
enum { IK_Aim = 1 };                    // the value is the script's second IK_Type_, name invented

// Brings an angle between -0x8000 and 0x7fff. Name invented.
#define SIGN_ANGLE(Angle)            \
    do {                             \
        if (Angle > 32767)           \
            Angle -= 0x10000;        \
        else if (Angle < -32768)     \
            Angle += 0x10000;        \
    } while (0)

// Turns an actor in place. Name invented.
__forceinline void TurnActor(AActor *Actor, const FRotator &Turn)
{
    FCheckResult Hit(1.0f, 0);
    Actor->XLevel->MoveActor(Actor, GMath_Zero, Turn, Hit, 0, 0, 0, 0, 0);
}

// SBase.SGadTorche.NativeTickTorche
void ASGadTorche::execNativeTickTorche(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (Instigator)
        Instigator->bIgnoreOwnEchelonLights = 1;
    if (bInUse && Instigator) {
        LightType = LT_Steady;
        if (!Owner || !((APawn *)Owner)->Controller
            || !((APawn *)Owner)->Controller->VirtualSlot80())
            bCorona = 1;
        if (Instigator->Controller
            && ((ASPlayerController *)Instigator->Controller)->bFirstPersonWithPawn)
            bOnlyDrawIfAttached = 1;
        if (((ASBasePawn *)Instigator)->UsedObject
            && ((ASBasePawn *)Instigator)->UsedObject->IsA(ASCamNetwork::StaticClass())
            && ((ASBasePawn *)Instigator)->bUsingCamNetwork) {
            if (Instigator && Instigator->Controller
                && Instigator->Controller->RemoteRole != ROLE_AutonomousProxy)
                bOnlyDrawIfAttached = 1;
            Instigator->bIgnoreOwnEchelonLights = 0;
            FRotator Turn;
            Turn = ((ASBasePawn *)Instigator)->UsedObject->Rotation;
            FCoords View = GMath.UnitCoords / Turn;
            FVector Place = ((ASBasePawn *)Instigator)->UsedObject->Location;
            Place += View.XAxis * 20.0f - View.YAxis * 11.0f + View.ZAxis * 11.0f;
            XLevel->FarMoveActor(this, Place, 0, 0, 0);
            TurnActor(this, Turn);
        } else {
            Instigator->Mesh->MeshGetInstance(this);
            INT Index = ((USkeletalMeshInstance *)MeshInstance)->FindBone(NAME_Laser);
            FCoords Bone;
            Bone = ((USkeletalMeshInstance *)Instigator->MeshInstance)->GetBoneCoords(Index, 1);
            XLevel->FarMoveActor(this, Bone.Origin, 0, 0, 0);
            FRotator Turn;
            if (((ASBasePawn *)Instigator)->IK_Type == IK_Aim) {
                Turn = Bone.YAxis.Rotation();
            } else {
                INT Desired = ((ASBasePawn *)Instigator)->iDesiredYawPitch;
                INT Yaw = Desired & 0xffff;
                Turn.Yaw = Instigator->Rotation.Yaw - Yaw;
                SIGN_ANGLE(Turn.Yaw);
                Turn.Yaw = Yaw - (INT)(Turn.Yaw * -0.3);
                Turn.Pitch = (Desired >> 16) & 0xffff;
                Turn.Roll = 0;
                SIGN_ANGLE(Turn.Yaw);
            }
            TurnActor(this, Turn);
        }
    } else {
        if (Instigator) {
            bCollideWorld = 0;
            Instigator->Mesh->MeshGetInstance(this);
            INT Index = ((USkeletalMeshInstance *)MeshInstance)->FindBone(NAME_Laser);
            FCoords Bone;
            Bone = ((USkeletalMeshInstance *)Instigator->MeshInstance)->GetBoneCoords(Index, 1);
            XLevel->FarMoveActor(this, Bone.Origin, 0, 0, 0);
        }
        LightType = LT_None;
        bCorona = 0;
    }
}

// Scaffolding for the link, not part of the unit.
Native Driver_TorchTick() { return (Native)&ASGadTorche::execNativeTickTorche; }
