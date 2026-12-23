// sbase_pawn_shl_start.cpp -- finds where a pawn can stand to hoist itself on to one ledge
#define VERSUS_SCALE_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_PLUS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_SQUARED_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#include "../../math/core_math.h"

#include "../objects/ledge_types.h"

// FAKEMATCH: the originals are operator+ and operator-, which the link inlined at these places.
inline FVector Add(const FVector &A, const FVector &B)
{
    return FVector(A.X + B.X, A.Y + B.Y, A.Z + B.Z);
}

inline FVector Subtract(const FVector &A, const FVector &B)
{
    return FVector(A.X - B.X, A.Y - B.Y, A.Z - B.Z);
}

// The length of a vector seen from above.
inline FLOAT GetSize2D(const FVector &V)
{
    return appSqrt(V.X * V.X + V.Y * V.Y);
}

// The distance between two points seen from above.
inline FLOAT GetDistance2D(const FVector &A, const FVector &B)
{
    return GetSize2D(FVector(A.X - B.X, A.Y - B.Y, 0.0f));
}

// ASBasePawn::FindSHLStart: where the pawn can stand to hoist itself on to Ledge, and the direction
// it faces there. The pawn has to be no more than 250 units from the line of the ledge, seen from
// above, and no more than about 134 units past either of its ends. Name invented.
UBOOL ASBasePawn::FindSHLStart(FGeometricElement *Ledge, FVector &Start, FVector &Direction,
                               UBOOL bThroughPawns)
{
    if (Ledge && Ledge->GetKind() == GE_Ledge
        && Square(((FLedgeElement *)Ledge)->Start.Z - ((FLedgeElement *)Ledge)->End.Z) < 225.0f) {
        FLOAT Height = ((FLedgeElement *)Ledge)->Start.Z - Location.Z + CollisionHeight;
        if (Height > 502.0f && Height < 512.0f) {
            FVector First, Second;
            Ledge->GetEnds(First, Second);
            FVector Position = Location;
            First.Z = 0.0f;
            Second.Z = 0.0f;
            Position.Z = 0.0f;
            FVector Along = Subtract(Second, First);
            FVector ToEnd = Subtract(Second, Position);
            FVector Normal(-Along.Y, Along.X, 0.0f);
            Normal /= Along.Size();
            FLOAT Side = Normal | ToEnd;
            FLOAT Reach = Along | ToEnd;
            if (Side > -250.0f && Side < 250.0f && Reach > -18086.0f
                && Reach < Along.SizeSquared() + 18086.0f) {
                FVector Closest;
                ClosestPointOnSegment(Closest, Location, ((FLedgeElement *)Ledge)->Start,
                    ((FLedgeElement *)Ledge)->End);
                if (GetSize2D(((FLedgeElement *)Ledge)->Start
                    - ((FLedgeElement *)Ledge)->End) < 192.0f)
                    Closest = ((FLedgeElement *)Ledge)->Start
                        + GetSize2D(((FLedgeElement *)Ledge)->Start - ((FLedgeElement *)Ledge)->End)
                        * 0.5
                        * (((FLedgeElement *)Ledge)->End
                            - ((FLedgeElement *)Ledge)->Start).SafeNormalInPlace();
                if (GetDistance2D(Closest, ((FLedgeElement *)Ledge)->Start) < CollisionRadius)
                    Closest = ((FLedgeElement *)Ledge)->Start
                        + CollisionRadius
                            * (((FLedgeElement *)Ledge)->End
                            - ((FLedgeElement *)Ledge)->Start).SafeNormalInPlace();
                if (GetDistance2D(Closest, ((FLedgeElement *)Ledge)->End) < CollisionRadius)
                    Closest = ((FLedgeElement *)Ledge)->End
                        + CollisionRadius
                            * (((FLedgeElement *)Ledge)->Start
                            - ((FLedgeElement *)Ledge)->End).SafeNormalInPlace();

                FVector Facing;
                {
                    FVector Edge = ((FLedgeElement *)Ledge)->End - ((FLedgeElement *)Ledge)->Start;
                    Facing.X = -Edge.Y;
                    Facing.Y = Edge.X;
                    Facing.Z = 0.0f;
                }
                Facing.Normalize();
                Facing = (Facing | (((FLedgeElement *)Ledge)->End
                    - Location).SafeNormalInPlace()) < 0.0f
                    ? Facing : -Facing;

                FLOAT Radius = CollisionRadius;
                FLOAT Height = CollisionHeight;
                FVector Point = Subtract(Add(Closest, Facing * (Radius + 10.0f)),
                                         506.0f * GMath_UnitZ);
                Point.Z = ((FLedgeElement *)Ledge)->Start.Z - 510.0f + Height;
                if (FindReachableHoist(Ledge, Point, Facing, bThroughPawns)) {
                    Start = Point;
                    Direction = Facing;
                    return 1;
                }
                Facing = -Facing;
                Point = Subtract(Add(Closest, Facing * (Radius + 10.0f)),
                                 506.0f * GMath_UnitZ);
                Point.Z = ((FLedgeElement *)Ledge)->Start.Z - 510.0f + Height;
                if (FindReachableHoist(Ledge, Point, Facing, bThroughPawns)) {
                    Start = Point;
                    Direction = Facing;
                    return 1;
                }
            }
        }
    }
    return 0;
}
