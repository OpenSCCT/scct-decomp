// soft_body_actors.h -- the actors that show a soft body
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// PostEditMove.
#ifndef VERSUS_SOFTBODY_SOFT_BODY_ACTORS_H
#define VERSUS_SOFTBODY_SOFT_BODY_ACTORS_H

#include "../actor/actor.h"
#include "soft_body_records.h"

class UESoftBody;

// Engine.ESoftBodyActor, 0x394 bytes
class AESoftBodyActor : public AActor {
public:
    virtual ~AESoftBodyActor();
    virtual void Destroy();
    virtual void PostEditChange();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void PostEditMove();
    virtual void Spawned();
    virtual UPrimitive *GetPrimitive();
    virtual void Build(const TCHAR *Reason);
    virtual void VirtualSlot79(INT A, INT B);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execRemoveAttach(FFrame &Stack, void *const Result);
    void execSBBulletHit(FFrame &Stack, void *const Result);
    void execSBExplosionHit(FFrame &Stack, void *const Result);

    UESoftBody *SoftBody;
    TArrayNoInit<FSBAttachment> Attach;
    TArrayNoInit<FPlane> collPlanes;
    TArrayNoInit<FRangeVector> collBoxes;
    TArrayNoInit<FPlane> collSpheres;
    FVector Gravity;
    FVector windMin;
    FVector windMax;
    FLOAT windUScale;
    FLOAT windVScale;
    FLOAT windUPan;
    FLOAT windVPan;
    FLOAT friction;
    INT nbIter;
    INT nbNormalizeIter;
    BITFIELD collActor : 1;
    FLOAT EnergyFactor;
    FLOAT hitDamping;
    FLOAT dragForce;
    FLOAT fLastSoundTime;
    INT BulletHitFactor;
    BITFIELD attachPreferX : 1;
    BITFIELD attachFlipZ : 1;
    BITFIELD spotsLitBothSides : 1;
    USound *shotSound;
    USound *collSound;
    BITFIELD pillsTest : 1;
};

// SoftBody.ESBPatchActor, 0x3c0 bytes
class AESBPatchActor : public AESoftBodyActor {
public:
    static void InternalConstructor(void *Mem);
    virtual ~AESBPatchActor();
    virtual void PostEditChange();
    virtual void Build(const TCHAR *Reason);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD FixedTopLeft : 1;
    BITFIELD FixedTopRight : 1;
    BITFIELD FixedBottomLeft : 1;
    BITFIELD FixedBottomRight : 1;
    BITFIELD FixedTop : 1;
    BITFIELD FixedBottom : 1;
    BITFIELD FixedLeft : 1;
    BITFIELD FixedRight : 1;
    BITFIELD prevTopLeftFixed : 1;
    BITFIELD prevTopRightFixed : 1;
    BITFIELD prevBottomLeftFixed : 1;
    BITFIELD prevBottomRightFixed : 1;
    BITFIELD prevTopFixed : 1;
    BITFIELD prevBottomFixed : 1;
    BITFIELD prevLeftFixed : 1;
    BITFIELD prevRightFixed : 1;
    FLOAT scaleU;
    FLOAT scaleV;
    FLOAT ULength;
    FLOAT VLength;
    FLOAT prevUlength;
    FLOAT prevVlength;
    INT nbU;
    INT nbV;
    INT prevNbU;
    INT prevNbV;
};

// SoftBody.ESBStripDoorActor, 0x3c0 bytes
class AESBStripDoorActor : public AESBPatchActor {
public:
    static void InternalConstructor(void *Mem);
    virtual ~AESBStripDoorActor();
    virtual void Build(const TCHAR *Reason);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SoftBody.ESBRopeActor, 0x3b8 bytes
class AESBRopeActor : public AESoftBodyActor {
public:
    static void InternalConstructor(void *Mem);
    virtual ~AESBRopeActor();
    virtual void PostEditChange();
    virtual void Build(const TCHAR *Reason);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT scaleU;
    FLOAT lengthV;
    INT nbSeg;
    FLOAT Length;
    FLOAT Radius;
    INT prevNbSeg;
    FLOAT prevLength;
    FLOAT nbU;
    FLOAT nbV;
};

// SoftBody.ESBChainActor, 0x3bc bytes
class AESBChainActor : public AESBRopeActor {
public:
    static void InternalConstructor(void *Mem);
    virtual ~AESBChainActor();
    virtual void Build(const TCHAR *Reason);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UStaticMesh *LinkMesh;
};

#endif
