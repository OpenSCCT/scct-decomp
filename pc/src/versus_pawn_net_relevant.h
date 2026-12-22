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
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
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

    BYTE unk_4[0x28 - 0x4];
};

// Engine.Primitive; only the slot used here is named.
class UPrimitive : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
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
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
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
    virtual void VirtualSlot45();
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
