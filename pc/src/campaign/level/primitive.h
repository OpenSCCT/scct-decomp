// primitive.h -- UPrimitive, the base of everything that has bounds and can be hit
#ifndef CAMPAIGN_LEVEL_PRIMITIVE_H
#define CAMPAIGN_LEVEL_PRIMITIVE_H

#include "../actor/actor.h"
#include "../core/archive.h"
#include "../object/object.h"
#include "check_result.h"

// How an archive stores a box, with a byte that says whether it holds anything, and a sphere.
inline FArchive &operator<<(FArchive &Ar, FVector &V) { return Ar << V.X << V.Y << V.Z; }
inline FArchive &operator<<(FArchive &Ar, FRotator &R) { return Ar << R.Pitch << R.Yaw << R.Roll; }
inline FArchive &operator<<(FArchive &Ar, FPlane &P) { return Ar << P.X << P.Y << P.Z << P.W; }
FArchive &operator<<(FArchive &Ar, FBox &Box);              // 0x724f0
FArchive &operator<<(FArchive &Ar, FColor &Color);          // 0x75010

// Engine.Primitive: 0x54 bytes, 32 virtual functions (table at 0x110c0b98). PointCheck and LineCheck return whether
// nothing was hit. The names from RebuildLighting on are invented; UModel makes its light maps anew in it.
class UPrimitive : public UObject {
public:
    FBox    BoundingBox;            // 0x28
    FSphere BoundingSphere;         // 0x44

    UPrimitive();                   // 0x732b0

    virtual ~UPrimitive() { ConditionalDestroy(); }
    virtual void Serialize(FArchive &Ar);                                                   // 10: 0x72710
    virtual UBOOL PointCheck(FCheckResult &Result, AActor *Owner, FVector Location,
                             FVector Extent, DWORD ExtraNodeFlags);                         // 24: 0x729a0
    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, FVector End, FVector Start,
                            FVector Extent, DWORD TraceFlags);                              // 25: 0x72bb0
    virtual FBox GetRenderBoundingBox(const AActor *Owner);                                 // 26: 0x72850
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);                           // 27: 0x728f0
    virtual FBox GetCollisionBoundingBox(const AActor *Owner);                              // 28: 0x72770
    virtual void RebuildLighting(AActor *Owner, UBOOL bOption);                             // 29: 0x73310
    virtual FVector GetEncroachExtent(AActor *Owner);                                       // 30: 0x72970
    virtual FVector GetEncroachCenter(AActor *Owner);                                       // 31: 0x72320

    DECLARE_LAZY_CLASS_IN(UPrimitive, L"Engine")
};

#endif // CAMPAIGN_LEVEL_PRIMITIVE_H
