// soft_body_actor_views.h -- AESoftBodyActor with all the functions it replaces. Stands in for
// soft_body_actor.h
#ifndef CAMPAIGN_SOFTBODY_SOFT_BODY_ACTOR_H      // the shared header with the same class
#define CAMPAIGN_SOFTBODY_SOFT_BODY_ACTOR_H

#include "../actor/actor.h"
#include "../core/archive.h"

class ALight;
class UESoftBody;
class USound;

enum SBType {
    SB_UnDefined,
    SB_Tent,
    SB_Plastic,
};

// Engine.ESoftBodyActor.SBTwinEdit: 0x8 bytes
struct FSBTwinEdit {
    INT v1;
    INT v2;

    FSBTwinEdit() {}
    FSBTwinEdit(INT InV1, INT InV2) : v1(InV1), v2(InV2) {}

    friend FArchive &operator<<(FArchive &Ar, FSBTwinEdit &Twin)
    {
        return Ar << Twin.v1 << Twin.v2;
    }
};

// Engine.ESoftBodyActor.SBAttachment: 0x10 bytes
struct FSBAttachment {
    AActor *AttachedActor;
    INT Hook;
    INT TargetX;
    INT TargetZ;

    FSBAttachment() {}
    FSBAttachment(AActor *InActor, INT InHook, INT InTargetX, INT InTargetZ)
        : AttachedActor(InActor), Hook(InHook), TargetX(InTargetX), TargetZ(InTargetZ) {}

    // An actor hangs on a body once.
    UBOOL operator==(const FSBAttachment &Other) const
    {
        return AttachedActor == Other.AttachedActor;
    }
    friend FArchive &operator<<(FArchive &Ar, FSBAttachment &A)
    {
        return Ar << *(UObject **)&A.AttachedActor << A.Hook << A.TargetX << A.TargetZ;
    }
};

// VIEW: AESoftBodyActor, to be joined with softbody/soft_body_actor.h
// Engine.ESoftBodyActor: 0x368 bytes, 170 virtual functions
class AESoftBodyActor : public AActor {
public:
    UESoftBody *SoftBody;
    FName DynamicEventName;
    TArrayNoInit<AActor *> NotifyWhenCut;
    TArrayNoInit<FSBAttachment> Attach;
    TArrayNoInit<FPlane> collPlanes;
    TArrayNoInit<FRangeVector> collBoxes;
    TArrayNoInit<FPlane> collSpheres;
    TArrayNoInit<FVector> anchorPoints;
    TArrayNoInit<FSBTwinEdit> extraTwins;
    FVector Gravity;
    FLOAT friction;
    FLOAT collRepulse;
    FLOAT dragForce;
    FLOAT hitDamping;
    INT nbIter;
    INT nbNormalizeIter;
    INT collSubDiv;
    DWORD collActor : 1;
    DWORD fragile : 1;
    DWORD gravInWorld : 1;
    DWORD attachPreferX : 1;
    DWORD attachFlipZ : 1;
    DWORD CrushDontSlash : 1;
    DWORD bElectric : 1;
    DWORD pillsTest : 1;
    DWORD slashed : 1;
    DWORD bIsCustom : 1;
    FLOAT fragileRadius;
    BYTE SB_Type;  // SBType
    ALight *PerPixelLightsList[4];
    DWORD bDisablePerPixelLights : 1;
    BYTE EnvironmentBrightness;
    BYTE HDRBrightness;
    USound *PlasticCollisionSnd;
    USound *ClothCollisionSnd;
    AActor *Holder;

    virtual ~AESoftBodyActor() { ConditionalDestroy(); }
    virtual void PostLoad();                                    // 8: 0xa6dd0
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);   // 44: 0xa6580
    virtual FLOAT GetEnvironmentBrightness() const;             // 53: 0xa7620
    virtual FLOAT GetHDRBrightness() const;                     // 54: 0xa7640
    virtual void VirtualSlot166();  // 166
    virtual void VirtualSlot167(AActor *Other, const FVector &Momentum);  // 167
    virtual void VirtualSlot168(INT, INT, INT);  // 168
    virtual void VirtualSlot169(INT);  // 169

    // Functions that scripts call.
    void execSBBulletHit(FFrame &Stack, void *const Result);
    void execSBExplosionHit(FFrame &Stack, void *const Result);
    void execSBSlash(FFrame &Stack, void *const Result);
    void execRemoveAttach(FFrame &Stack, void *const Result);
    void execAttachPawn(FFrame &Stack, void *const Result);
    void execStepClimb(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AESoftBodyActor, L"Engine")
};

#endif // CAMPAIGN_SOFTBODY_SOFT_BODY_ACTOR_H
