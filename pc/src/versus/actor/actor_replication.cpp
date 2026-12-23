// actor_replication.cpp -- what an actor does after the reading of a network update
#include "../math/net_receive_math.h"
#include "../core/arrays.h"
#include "../object/script_object_types.h"

class AActor;
struct FActorStateRecord;

// Engine.Actor.AnimRep
struct FAnimRep {
    FName AnimSequence;
    BYTE AnimLoop;
    BYTE AnimRate;
    BYTE AnimFrame;
    BYTE TweenRate;
};

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;
    FVector Location;
    FVector Normal;
    UObject *Primitive;
    FLOAT Time;
    INT Item;
    UObject *Material;
    INT unk_30;
    UBOOL bNonBlocking;

    FCheckResult() : Material(0), unk_30(0), bNonBlocking(0) {}
};

// The octree that finds the actors near a place.
class FCollisionOctreeA {
public:
    void AddActor(AActor *Actor);
    void RemoveActor(AActor *Actor);
};

class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL unk = 0);
    UBOOL FarMoveActor(AActor *Actor, const FVector &DestLocation, UBOOL bTest = 0,
                       UBOOL bNoCheck = 0, UBOOL bAttachedMove = 0);

    BYTE unk_28[0x3a48 - 0x28];
    FCollisionOctreeA *Hash;
};

class UStaticMesh;
class UMaterial;
class USkeletalMesh {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};
class UMesh : public UObject {
};

enum EDrawType {
    DT_None,
    DT_Sprite
};

// Engine.Actor: 0x2f8 bytes. PreNetReceive and PostNetReceive are named from their use beside the
// script event PostNetReceive; MoveTo and UpdateReplicatedAnim are invented names.
class AActor : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void GetOptimizedRepList();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void IsBlockedBy();
    virtual void GetNetPriority();
    virtual void WorldLightRadius();
    virtual void Tick();
    virtual void PostEditMove();
    virtual void VirtualSlot31();
    virtual void PreRaytrace();
    virtual void PostRaytrace();
    virtual void VirtualSlot34();
    virtual void PreNetReceive(FActorStateRecord *Saved);
    virtual void PostNetReceive(FActorStateRecord *Saved);
    virtual void MoveTo(const FVector &NewLocation);
    virtual void GetSkin();
    virtual void VirtualSlot39();
    virtual void ToLocal();
    virtual void ToWorld();
    virtual void PostScriptDestroyed();
    virtual void ShouldTrace();
    virtual void GetPrimitive();
    virtual void IsOverlapping();
    virtual void NotifyBump();
    virtual void SetBase(AActor *NewBase, const FVector &NewFloor, UBOOL bNotifyActor = 1);

    ULevel *GetLevel() const { return XLevel; }
    void SetCollision(UBOOL NewCollideActors, UBOOL NewBlockActors, UBOOL NewBlockPlayers);
    void SetDrawScale(FLOAT NewScale);
    void SetDrawScale3D(FVector NewScale3D);
    void SetDrawType(EDrawType NewDrawType);
    void SetStaticMesh(UStaticMesh *NewStaticMesh);
    void ClearRenderData();
    void UpdateReplicatedAnim();
    void eventBump(AActor *Other);
    void eventPostNetReceive()
    {
        if (IsProbing(NAME_PostNetReceive))
            ProcessEvent(FindFunctionChecked(NAME_PostNetReceive), 0);
    }

#include "../object/script_members_actor.inl"
};

// What an actor keeps while the network writes to its members.
struct FActorStateRecord {
    FVector Location;
    FVector RelativeLocation;
    FVector SimInterpolate;
    FVector DrawScale3D;
    FRotator Rotation;
    FRotator RelativeRotation;
    AActor *Base;
    UBOOL bCollideActors;
    FAnimRep SimAnim;
    FLOAT DrawScale;
    BYTE DrawType;
    FName AnimAction;
    BYTE PawnPosition[0x24];
    UMaterial *RepSkin;
    UStaticMesh *StaticMesh;
};

// Whether two replicated animations differ in what they play. Retail also has it out of line at
// 0x92f40. Name invented.
inline UBOOL AnimationsDiffer(FAnimRep A, FAnimRep B)
{
    return A.AnimSequence != B.AnimSequence || A.AnimRate != B.AnimRate
        || A.AnimLoop != B.AnimLoop;
}

// AActor::PostNetReceive -- the network has written to the members directly. This puts the old
// values back and makes each change through the function everything that depends on it follows.
void AActor::PostNetReceive(FActorStateRecord *Saved)
{
    Exchange(Location, Saved->Location);
    Exchange(Rotation, Saved->Rotation);
    Exchange(RelativeLocation, Saved->RelativeLocation);
    Exchange(RelativeRotation, Saved->RelativeRotation);
    Exchange(Base, Saved->Base);
    UBOOL bOldCollideActors = bCollideActors;
    bCollideActors = Saved->bCollideActors;
    Saved->bCollideActors = bOldCollideActors;
    Exchange(DrawScale, Saved->DrawScale);
    Exchange(DrawScale3D, Saved->DrawScale3D);
    Exchange(DrawType, Saved->DrawType);
    Exchange(RepSkin, Saved->RepSkin);
    Exchange(StaticMesh, Saved->StaticMesh);
    if (bCollideActors)
        GetLevel()->Hash->AddActor(this);
    if (Mesh && AnimationsDiffer((FAnimRep &)SimAnim, Saved->SimAnim))
        UpdateReplicatedAnim();
    if (bCollideActors != Saved->bCollideActors)
        SetCollision(Saved->bCollideActors, bBlockActors, bBlockPlayers);
    if (StaticMesh != Saved->StaticMesh) {
        SetStaticMesh(Saved->StaticMesh);
        if (!Saved->StaticMesh) {
            bBlockActors = 0;
            bBlockPlayers = 0;
            SetCollision(0, 0, 0);
        }
    }
    if (Location != Saved->Location)
        MoveTo(Saved->Location);
    if (Rotation != Saved->Rotation) {
        FCheckResult Hit;
        GetLevel()->MoveActor(this, GMath_Zero, Saved->Rotation, Hit, 0, 0, 0, 1);
    }
    if (DrawScale != Saved->DrawScale)
        SetDrawScale(Saved->DrawScale);
    if (DrawScale3D != Saved->DrawScale3D)
        SetDrawScale3D(Saved->DrawScale3D);
    if (DrawType != Saved->DrawType)
        SetDrawType((EDrawType)Saved->DrawType);
    UBOOL bBaseChanged = Base != Saved->Base;
    if (bBaseChanged) {
        if (Saved->Base) {
            eventBump(Saved->Base);
            Saved->Base->eventBump(this);
        }
        UBOOL bLocationChanged = Saved->RelativeLocation != RelativeLocation;
        UBOOL bRotationChanged = Saved->RelativeRotation != RelativeRotation;
        SetBase(Saved->Base, GMath_UnitZ, 1);
        if (!bLocationChanged)
            Saved->RelativeLocation = RelativeLocation;
        if (!bRotationChanged)
            Saved->RelativeRotation = RelativeRotation;
    }
    if (Base && !Base->bWorldGeometry) {
        if (bAlwaysZeroBoneOffset && Base->Mesh && Base->Mesh->IsA(USkeletalMesh::StaticClass()))
            Saved->RelativeLocation = GMath_Zero;
        if (AttachmentBone != NAME_None) {
            RelativeLocation = Saved->RelativeLocation;
            RelativeRotation = Saved->RelativeRotation;
        } else if (AttachmentBone == NAME_None) {
            if (bBaseChanged || RelativeLocation != Saved->RelativeLocation) {
                GetLevel()->FarMoveActor(this, Base->Location + Saved->RelativeLocation, 0, 1, 1);
                RelativeLocation = Saved->RelativeLocation;
            }
            if (bBaseChanged || RelativeRotation != Saved->RelativeRotation) {
                FCheckResult Hit;
                FCoords BaseCoords = GMath.UnitCoords / Base->Rotation;
                FCoords Coords = GMath.UnitCoords / Saved->RelativeRotation;
                Coords = Coords * BaseCoords.Transpose();
                FRotator NewRotation = Coords.OrthoRotation();
                GetLevel()->MoveActor(this, GMath_Zero, NewRotation, Hit, 0, 0, 0, 1);
            }
        }
    }
    bJustTeleported = 0;
    if (Saved->RepSkin != RepSkin) {
        if (Skins.Num() == 0) {
            if (Saved->RepSkin)
                Skins.AddItem(Saved->RepSkin);
        } else {
            Skins(0) = Saved->RepSkin;
        }
        RepSkin = Saved->RepSkin;
    }
    if (bNetNotify)
        eventPostNetReceive();
}

// Scaffolding for the link, not part of the unit. The three setters have units elsewhere; these
// copies give the calls the registers retail uses.
__declspec(noinline) void AActor::SetDrawScale(FLOAT NewScale)
{
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->RemoveActor(this);
    DrawScale = NewScale;
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->AddActor(this);
    bNetDirty = 1;
}

__declspec(noinline) void AActor::SetDrawScale3D(FVector NewScale3D)
{
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->RemoveActor(this);
    DrawScale3D = NewScale3D;
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->AddActor(this);
    bNetDirty = 1;
}

__declspec(noinline) void AActor::SetStaticMesh(UStaticMesh *NewStaticMesh)
{
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->RemoveActor(this);
    StaticMesh = NewStaticMesh;
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->AddActor(this);
    bNetDirty = 1;
    ClearRenderData();
}

void Escape(void *);
inline void *operator new(unsigned int Size, void *Where) { return Where; }
void Driver_NetReceive(void *Where)
{
    Escape(new (Where) AActor);
    Escape((void *)&GMath_Zero);
    Escape((void *)&GMath_UnitZ);
}
