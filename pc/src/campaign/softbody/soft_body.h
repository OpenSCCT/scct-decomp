// soft_body.h -- UESoftBody, cloth and ropes as particles held together by links
//
// The class is native only: no script package declares it and only its name is known. The names of its members
// and functions follow the script members of AESoftBodyActor that they are copied from. Where there is none they
// are named after what the code does with them, mostly as in the Versus sources, and are invented.
#ifndef CAMPAIGN_SOFTBODY_SOFT_BODY_H
#define CAMPAIGN_SOFTBODY_SOFT_BODY_H

#include "../core/archive.h"
#include "../core/array_archive.h"
#include "../core/containers.h"
#include "../level/primitive.h"
#include "../render/scene_node.h"
#include "soft_body_actor.h"
#include "soft_body_stream.h"

class FRenderInterface;
class UMaterial;
struct FDynamicLightLink;

// One mass point: 0x48 bytes.
struct FESBParticle {
    enum {
        FIXED = 1,              // stays where it is
        TWIN = 4                // has a twin that it moves with
    };

    DWORD   Flags;
    FVector Location;           // 0x4: in the space of the actor
    FVector OldLocation;        // 0x10
    FVector Acceleration;       // 0x1c
    FVector WindForce;          // 0x28
    FVector Force;              // 0x34: what the next step adds
    FLOAT   U;                  // 0x40
    FLOAT   V;                  // 0x44

    FESBParticle() {}
    FESBParticle(DWORD InFlags, const FVector &InLocation, FLOAT InU, FLOAT InV)
        : Flags(InFlags), Location(InLocation), OldLocation(InLocation), U(InU), V(InV)
    {
        Acceleration = WindForce = Force = FVector(0, 0, 0);
    }

    UBOOL IsFixed() const { return Flags & FIXED; }
    UBOOL operator==(const FESBParticle &Other) const
    {
        return Flags == Other.Flags && Location == Other.Location && U == Other.U && V == Other.V;
    }
    friend FArchive &operator<<(FArchive &Ar, FESBParticle &P)
    {
        return Ar << P.Flags << P.Location << P.OldLocation << P.Acceleration << P.WindForce << P.Force << P.U
                  << P.V;
    }
};

// A link that holds two particles at a distance. Two links are the same when they join the same particles.
struct FESBLink {
    INT   A;
    INT   B;
    FLOAT Length;

    FESBLink() {}
    FESBLink(INT InA, INT InB, FLOAT InLength) : A(InA), B(InB), Length(InLength) {}

    UBOOL operator==(const FESBLink &Other) const { return A == Other.A && B == Other.B; }
    friend FArchive &operator<<(FArchive &Ar, FESBLink &Link) { return Ar << Link.A << Link.B << Link.Length; }
};

// An actor near the body, with its velocity and the place it moves to in the body's space.
struct FESBCollider {
    AActor *Actor;
    FVector Location;
    FVector Velocity;

    FESBCollider() {}
    FESBCollider(AActor *InActor, const FVector &InLocation, const FVector &InVelocity)
        : Actor(InActor), Location(InLocation), Velocity(InVelocity) {}
};

// Engine.ESoftBody: at least 0x1fc bytes, 66 virtual functions (table at 0x110d71f8)
class UESoftBody : public UPrimitive {
public:
    // What SelectedIndex counts in.
    enum ECollisionKind { COLLISION_None, COLLISION_Plane, COLLISION_Box, COLLISION_Sphere };

    INT                   Version;              // 0x54: of the format that Serialize reads
    AESoftBodyActor      *Owner;                // 0x58
    FBox                  Bounds;               // 0x5c: around the particles
    FRotator              OldOwnerRotation;     // 0x78
    FVector               OldOwnerLocation;     // 0x84
    TArray<FESBParticle>  Particles;            // 0x90
    TArray<FESBLink>      Links;                // 0x9c
    TArray<FPlane>        CollisionPlanes;      // 0xa8
    TArray<FBox>          CollisionBoxes;       // 0xb4
    TArray<FSphere>       CollisionSpheres;     // 0xc0
    TArray<FSBAttachment> Attachments;          // 0xcc
    TArray<FSBTwinEdit>   ExtraTwins;           // 0xd8: pairs of particles that move as one
    TArray<FSBTwinEdit>   Twins;                // 0xe4
    FVector               Gravity;              // 0xf0
    FVector               WindMin;              // 0xfc
    FVector               WindMax;              // 0x108
    FLOAT                 WindUScale;           // 0x114
    FLOAT                 WindVScale;           // 0x118
    FLOAT                 WindUPan;             // 0x11c
    FLOAT                 WindVPan;             // 0x120
    UBOOL                 bCollideActors;       // 0x124
    UBOOL                 bAttachPreferX;       // 0x128
    UBOOL                 bAttachFlipZ;         // 0x12c
    UBOOL                 bPillsTest;           // 0x130
    UBOOL                 bGravityInWorld;      // 0x134
    FLOAT                 Friction;             // 0x138
    FLOAT                 CollRepulse;          // 0x13c
    INT                   NumIterations;        // 0x140
    INT                   NumNormalizeIterations;   // 0x144
    INT                   CollSubDiv;           // 0x148
    FLOAT                 DragForce;            // 0x14c
    FLOAT                 HitDamping;           // 0x150
    FLOAT                 WindPhaseU;           // 0x154
    FLOAT                 WindPhaseV;           // 0x158
    INT                   SelectedIndex;        // 0x15c: what the editor has picked
    INT                   SelectedKind;         // 0x160
    TArray<FESBCollider>  Colliders;            // 0x164
    FLOAT                 LastRenderTime;       // 0x170: when the body was drawn last
    FLOAT                 DeltaTime;            // 0x174
    FLOAT                 OldDeltaTime;         // 0x178
    FMatrix               WorldToLocal;         // 0x17c
    FMatrix               LocalToWorld;         // 0x1bc

    UESoftBody();                                                                           // 0x153050
    UESoftBody(AActor *InOwner);                                                            // 0x153180
    virtual ~UESoftBody() { ConditionalDestroy(); }

    virtual void Serialize(FArchive &Ar);                                                   // 10: 0x153670
    virtual FBox GetRenderBoundingBox(const AActor *Actor);                                 // 26: 0x14b460
    virtual FSphere GetRenderBoundingSphere(const AActor *Actor);                           // 27: 0x14c4a0
    virtual FBox GetCollisionBoundingBox(const AActor *Actor);                              // 28: 0x14ed30

    // The names of the slots 32 and 34 are invented. What unk1 and unk2 are is not known.
    virtual void Render(FDynamicActor *Actor, FLevelSceneNode *SceneNode, void *unk1, FDynamicLightLink *Lights,
                        void *unk2, FRenderInterface *RI, INT Option);                      // 32: 0x1514a0
    virtual void BuildRenderData();                                                         // 33: 0x153150
    virtual void RenderStreams(FSoftBodyVertexStream &Vertices, FRawIndexBuffer &Indices, FDynamicActor *Actor,
                               const FMatrix &LocalToWorld, FLevelSceneNode *SceneNode, void *unk1,
                               FDynamicLightLink *Lights, void *unk2, FRenderInterface *RI, UMaterial *Material,
                               INT Option);                                                 // 34: 0x153d60
    virtual void InitFromOwner();                                                           // 35: 0x14b500
    virtual void SerializeStreams(FArchive &Ar);                                            // 36: 0x14b4f0
    virtual void UpdateIfRendered();                                                        // 37: 0x14b480
    virtual void Update();                                                                  // 38: 0x14eda0
    virtual void GatherColliders();                                                         // 39: 0x1532f0
    virtual void UpdateWind();                                                              // 40: 0x14c4d0
    virtual void AddInertia();                                                              // 41: 0x14c960
    virtual void AccumulateForces();                                                        // 42: 0x14cb60
    virtual void MoveParticles();                                                           // 43: 0x14cc80
    virtual void SatisfyConstraints();                                                      // 44: 0x14b4b0
    virtual void MergeTwins();                                                              // 45: 0x14ce20
    virtual void VirtualSlot46();                                                           // 46: 0x14eee0
    virtual UBOOL CollideParticle(INT Index, INT ColliderIndex, FLOAT Radius, FLOAT Height); // 47: 0x14cec0
    virtual UBOOL CollideLink(INT A, INT B, INT ColliderIndex, FLOAT Radius, FLOAT Height); // 48: 0x14d010
    virtual void NormalizeLinks();                                                          // 49: 0x14d480
    virtual void CollideWithPrimitives();                                                   // 50: 0x14d6a0
    virtual void UpdateAttachments();                                                       // 51: 0x150160
    virtual void AddImpulse(INT Index, const FVector &Impulse);                             // 52: 0x14e1c0
    virtual void HitAttachedActor(AActor *Actor, const FVector &Momentum);                  // 53: 0x14e220
    virtual void BulletHit(const FVector &Momentum);                                        // 54: 0x153160
    virtual void ExplosionHit(const FVector &Location, INT Option);                         // 55: 0x14e7c0
    virtual void Slash(const FVector &Location);                                            // 56: 0x1523f0
    virtual void RemoveSelectedCollision();                                                 // 57: 0x152000
    virtual void SelectCollision(INT Index, INT Kind);                                      // 58: 0x14b510
    virtual void ClearSelection();                                                          // 59: 0x14b530
    virtual void MoveSelectedCollision(const FVector &Delta, const FRotator &Rotation, UBOOL bResize); // 60: 0x14e340
    virtual void VirtualSlot61(INT, INT, INT, INT);                                         // 61: 0x153170
    virtual void AddParticle(DWORD Flags, const FVector &Location, FLOAT U, FLOAT V, UBOOL bAllowDuplicate);
                                                                                            // 62: 0x153510
    virtual void AddLink(INT A, INT B, FLOAT Length);                                       // 63: 0x153580
    virtual void Attach(AActor *Actor, INT Hook, INT TargetX, INT TargetZ);                 // 64: 0x1535f0
    virtual void RemoveAttach(AActor *Actor);                                               // 65: 0x151f40

    static void MergeTwin(FESBParticle &A, FESBParticle &B);                                // 0x14ccf0

    DECLARE_LAZY_CLASS_IN(UESoftBody, L"Engine")
};

// How long a body goes on moving after it was drawn, in seconds. The name is invented.
extern FLOAT GSoftBodyRenderTimeout;    // 0x111b1f70
// How much the newest frame weighs in the smoothed frame time. The name is invented.
extern FLOAT GSoftBodyTimeWeight;       // 0x111b1f74
// The number of the format that Serialize writes. The name is invented.
extern INT GSoftBodyVersion;            // 0x111b1f78

#endif // CAMPAIGN_SOFTBODY_SOFT_BODY_H
