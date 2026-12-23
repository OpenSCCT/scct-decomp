// primitive.h -- UPrimitive, the base of everything that has bounds and can be hit
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// UseCylinderCollision, GetEncroachExtent, GetEncroachCenter.
#ifndef VERSUS_LEVEL_PRIMITIVE_H
#define VERSUS_LEVEL_PRIMITIVE_H

#include "../object/object.h"
#include "../core/archive.h"
#include "../math/core_math.h"

struct FCheckResult;
class AActor;

// How an archive stores a box, with a flag that says whether it is valid, and a sphere.
FArchive &operator<<(FArchive &Ar, FBox &Box);              // 0x860d0
FArchive &operator<<(FArchive &Ar, FSphere &Sphere);        // 0x86060

// 0x50 bytes, as registered. The table at 0x30bae8 ends with slot 29. No text of the game or its
// editor has the names UseCylinderCollision, GetEncroachExtent and GetEncroachCenter. PointCheck
// and LineCheck return whether nothing was hit.
class UPrimitive : public UObject {
public:
    FBox    BoundingBox;            // +0x28
    FSphere BoundingSphere;         // +0x40

    UPrimitive() : BoundingBox(0), BoundingSphere(0) {}
    static void InternalConstructor(void *Mem);

    virtual ~UPrimitive();          // 0x97350
    virtual void Serialize(FArchive &Ar)                    // 0xaf360
    {
        UObject::Serialize(Ar);
        Ar << BoundingBox << BoundingSphere;
    }
    virtual UBOOL PointCheck(FCheckResult &Result, AActor *Owner, const FVector &Location,
                             const FVector &Extent, DWORD ExtraNodeFlags);
    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
                            const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                            DWORD TraceFlags);
    virtual FBox GetRenderBoundingBox(const AActor *Owner);
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);
    virtual FBox GetCollisionBoundingBox(const AActor *Owner) const;
    virtual UBOOL UseCylinderCollision(const AActor *Owner);
    virtual FVector GetEncroachExtent(AActor *Owner);
    virtual FVector GetEncroachCenter(AActor *Owner);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

#endif // VERSUS_LEVEL_PRIMITIVE_H
