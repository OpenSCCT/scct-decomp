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

// The link reads the functions below as context. Other sources record them.

UBOOL MoveActorTo(ULevel *Level, AActor *Actor, FLOAT Distance, INT Angles, FCheckResult *Hit,
                  UBOOL bTest);
void ReadBone(USkeletalMeshInstance *Instance, DWORD Bone, UBOOL bRequireMesh, FCoords *Coords);

// FAKEMATCH: the original is ULevel::MoveActor, 0x11b780. This body only reads what it is given,
// fills in Hit and keeps no address.
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, UBOOL bUnused)
{
    FCheckResult Result = Hit;
    UBOOL bMoved = MoveActorTo(this, Actor, Delta.X + Delta.Y + Delta.Z,
                               NewRotation.Pitch + NewRotation.Yaw + NewRotation.Roll, &Result,
                               bTest | bIgnorePawns | bIgnoreBases | bNoFail | bUnused);
    Hit = Result;
    return bMoved;
}

// FAKEMATCH: the original is ULevel::FarMoveActor, 0x11b4b0. This body only reads what it is given
// and keeps no address.
__declspec(noinline) UBOOL ULevel::FarMoveActor(AActor *Actor, const FVector &Destination,
                                                UBOOL bTest, UBOOL bNoCheck, UBOOL bUnk5)
{
    FCheckResult Result(1.0f, 0);
    return MoveActorTo(this, Actor, Destination.X + Destination.Y + Destination.Z, 0, &Result,
                       bTest | bNoCheck | bUnk5);
}

// FAKEMATCH: the original is USkeletalMeshInstance::GetBoneCoords, 0xb7b50. This body only shows
// that the result is written whole and its address is not kept.
__declspec(noinline) FCoords USkeletalMeshInstance::GetBoneCoords(DWORD Bone, UBOOL bRequireMesh)
{
    FCoords Coords;
    ReadBone(this, Bone, bRequireMesh, &Coords);
    return Coords;
}

void TurnCoords(FCoords *Coords, INT Pitch, INT Yaw, INT Roll);

// FAKEMATCH: the original is FCoords::operator/, 0x411a0. This body only reads the rotation and
// keeps no address.
__declspec(noinline) FCoords FCoords::operator/(const FRotator &R) const
{
    FCoords Coords = *this;
    TurnCoords(&Coords, R.Pitch, R.Yaw, R.Roll);
    return Coords;
}

// UObject::IsA, 0x92b40
__declspec(noinline) UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

// Scaffolding for the link: the escaped member pointers hold the bodies to the member convention.
void Escape(void *);
void Driver_TorchTickLink()
{
    UBOOL (ULevel::*Move)(AActor *, const FVector &, const FRotator &, FCheckResult &, UBOOL, UBOOL,
                          UBOOL, UBOOL, UBOOL) = &ULevel::MoveActor;
    UBOOL (ULevel::*FarMove)(AActor *, const FVector &, UBOOL, UBOOL, UBOOL) = &ULevel::FarMoveActor;
    FCoords (USkeletalMeshInstance::*Bone)(DWORD, UBOOL) = &USkeletalMeshInstance::GetBoneCoords;
    FCoords (FCoords::*Turn)(const FRotator &) const = &FCoords::operator/;
    Escape(&Turn);
    UBOOL (UObject::*Test)(UClass *) const = &UObject::IsA;
    Escape(&Test);
    Escape(&Move);
    Escape(&FarMove);
    Escape(&Bone);
}
