// primitive_checks.cpp -- UPrimitive: points and lines against the collision cylinder of an actor
#include "../actor/actor.h"
#include "../math/core_math.h"
#include "check_result.h"
#include "primitive.h"

// UPrimitive::PointCheck: whether a box lies outside the actor's collision cylinder. The name is that of the Versus
// function.
UBOOL UPrimitive::PointCheck(FCheckResult &Result, AActor *Owner, FVector Location, FVector Extent,
                             DWORD ExtraNodeFlags)
{
    if (!Owner) {
        return 1;
    }
    UBOOL bInside = Square(Owner->Location.Z - Location.Z) < Square(Owner->CollisionHeight + Extent.Z)
        && Square(Owner->Location.X - Location.X) + Square(Owner->Location.Y - Location.Y)
            < Square(Owner->CollisionRadius + Extent.X);
    if (bInside) {
        Result.Actor = Owner;
        Result.Normal = (Location - Owner->Location).SafeNormal();
        if (Result.Normal.Z < -0.5) {
            Result.Location = FVector(Location.X, Location.Y, Owner->Location.Z - Extent.Z);
        } else if (Result.Normal.Z > 0.5) {
            Result.Location = FVector(Location.X, Location.Y, Owner->Location.Z - Extent.Z);
        } else {
            Result.Location = Owner->Location - Extent.X * (Result.Normal * FVector(1, 1, 0)).SafeNormal()
                + FVector(0, 0, Location.Z);
        }
        return 0;
    }
    return 1;
}

// UPrimitive::LineCheck: where a box that moves from Start to End meets the actor's collision cylinder. The name is that
// of the Versus function.
UBOOL UPrimitive::LineCheck(FCheckResult &Result, AActor *Owner, FVector End, FVector Start, FVector Extent,
                            DWORD TraceFlags)
{
    if (!Owner) {
        return 1;
    }
    FVector NetExtent = Extent + FVector(Owner->CollisionRadius, Owner->CollisionRadius, Owner->CollisionHeight);

    // Both ends beyond the same side of the cylinder's box.
    if (Start.X > Owner->Location.X + NetExtent.X && End.X > Owner->Location.X + NetExtent.X) {
        return 1;
    }
    if (Start.X < Owner->Location.X - NetExtent.X && End.X < Owner->Location.X - NetExtent.X) {
        return 1;
    }
    if (Start.Y > Owner->Location.Y + NetExtent.Y && End.Y > Owner->Location.Y + NetExtent.Y) {
        return 1;
    }
    if (Start.Y < Owner->Location.Y - NetExtent.Y && End.Y < Owner->Location.Y - NetExtent.Y) {
        return 1;
    }
    FLOAT TopZ = Owner->Location.Z + NetExtent.Z;
    if (Start.Z > TopZ && End.Z > TopZ) {
        return 1;
    }
    FLOAT BottomZ = Owner->Location.Z - NetExtent.Z;
    if (Start.Z < BottomZ && End.Z < BottomZ) {
        return 1;
    }

    // Clip the line to the top and bottom planes.
    FLOAT EnterTime = 0.0f;
    FLOAT LeaveTime = 1.0f;
    if (Start.Z > TopZ && End.Z < TopZ) {
        FLOAT Time = (TopZ - Start.Z) / (End.Z - Start.Z);
        if (Time > EnterTime) {
            EnterTime = Max(EnterTime, Time);
            Result.Normal = FVector(0, 0, 1);
        }
    } else if (Start.Z < TopZ && End.Z > TopZ) {
        LeaveTime = Min(LeaveTime, (TopZ - Start.Z) / (End.Z - Start.Z));
    }
    if (Start.Z < BottomZ && End.Z > BottomZ) {
        FLOAT Time = (BottomZ - Start.Z) / (End.Z - Start.Z);
        if (Time > EnterTime) {
            EnterTime = Max(EnterTime, Time);
            Result.Normal = FVector(0, 0, -1);
        }
    } else if (Start.Z > BottomZ && End.Z < BottomZ) {
        LeaveTime = Min(LeaveTime, (BottomZ - Start.Z) / (End.Z - Start.Z));
    }
    if (EnterTime >= LeaveTime) {
        return 1;
    }

    // The line against the endless cylinder, as a quadratic in the time.
    FLOAT StartX = Start.X - Owner->Location.X;
    FLOAT StartY = Start.Y - Owner->Location.Y;
    FLOAT DeltaX = End.X - Start.X;
    FLOAT DeltaY = End.Y - Start.Y;
    FLOAT A = DeltaX * DeltaX + DeltaY * DeltaY;
    FLOAT B = 2.0f * (StartX * DeltaX + StartY * DeltaY);
    FLOAT C = StartX * StartX + StartY * StartY - Square(NetExtent.X);
    FLOAT Discriminant = B * B - 4.0f * A * C;

    // Already inside: blocked only when it moves further in.
    if (C < 1.0f && Start.Z > BottomZ && Start.Z < TopZ) {
        if (((End - Start) * FVector(1, 1, 0) | (Start - Owner->Location)) < -0.1f) {
            Result.Time = 0.0f;
            Result.Location = Start;
            Result.Normal = ((Start - Owner->Location) * FVector(1, 1, 0)).SafeNormal();
            Result.Actor = Owner;
            Result.Primitive = 0;
            if (Owner->Skins.Num()) {
                Result.Material = Owner->Skins(0);
            } else {
                Result.Material = 0;
            }
            return 0;
        }
        return 1;
    }

    if (Discriminant < 0.0f) {
        return 1;
    }
    if (A < Square(0.0001f)) {
        if (C > 0.0f) {
            return 1;
        }
    } else {
        Discriminant = appSqrt(Discriminant);
        FLOAT Scale = 0.5 / A;
        LeaveTime = Min(LeaveTime, (Discriminant - B) * Scale);
        FLOAT Time = -(Discriminant + B) * Scale;
        if (Time > EnterTime) {
            EnterTime = Time;
            Result.Normal = Start + (End - Start) * EnterTime - Owner->Location;
            Result.Normal.Z = 0.0f;
            Result.Normal.Normalize();
        }
        if (EnterTime >= LeaveTime) {
            return 1;
        }
    }
    Result.Time = Clamp(EnterTime - 0.001f, 0.0f, 1.0f);
    Result.Location = Start + (End - Start) * Result.Time;
    Result.Actor = Owner;
    Result.Primitive = 0;
    return 0;
}
