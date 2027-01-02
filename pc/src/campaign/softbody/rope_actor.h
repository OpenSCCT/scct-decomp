// rope_actor.h -- AERopeActor and the rope that it carries
#ifndef CAMPAIGN_SOFTBODY_ROPE_ACTOR_H
#define CAMPAIGN_SOFTBODY_ROPE_ACTOR_H

#include "../actor/actor.h"
#include "../level/primitive.h"
#include "soft_body_stream.h"

class AERopeActor;

// Whether each coordinate of two places differs by less than Tolerance. The name is invented.
UBOOL PointsAreNear(const FVector &A, const FVector &B, FLOAT Tolerance);   // 0x71480

// Engine.ERope: 34 virtual functions. Its member names are invented.
class UERope : public UPrimitive {
public:
    FVector              *Points;           // 0x54: the places where its links meet, one more than there are links
    INT                   NumLinks;         // 0x58
    FSoftBodyVertexStream VertexStream;     // 0x5c
    FRawIndexBuffer       IndexBuffer;      // 0x80

    UERope() { Points = 0; }                                                                // 0x1566b0
    UERope(INT InNumLinks)                                                                  // 0x156720
    {
        NumLinks = InNumLinks;
        AllocatePoints();
    }
    virtual ~UERope() { ConditionalDestroy(); }

    // Whether every link is short. The name follows AERopeActor::execIsRolledNative.
    UBOOL IsRolled() const
    {
        if (!Points)
            return 0;
        INT i;
        for (i = 0; i < NumLinks; i++) {
            if (!PointsAreNear(Points[i], Points[i + 1], 2.0f))
                break;
        }
        return i == NumLinks;
    }
    void AllocatePoints() { Points = (FVector *)GMalloc->Malloc((NumLinks + 1) * sizeof(FVector), L"UERope"); }
    void SetPoints(AERopeActor *Owner, const FVector *WorldPoints);                         // 0x1562d0
    void BuildRenderData(AERopeActor *Owner);                                               // 0x154e40

    virtual void PostLoad();                                                                // 8: 0x154b80
    virtual void Serialize(FArchive &Ar);                                                   // 10: 0x1567b0
    virtual FBox GetRenderBoundingBox(const AActor *Owner);                                 // 26: 0x154530
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);                           // 27: 0x154800
    virtual FBox GetCollisionBoundingBox(const AActor *Owner);                              // 28: 0x154b50
    virtual void VirtualSlot32();                                                           // 32: 0x154510
    virtual void VirtualSlot33();                                                           // 33: 0x156960

    DECLARE_LAZY_CLASS_IN(UERope, L"Engine")
};

// Engine.ERopeActor: 0x2c8 bytes, 166 virtual functions
class AERopeActor : public AActor {
public:
    UERope *Rope;
    FLOAT   Radius;
    FLOAT   scaleU;
    FLOAT   lengthV;
    INT     nbSeg;

    virtual ~AERopeActor() { ConditionalDestroy(); }
    virtual void Spawned();                                                                 // 51: 0xa6320
    void SetPoints(const FVector *WorldPoints);                                             // 0xa6150

    void execIsRolledNative(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AERopeActor, L"Engine")
};

#endif // CAMPAIGN_SOFTBODY_ROPE_ACTOR_H
