// versus_pawn_net_relevant.h -- the parts of the actor classes APawn::IsNetRelevantFor reads
//
// Member names, types and offsets are those the retail script packages record for each class. The
// vector operations are declared only: retail calls their out-of-line copies here. The header
// stands alone.
#ifndef VERSUS_PAWN_NET_RELEVANT_H
#define VERSUS_PAWN_NET_RELEVANT_H

#include "versus_build.h"
#include "unreal_types.h"

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-(const FVector &V) const;
    FLOAT Size() const;
    FLOAT SizeSquared() const;
};

struct FSphere : public FVector {
    FLOAT W;

    FSphere() {}
};

class AActor;
class APawn;
class APlayerController;
class USound;

// Core.Object: 0x28 bytes
class UObject {
public:
    virtual void VirtualSlot0();
    virtual void AddRef();
    virtual void Release();
    virtual void VirtualSlot3();
    virtual void ProcessEvent();
    virtual void ProcessDelegate();
    virtual void ProcessState();
    virtual void ProcessRemoteFunction();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize();
    virtual void VirtualSlot11();
    virtual void GotoState();
    virtual void GotoLabel();
    virtual void InitExecution();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void CallFunction();
    virtual void ScriptConsoleExec();
    virtual void Register();
    virtual void LanguageChange();
    virtual void VirtualSlot21();

    BYTE unk_4[0x28 - 0x4];
};

// Engine.Primitive; only the slot used here is named.
class UPrimitive : public UObject {
public:
    virtual void PointCheck();
    virtual void LineCheck();
    virtual void GetRenderBoundingBox();
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);
};

class UModel : public UPrimitive {
public:
    BYTE FastLineCheck(const FVector &End, const FVector &Start);
};

class ULevel : public UObject {
public:
    BYTE    unk_28[0x13c - 0x28];
    UModel *Model;
};

// Engine.Actor: 0x2f8 bytes
class AActor : public UObject {
public:
    ULevel *GetLevel() const { return XLevel; }
    UBOOL IsOwnedBy(const AActor *Other) const
    {
        for (const AActor *Arg = this; Arg; Arg = Arg->Owner)
            if (Arg == Other)
                return 1;
        return 0;
    }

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
    virtual void PreNetReceive();
    virtual void PostNetReceive();
    virtual void MoveTo();
    virtual void GetSkin();
    virtual void VirtualSlot39();
    virtual void ToLocal();
    virtual void ToWorld();
    virtual void PostScriptDestroyed();
    virtual void ShouldTrace();
    virtual UPrimitive *GetPrimitive();
    virtual void IsOverlapping();
    virtual void NotifyBump();
    virtual void SetBase();
    virtual void VirtualSlot48();
    virtual void UpdateAnimation();
    virtual void FinishAnim();
    virtual void AnimationFinished();
    virtual void CheckOwnerUpdated();
    virtual void TickAuthoritative();
    virtual void TickSimulated();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);

    BYTE              unk_28[0x80 - 0x28];
    FVector           Location;
    BYTE              unk_8c[0x104 - 0x8c];
    AActor           *Owner;
    BYTE              unk_108[0x194 - 0x108];
    APawn            *Instigator;
    USound           *AmbientSound;
    BYTE              unk_19c[0x1a0 - 0x19c];
    class ALevelInfo *Level;
    ULevel           *XLevel;
    BYTE              unk_1a8[0x26c - 0x1a8];
    FLOAT             CollisionHeight;
    FLOAT             SoundRadius;
    BYTE              unk_274[0x2e8 - 0x274];
    BITFIELD          unk_2e8 : 12;
    BITFIELD          bHidden : 1;
    BITFIELD          unk_2e9 : 6;
    BITFIELD          bOnlyOwnerSee : 1;
    BITFIELD          unk_2ea : 12;
    BITFIELD          unk_2ec : 3;
    BITFIELD          bAlwaysRelevant : 1;
    BITFIELD          unk_2ed : 28;
    BITFIELD          unk_2f0 : 15;
    BITFIELD          bBlockPlayers : 1;
    BITFIELD          unk_2f2 : 16;
    BYTE              unk_2f4[0x2f8 - 0x2f4];
};

// Engine.LevelInfo, up to the last member used here
class ALevelInfo : public AActor {
public:
    BYTE  unk_2f8[0x3b0 - 0x2f8];
    FLOAT TimeSeconds;
};

// Engine.Pawn: 0x4b0 bytes
class APawn : public AActor {
public:
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);
    UBOOL CacheNetRelevant(UBOOL bRelevant, APlayerController *RealViewer,
                           AActor *Viewer);         // name invented

    BYTE               unk_2f8[0x390 - 0x2f8];
    FLOAT              NetRelevancyTime;
    APlayerController *LastRealViewer;
    AActor            *LastViewer;
    BYTE               unk_39c[0x4ac - 0x39c];
    BITFIELD           unk_4ac : 10;
    BITFIELD           bCachedRelevant : 1;
    BITFIELD           unk_4ad : 21;
};

// Engine.PlayerController; none of its members is used here.
class APlayerController : public AActor {
};

// The class sizes the packages record.
typedef char SizeOfAActor[sizeof(AActor) == 0x2f8 ? 1 : -1];
typedef char SizeOfAPawn[sizeof(APawn) == 0x4b0 ? 1 : -1];

#endif
