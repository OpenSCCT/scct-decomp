// primitive_bounds.cpp -- the boxes and the sphere around a primitive
#include "../actor/actor.h"
#include "primitive.h"

// UPrimitive::GetCollisionBoundingBox: the box around the collision cylinder of the actor, or that of the primitive
FBox UPrimitive::GetCollisionBoundingBox(const AActor *Owner)
{
    if (Owner) {
        FVector Extent(Owner->CollisionRadius + 1.0f, Owner->CollisionRadius + 1.0f, Owner->CollisionHeight + 1.0f);
        return FBox(Owner->Location - Extent, Owner->Location + Extent);
    }
    return BoundingBox;
}

// UPrimitive::GetRenderBoundingBox: the same box around the origin, or that of the primitive
FBox UPrimitive::GetRenderBoundingBox(const AActor *Owner)
{
    if (Owner) {
        FVector Extent(Owner->CollisionRadius + 1.0f, Owner->CollisionRadius + 1.0f, Owner->CollisionHeight + 1.0f);
        return FBox(-Extent, Extent);
    }
    return BoundingBox;
}

// UPrimitive::GetRenderBoundingSphere: the sphere around the collision cylinder, or that of the primitive
FSphere UPrimitive::GetRenderBoundingSphere(const AActor *Owner)
{
    if (Owner)
        return FSphere(GDefaultVector, appSqrt(Square(Owner->CollisionRadius) + Square(Owner->CollisionHeight)));
    return BoundingSphere;
}

// UPrimitive::GetEncroachExtent: half the size of the box that the actor must not push into others
FVector UPrimitive::GetEncroachExtent(AActor *Owner)
{
    return FVector(Owner->CollisionRadius, Owner->CollisionRadius, Owner->CollisionHeight);
}
