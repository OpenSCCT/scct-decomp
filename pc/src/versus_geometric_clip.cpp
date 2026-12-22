// versus_geometric_clip.cpp -- cutting a segment to a box
//
// The geometric elements test boxes by clipping their own segments to them.

#include "versus_geometric_tree.h"

inline FLOAT Abs(FLOAT A) { return A >= 0 ? A : -A; }

// ClipToPlane
// Cuts a segment at one face of a box. Sign says which side of the face is kept. Fails when
// nothing is left.
UBOOL ClipToPlane(FVector &Start, FVector &End, INT Axis, FLOAT Sign, FLOAT Plane)
{
    FLOAT StartDistance = ((&Start.X)[Axis] - Plane) * Sign;
    FLOAT EndDistance = ((&End.X)[Axis] - Plane) * Sign;
    UBOOL bStartIn = StartDistance <= 0.f;
    UBOOL bEndIn = EndDistance <= 0.f;
    if (bStartIn ^ bEndIn) {
        if (bStartIn) {
            FLOAT Part = Abs(EndDistance) / (Abs(StartDistance) + Abs(EndDistance));
            FVector Delta;
            Delta = Start - End;
            Delta *= Part;
            End = Delta + End;
        } else {
            FLOAT Part = Abs(StartDistance) / (Abs(StartDistance) + Abs(EndDistance));
            FVector Delta;
            Delta = End - Start;
            Delta *= Part;
            Start = Delta + Start;
        }
        return 1;
    }
    if (bStartIn && bEndIn)
        return 1;
    return 0;
}

// ClipToBox
// Gives the part of a segment inside a box: 0 for none, 1 for the whole segment, 2 for a part.
INT ClipToBox(const FVector &Start, const FVector &End, FVector &OutStart, FVector &OutEnd,
    const FVector &Min, const FVector &Max)
{
    INT BelowX = 0;
    INT AboveX = 0;
    INT BelowY = 0;
    INT AboveY = 0;
    INT BelowZ = 0;
    INT AboveZ = 0;
    OutStart = Start;
    OutEnd = End;
    if (OutStart.X < Min.X)
        BelowX++;
    if (OutStart.X > Max.X)
        AboveX++;
    if (OutStart.Y < Min.Y)
        BelowY++;
    if (OutStart.Y > Max.Y)
        AboveY++;
    if (OutStart.Z < Min.Z)
        BelowZ++;
    if (OutStart.Z > Max.Z)
        AboveZ++;
    if (OutEnd.X < Min.X)
        BelowX++;
    if (OutEnd.X > Max.X)
        AboveX++;
    if (OutEnd.Y < Min.Y)
        BelowY++;
    if (OutEnd.Y > Max.Y)
        AboveY++;
    if (OutEnd.Z < Min.Z)
        BelowZ++;
    if (OutEnd.Z > Max.Z)
        AboveZ++;
    if (BelowX + AboveX + BelowY + AboveY + BelowZ + AboveZ == 0)
        return 1;
    if (BelowX == 2 || AboveX == 2 || BelowY == 2 || AboveY == 2 || BelowZ == 2 || AboveZ == 2)
        return 0;
    if (BelowX && !ClipToPlane(OutStart, OutEnd, 0, -1.f, Min.X))
        return 0;
    if (AboveX && !ClipToPlane(OutStart, OutEnd, 0, 1.f, Max.X))
        return 0;
    if (BelowY && !ClipToPlane(OutStart, OutEnd, 1, -1.f, Min.Y))
        return 0;
    if (AboveY && !ClipToPlane(OutStart, OutEnd, 1, 1.f, Max.Y))
        return 0;
    if (BelowZ && !ClipToPlane(OutStart, OutEnd, 2, -1.f, Min.Z))
        return 0;
    if (AboveZ && !ClipToPlane(OutStart, OutEnd, 2, 1.f, Max.Z))
        return 0;
    return 2;
}

// Scaffolding for the link, not part of the unit.
void Driver_GeometricClip(FVector *V, INT *Results)
{
    Results[0] = ClipToBox(V[0], V[1], V[2], V[3], V[4], V[5]);
    Results[1] = ClipToBox(V[6], V[7], V[8], V[9], V[10], V[11]);
}
