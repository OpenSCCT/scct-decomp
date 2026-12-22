// versus_level_encroachment_layout.h -- the classes ULevel::CheckEncroachment uses
//
// Member names, types and offsets are those the retail script packages record for each class; a
// range the code does not touch is named by its offset. A virtual function is named only where it
// is identified, otherwise by its slot. The header stands alone.
#ifndef VERSUS_LEVEL_ENCROACHMENT_LAYOUT_H
#define VERSUS_LEVEL_ENCROACHMENT_LAYOUT_H

#include "versus_build.h"
#include "unreal_types.h"

typedef unsigned __int64 QWORD;

// Hardcoded names, by their index in the name table.
enum EName {
#define REGISTER_NAME(Symbol, Index, Flags, Text) NAME_##Symbol = Index,
#include "versus_hardcoded_names.inl"
#undef REGISTER_NAME
};

// An index into the global name table.
class FName {
public:
    INT Index;

    FName() {}
    FName(EName N) : Index(N) {}
};

template<class T> inline void Exchange(T &A, T &B)
{
    const T Temp = A;
    A = B;
    B = Temp;
}

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
};

inline FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}

__declspec(dllimport) extern const FVector GMath_Zero;

struct FBox {
    FVector Min;
    FVector Max;

    UBOOL IsValid() const { return Min.X - Max.X != 1.f; }
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

// Angles in units of 1/65536 of a turn.
struct FRotator {
    INT Pitch, Yaw, Roll;

    UBOOL operator!=(const FRotator &R) const
    {
        return Pitch != R.Pitch || Yaw != R.Yaw || Roll != R.Roll;
    }
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FPlane TransformFPlane(const FPlane &Plane) const;
    FVector TransformFVector(const FVector &Point) const
    {
        return TransformFPlane(FPlane(Point.X, Point.Y, Point.Z, 1.f));
    }
};

template<class T> class TArray {
public:
    T  *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
    const T &operator()(INT Index) const { return Data[Index]; }
};

class AActor;
class ALevelInfo;
class UFunction;
class ULevel;
class UPrimitive;
class UStaticMesh;
class UModel;
struct FCheckResult;

// The frame of an object that runs state code. The mask sits on a four-byte boundary.
#pragma pack(push, 4)
struct FStateFrame {
    BYTE  unk_00[0x1c];
    QWORD ProbeMask;
};
#pragma pack(pop)

// Core.Object
class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();

    BYTE         unk_4[0x8];
    FStateFrame *StateFrame;    // set while the object runs state code
    BYTE         unk_10[0x28 - 0x10];

    UBOOL IsProbing(FName ProbeName) const
    {
        return !StateFrame
            || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.Index - NAME_Spawned)));
    }
    UFunction *FindFunctionChecked(FName InName, INT Global = 0);
};

// Engine.Actor: 0x2f8 bytes
class AActor : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual UBOOL IsBlockedBy(const AActor *Other) const;
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual UPrimitive *GetPrimitive();
    virtual UBOOL IsOverlapping(AActor *Other, FCheckResult *Hit);
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();

    // A mesh that moves, a brush that is a volume, and two actors that move as one. The three
    // names are invented.
    UBOOL IsMovingMesh() const;                     // 0x92b80
    UBOOL IsVolumeBrush() const;                    // 0x92b20
    UBOOL IsJoinedTo(const AActor *Other) const;    // 0x91680
    // FAKEMATCH: IsMovingMesh; the original calls one function throughout, and the compiler expands
    // only this call
    UBOOL IsMovingMeshInline() const { return bCollideActors && StaticMesh && bIsAMover; }
    // FAKEMATCH: IsJoinedTo; the original calls one function throughout, and the compiler expands
    // only this call
    __forceinline UBOOL IsJoinedToInline(const AActor *Other) const
    {
        for (const AActor *Arg = this; Arg; Arg = Arg->Base) {
            if (Arg == Other)
                return 1;
            if (Arg && Other && Arg->JoinedTag == Other->JoinedTag && Arg->JoinedTag)
                return 1;
        }
        return 0;
    }
    FMatrix WorldToLocal() const;
    FMatrix &LocalToWorld(FMatrix &Result) const;
    FVector GetCylinderExtent() const
    {
        return FVector(CollisionRadius, CollisionRadius, CollisionHeight);
    }
    UBOOL moveSmooth(FVector Delta);
    void BeginTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal);
    void EndTouch(AActor *Other, UBOOL bNoNotifySelf);
    UBOOL eventEncroachingOn(AActor *Other);
    void eventEncroachedBy(AActor *Other);

    BYTE             unk_28[0x80 - 0x28];
    FVector          Location;
    BYTE             unk_8c[0xb0 - 0x8c];
    FVector          DrawScale3D;
    FVector          PrePivot;
    BYTE             unk_c8[0xe0 - 0xc8];
    FRotator         Rotation;
    BYTE             unk_ec[0x100 - 0xec];
    UStaticMesh     *StaticMesh;
    BYTE             unk_104[0x108 - 0x104];
    AActor          *Base;
    BYTE             unk_10c[0x1dc - 0x10c];
    TArray<AActor *> Touching;
    BYTE             unk_1e8[0x200 - 0x1e8];
    INT              JoinedTag;
    BYTE             unk_204[0x238 - 0x204];
    UModel          *Brush;
    FLOAT            DrawScale;
    BYTE             unk_240[0x268 - 0x240];
    FLOAT            CollisionRadius;
    FLOAT            CollisionHeight;
    BYTE             unk_270[0x2e8 - 0x270];
    BITFIELD bMustInitNetChannels : 1;
    BITFIELD bPerPixelLight : 1;
    BITFIELD bSpecialLit : 1;
    BITFIELD bActorShadows : 1;
    BITFIELD bCorona : 1;
    BITFIELD bLightingVisibility : 1;
    BITFIELD bTorchLightHack : 1;
    BITFIELD bUseDynamicLights : 1;
    BITFIELD bLightChanged : 1;
    BITFIELD bAffectOwnZoneOnly : 1;
    BITFIELD bSideFadeEffect : 1;
    BITFIELD bStatic : 1;
    BITFIELD bHidden : 1;
    BITFIELD bHideInNormalVision : 1;
    BITFIELD bNoDelete : 1;
    BITFIELD bDeleteMe : 1;
    BITFIELD bTicked : 1;
    BITFIELD bDynamicLight : 1;
    BITFIELD bTimerLoop : 1;
    BITFIELD bOnlyOwnerSee : 1;
    BITFIELD bHighDetail : 1;
    BITFIELD bSuperHighDetail : 1;
    BITFIELD bOnlyDrawIfAttached : 1;
    BITFIELD bStasis : 1;
    BITFIELD bWorldGeometry : 1;
    BITFIELD bAcceptsProjectors : 1;
    BITFIELD bOrientOnSlope : 1;
    BITFIELD bOnlyAffectPawns : 1;
    BITFIELD bDisableSorting : 1;
    BITFIELD bIgnoreEncroachers : 1;
    BITFIELD bShowOctreeNodes : 1;
    BITFIELD bWasSNFiltered : 1;
    BITFIELD bNetTemporary : 1;
    BITFIELD bOnlyRelevantToOwner : 1;
    BITFIELD bNetDirty : 1;
    BITFIELD bAlwaysRelevant : 1;
    BITFIELD bReplicateInstigator : 1;
    BITFIELD bReplicateMovement : 1;
    BITFIELD bSkipActorPropertyReplication : 1;
    BITFIELD bUpdateSimulatedPosition : 1;
    BITFIELD bTearOff : 1;
    BITFIELD bOnlyDirtyReplication : 1;
    BITFIELD bReplicateAnimations : 1;
    BITFIELD bNetInitialRotation : 1;
    BITFIELD bCompressedPosition : 1;
    BITFIELD bAlwaysZeroBoneOffset : 1;
    BITFIELD bIsPerspective : 1;
    BITFIELD bInversZTest : 1;
    BITFIELD bEMFIsOn : 1;
    BITFIELD UsesLightBeam : 1;
    BITFIELD bHardAttach : 1;
    BITFIELD bFullVolume : 1;
    BITFIELD bBulletGoTru : 1;
    BITFIELD bIsRealFire : 1;
    BITFIELD bApplyToStaticLighting : 1;
    BITFIELD bApplyToInGameLighting : 1;
    BITFIELD bUnlit : 1;
    BITFIELD bShadowCast : 1;
    BITFIELD bBlockInGameLights : 1;
    BITFIELD bStaticLighting : 1;
    BITFIELD bUseLightingFromBase : 1;
    BITFIELD bIgnoreEchelonLighting : 1;
    BITFIELD bIgnoreDynamicEchelonLighting : 1;
    BITFIELD bHurtEntry : 1;
    BITFIELD bGameRelevant : 1;
    BITFIELD bCollideWhenPlacing : 1;
    BITFIELD bTravel : 1;
    BITFIELD bMovable : 1;
    BITFIELD bDestroyInPainVolume : 1;
    BITFIELD bShouldBaseAtStartup : 1;
    BITFIELD bPendingDelete : 1;
    BITFIELD bAnimByOwner : 1;
    BITFIELD bOwnerNoSee : 1;
    BITFIELD bCanTeleport : 1;
    BITFIELD bClientAnim : 1;
    BITFIELD bAlwaysTick : 1;
    BITFIELD bCollideActors : 1;
    BITFIELD bCollideWorld : 1;
    BITFIELD bBlockActors : 1;
    BITFIELD bBlockPlayers : 1;
    BITFIELD bTryToMoveEncroachedActor : 1;
    BITFIELD bProjTarget : 1;
    BITFIELD bBlockZeroExtentTraces : 1;
    BITFIELD bBlockNonZeroExtentTraces : 1;
    BITFIELD bAutoAlignToTerrain : 1;
    BITFIELD bUseCylinderCollision : 1;
    BITFIELD bBlockKarma : 1;
    BITFIELD bNetNotify : 1;
    BITFIELD bBlockCamera : 1;
    BITFIELD bIgnoreOutOfWorld : 1;
    BITFIELD bBounce : 1;
    BITFIELD bFixedRotationDir : 1;
    BITFIELD bRotateToDesired : 1;
    BITFIELD bInterpolating : 1;
    BITFIELD bJustTeleported : 1;
    BITFIELD bNetInitial : 1;
    BITFIELD bNetOwner : 1;
    BITFIELD bNetRelevant : 1;
    BITFIELD bNoRepMesh : 1;
    BITFIELD bHiddenEd : 1;
    BITFIELD bHiddenEdGroup : 1;
    BITFIELD bDirectional : 1;
    BITFIELD bSelected : 1;
    BITFIELD bEdShouldSnap : 1;
    BITFIELD bEdSnap : 1;
    BITFIELD bTempEditor : 1;
    BITFIELD bScriptInitialized : 1;
    BITFIELD bLockLocation : 1;
    BITFIELD bUseRootMotionAdditionnalPhysics : 1;
    BITFIELD bIsABrush : 1;
    BITFIELD bIsAMover : 1;
    BITFIELD bIsAVolume : 1;
    BITFIELD bIsAPlayerController : 1;
    BITFIELD bIsAPawn : 1;
    BITFIELD bIsAProjectile : 1;
    BITFIELD bPlanarDepthSortingWithGlass : 1;
    BITFIELD bSeeThroughInMotionVision : 1;
    BITFIELD bCoronaUsesOrientation : 1;
};

// 0x92b80: whether the actor is a mover with a static mesh that collides.
__declspec(noinline) inline UBOOL AActor::IsMovingMesh() const
{
    return bCollideActors && StaticMesh && bIsAMover;
}

// 0x92b20: whether the actor is a volume with a brush.
__declspec(noinline) inline UBOOL AActor::IsVolumeBrush() const
{
    return Brush && bIsAVolume;
}

// 0x91680: whether Other is this actor, one it stands on, or one joined to either.
__declspec(noinline) inline UBOOL AActor::IsJoinedTo(const AActor *Other) const
{
    for (const AActor *Arg = this; Arg; Arg = Arg->Base) {
        if (Arg == Other)
            return 1;
        if (Arg && Other && Arg->JoinedTag == Other->JoinedTag && Arg->JoinedTag)
            return 1;
    }
    return 0;
}

class ALevelInfo : public AActor {
};

// What a point, line or encroachment check found. The names of the last members are invented.
struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    UPrimitive   *Primitive;
    FLOAT         Time;
    INT           Item;
    void         *Material;
    INT           unk_30;
    UBOOL         bNonBlocking;

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0)
        : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
          Time(InTime), Item(-1), Material(0), bNonBlocking(0)
    {
    }
    FCheckResult *&GetNext() { return Next; }
};

// Engine.Primitive
class UPrimitive : public UObject {
public:
    // Returns zero when something is touched.
    virtual UBOOL PointCheck(FCheckResult &Result, AActor *Owner, const FVector &Location,
                             const FVector &Extent, DWORD ExtraNodeFlags);
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual FBox GetCollisionBoundingBox(const AActor *Owner) const;
};

// The memory stack of short-lived arrays.
class FMemStack {
public:
    struct FTaggedMemory {
        FTaggedMemory *Next;
        INT            DataSize;
        BYTE           Data[1];
    };

    BYTE          *Top;
    BYTE          *End;
    INT            DefaultChunkSize;
    FTaggedMemory *TopChunk;

    static FTaggedMemory *UnusedChunks;

    void FreeChunks(FTaggedMemory *NewTopChunk);
};

extern FMemStack GMem;

// Remembers the top of a memory stack.
class FMemMark {
public:
    FMemMark(FMemStack &InMem) : Mem(&InMem), Top(InMem.Top), SavedChunk(InMem.TopChunk) {}
    void Pop()
    {
        if (SavedChunk != Mem->TopChunk)
            Mem->FreeChunks(SavedChunk);
        Mem->Top = Top;
    }

private:
    FMemStack                *Mem;
    BYTE                     *Top;
    FMemStack::FTaggedMemory *SavedChunk;
};

class FOctreeNode;

class FCollisionOctree {
public:
    FCheckResult *ActorEncroachmentCheck(FMemStack &Mem, AActor *Actor, FVector Location,
                                         FRotator Rotation, DWORD TraceFlags,
                                         DWORD ExtraNodeFlags);

    FOctreeNode  *RootNode;
    INT           CheckTag;
    FCheckResult *ChkResult;
    FMemStack    *ChkMem;
    BYTE          unk_10[0x58 - 0x10];
    DWORD         ChkTraceFlags;
    DWORD         ChkExtraNodeFlags;
    AActor       *ChkActor;
    BYTE          unk_64[0x68 - 0x64];
    FBox          ChkBox;
};

// Engine.Level
class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bUnused = 0);
    UBOOL CheckEncroachment(AActor *Actor, FVector TestLocation, FRotator TestRotation,
                            UBOOL bTouchNotify);
    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }

    BYTE              unk_28[0x2c - 0x28];
    TArray<AActor *>  Actors;
    BYTE              unk_38[0x3a48 - 0x38];
    FCollisionOctree *Hash;
};

typedef char SizeOfAActor[sizeof(AActor) == 0x2f8 ? 1 : -1];
typedef char OffsetOfHash[sizeof(ULevel) == 0x3a4c ? 1 : -1];

#endif // VERSUS_LEVEL_ENCROACHMENT_LAYOUT_H
