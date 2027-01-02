// line_box_intersection.h -- a line against a box
#ifndef CAMPAIGN_STATIC_MESH_LINE_BOX_INTERSECTION_H
#define CAMPAIGN_STATIC_MESH_LINE_BOX_INTERSECTION_H

#include "../math/core_math.h"

// 0xb7d60: whether the way from Start to End goes through Box. End itself is not read.
inline UBOOL FLineBoxIntersection(const FBox &Box, const FVector &Start, const FVector &End, const FVector &Direction,
                                  const FVector &OneOverDirection)
{
    FVector Time;
    UBOOL Inside = 1;

    if (Start.X < Box.Min.X) {
        if (Direction.X <= 0.f)
            return 0;
        else {
            Inside = 0;
            Time.X = (Box.Min.X - Start.X) * OneOverDirection.X;
        }
    } else if (Start.X > Box.Max.X) {
        if (Direction.X >= 0.f)
            return 0;
        else {
            Inside = 0;
            Time.X = (Box.Max.X - Start.X) * OneOverDirection.X;
        }
    } else
        Time.X = 0.f;

    if (Start.Y < Box.Min.Y) {
        if (Direction.Y <= 0.f)
            return 0;
        else {
            Inside = 0;
            Time.Y = (Box.Min.Y - Start.Y) * OneOverDirection.Y;
        }
    } else if (Start.Y > Box.Max.Y) {
        if (Direction.Y >= 0.f)
            return 0;
        else {
            Inside = 0;
            Time.Y = (Box.Max.Y - Start.Y) * OneOverDirection.Y;
        }
    } else
        Time.Y = 0.f;

    if (Start.Z < Box.Min.Z) {
        if (Direction.Z <= 0.f)
            return 0;
        else {
            Inside = 0;
            Time.Z = (Box.Min.Z - Start.Z) * OneOverDirection.Z;
        }
    } else if (Start.Z > Box.Max.Z) {
        if (Direction.Z >= 0.f)
            return 0;
        else {
            Inside = 0;
            Time.Z = (Box.Max.Z - Start.Z) * OneOverDirection.Z;
        }
    } else
        Time.Z = 0.f;

    if (Inside)
        return 1;

    FLOAT MaxTime = Max(Max(Time.X, Time.Y), Time.Z);
    if (MaxTime >= 0.f && MaxTime <= 1.f) {
        FVector Hit = Start + Direction * MaxTime;
        if (Hit.X > Box.Min.X - 0.1f && Hit.X < Box.Max.X + 0.1f && Hit.Y > Box.Min.Y - 0.1f
            && Hit.Y < Box.Max.Y + 0.1f && Hit.Z > Box.Min.Z - 0.1f && Hit.Z < Box.Max.Z + 0.1f)
            return 1;
    }
    return 0;
}

#endif // CAMPAIGN_STATIC_MESH_LINE_BOX_INTERSECTION_H
