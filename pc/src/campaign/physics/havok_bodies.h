// havok_bodies.h -- the physics objects that an actor can own: UEHkObject, UEHkRigidBody and UEHkSkeletalSystem
//
// The names of the classes and of their members are those of the script classes. The names of UHkLevelData's methods, of
// the listener's methods and of the free functions are invented.
#ifndef CAMPAIGN_PHYSICS_HAVOK_BODIES_H
#define CAMPAIGN_PHYSICS_HAVOK_BODIES_H

// The library defines the placement new first and without a guard.
#include "../lib/havok/hk_array.h"
#define __PLACEMENT_NEW_INLINE

#include "../actor/actor.h"
#include "../core/memory_allocator.h"
#include "../level/level.h"
#include "../lib/havok/entity_listener.h"
#include "../lib/havok/hk_world.h"
#include "../lib/havok/rigid_body.h"
#include "../lib/havok/world/world_listeners.h"
#include "../object/class.h"

extern UBOOL GIsEditor;

// One unit of the game in metres.
#define HAVOK_SCALE 0.01f

// Engine.EHkObject: 0x2c bytes
class UEHkObject : public UObject {
public:
    DWORD hkInitCalled : 1;                 // 0x28

    virtual ~UEHkObject() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(UEHkObject, L"Engine")
};

// Engine.EHkRigidBody: 0x7c bytes
class UEHkRigidBody : public UEHkObject {
public:
    AActor      *Owner;                     // 0x2c
    hkRigidBody *hkEntityPtr;               // 0x30
    FLOAT        hkMass;                    // 0x34
    FLOAT        hkFriction;                // 0x38
    FLOAT        hkRestitution;             // 0x3c
    FLOAT        hkLinearDamping;           // 0x40
    FLOAT        hkAngularDamping;          // 0x44
    FLOAT        hkExtraRadius;             // 0x48
    FVector      hkCenterOfMass;            // 0x4c
    DWORD        hkActive : 1;              // 0x58
    DWORD        hkKeyframed : 1;
    DWORD        hkStabilizedInertia : 1;
    BYTE         hkShapeType;               // 0x5c eHavokShapeType
    BYTE         hkShapeAxis;               // 0x5d eHavokAlignAxis
    FVector      hkShapeSize;               // 0x60
    INT          hkCollisionLayer;          // 0x6c
    INT          hkCollisionSystemGroup;    // 0x70
    INT          hkCollisionSubpartID;      // 0x74
    INT          hkCollisionSubpartIgnoreID;    // 0x78

    UEHkRigidBody() : hkEntityPtr(0) {}                                                     // 0x106f30
    virtual ~UEHkRigidBody() { ConditionalDestroy(); }

    void PostLoad();                                                                        // 0x107090
    void Serialize(FArchive &Ar);                                                           // 0x106cc0
    static void InternalConstructor(void *Place);                                           // 0x107170

    DECLARE_LAZY_CLASS_IN(UEHkRigidBody, L"Engine")
};

// Engine.EHkSkeletalSystem: 0x54 bytes
class UEHkSkeletalSystem : public UEHkObject {
public:
    AActor        *Owner;                   // 0x2c
    INT            RigidBodySystemFilterInfo;           // 0x30
    INT            RigidBodySystemNumber;               // 0x34
    INT            RigidBodyRootBoneIndex;              // 0x38
    INT            RigidBodyLastBoneIndex;              // 0x3c
    INT            CachedLastRigidBodyRootBoneIndex;    // 0x40
    INT            hkPhantom;                           // 0x44
    FStringNoInit  SkeletonPhysicsFile;                 // 0x48

    virtual ~UEHkSkeletalSystem() { ConditionalDestroy(); }

    void PostLoad();                                                                        // 0x108600

    DECLARE_LAZY_CLASS_IN(UEHkSkeletalSystem, L"Engine")
};

// A body of a ragdoll and the bone that it moves: 8 bytes.
struct FSkeletonBody {
    BYTE         Bone;
    hkRigidBody *Body;
};

struct FRagdollSystem;

// VIEW: part of the physics object of a level (Engine.HkLevelData)
class UHkLevelData : public UObject {
public:
    hkWorld *World;                         // 0x28
    BYTE     unk_2c[0x30];
    TArray<FRagdollSystem> Ragdolls;        // 0x5c, counted from 1 in UEHkSkeletalSystem

    void AddDynamicActor(AActor *Actor);                                                    // 0x8c760
    void RemoveDynamicActor(AActor *Actor);                                                 // 0x8c780
    void AddRagdollActor(AActor *Actor);                                                    // 0x8c7b0
    void RemoveRagdollActor(AActor *Actor);                                                 // 0x8c7d0
    void AddMovedActor(AActor *Actor);                                                      // 0x8c7e0
    void LimitRagdolls();                                                                   // 0x8ae80
    void SyncBonesToBodies(AActor *Actor);                                                  // 0x108db0
    void SyncBodiesToBones(AActor *Actor);                                                  // 0x109130
    void SetRagdollBone(hkRigidBody *Body, INT Bone, INT RagdollNumber);                    // 0x1b7e20
    hkRigidBody *FindRagdollBody(INT Bone, INT RagdollNumber);                              // 0x1b7f00
    hkRigidBody *FindRagdollBody(const TCHAR *BoneName, INT RagdollNumber);                 // 0x1b91f0
    void RemoveRagdoll(INT RagdollNumber);                                                  // 0x1b9fd0
};

// Tells an actor what its bodies meet: 0x10 bytes
class UnrealEntityListener : public hkEntityListener, public hkContactListener, public hkEntityActivationListener {
public:
    UnrealEntityListener(hkRigidBody *Body, AActor *InOwner);                               // 0x1b6d00
    UnrealEntityListener(TArray<FSkeletonBody> &Bodies, AActor *InOwner);                   // 0x1b6e10

    virtual void contactAdded(hkContactAddedEvent &event);
    virtual void contactRemoved(hkContactRemovedEvent &event);
    virtual void contactProcessed(hkContactProcessedEvent &event);

    AActor *Owner;                          // 0xc
};

// A place and a turn as the physics library keeps them, with lengths times Scale.
void GetHavokTransform(const FVector &Location, const FRotator &Rotation, FLOAT Scale, hkTransform &Result);    // 0xcc780

// VIEW: part of AActor, to be joined with actor/actor.h. The names are invented.
class AHavokActor : public AActor {
public:
    // The header has HavokInitActor and VirtualSlot32, slots 31 and 32, with other results. Retail sets one byte.
    bool InitBody(UBOOL bForceEditor);                                                      // 0x1079d0
    bool InitRagdoll();                                                                     // 0x10a190
    void DeactivateRagdoll();                                                               // 0x109810
};

// VIEW: part of hkEntity, to be joined with lib/havok/rigid_body.h. The names are invented.
class hkPlacedBody : public hkRigidBody {
public:
    // A fixed body in a world stays where it is.
    hkBool canBePlaced() const                                                              // 0x108450
    {
        if (m_isFixed && m_world) {
            return false;
        }
        return true;
    }
    void setTransform(const hkTransform &Transform)                                         // 0x108480
    {
        activateIfNeeded();
        if (!m_isFixed || !m_world) {
            m_motion->setTransform(Transform);
        }
    }
};

// The shape of a body carries the actor to which it belongs.
inline void SetShapeOwner(hkRigidBody *Body, AActor *Owner)
{
    const_cast<hkShape *>(Body->m_collidable.m_shape)->m_userData = (INT)Owner;
}

// The physics object of a level, which ULevel keeps as a plain object.
#define HAVOK_DATA(Level) ((UHkLevelData *)(Level)->unk_39a8)

#endif // CAMPAIGN_PHYSICS_HAVOK_BODIES_H
