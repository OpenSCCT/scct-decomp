// conveyor_path.cpp -- AEConveyor: which way the belt runs, read from its triangle mesh
#include "../../math/quat_conversions.h"
#include "conveyor_belt.h"
#include "conveyor_nav_mesh.h"

// AEConveyor::IsInCircularPart (0x341fb0): whether the belt leads back to a triangle. It is 0 when the belt ends.
UBOOL AEConveyor::IsInCircularPart(INT iTri, UBOOL *pbResult)
{
    INT iCurrent = iTri;
    INT iNext = -1;
    *pbResult = 0;
    if (iTri != -1) {
        INT iCount = AssociatedNavMesh->NavMesh->Triangles.Num();
        UBOOL bFound = 0;
        for (INT i = 0; i < iCount; i++) {
            if (!GetNextTriangle(iCurrent, &iNext) || iNext == -1)
                return 0;
            if (iNext == iTri) {
                bFound = 1;
                break;
            }
            iCurrent = iNext;
        }
        if (bFound)
            *pbResult = 1;
        return 1;
    }
    return 0;
}

// VIEW: part of FRotator, to be joined with math/core_math.h. The name is invented.
struct FRotatorAngles : public FRotator {
    FRotator GetAngles() const;
};

// FRotatorAngles::GetAngles (0x3420b0): the sizes of the three angles, each below a full turn. Nothing calls it.
FRotator FRotatorAngles::GetAngles() const
{
    return FRotator(Abs(Pitch) % 65535, Abs(Yaw) % 65535, Abs(Roll) % 65535);
}

// AEConveyor::GetPreviousTriangle (0x342100): the triangle before this one on a belt that runs in a circle.
UBOOL AEConveyor::GetPreviousTriangle(INT iCurrentTriangle, INT *piPrevTri)
{
    INT iCurrent = iCurrentTriangle;
    INT iNext = -1;
    if (iCurrentTriangle == -1 || !piPrevTri)
        return 0;
    if (!FindPrevCache(iCurrentTriangle, piPrevTri)) {
        UBOOL bFound = 0;
        while (!bFound) {
            if (!GetNextTriangle(iCurrent, &iNext))
                return 0;
            if (iNext == iCurrentTriangle)
                bFound = 1;
            else if (iNext == -1)
                return 0;
            else
                iCurrent = iNext;
        }
        AddPrevCache(iCurrentTriangle, iCurrent);
        *piPrevTri = iCurrent;
    }
    return 1;
}

// AEConveyor::GetSpeedDirection (0x342180): which way the belt carries what lies at a place. poRotation gets the
// direction that stands on the belt.
UBOOL AEConveyor::GetSpeedDirection(FVector *poLocation, FVector *poSpeed, FVector *poRotation)
{
    INT iTri = -1;
    INT iPrev = -1;
    INT iNext = -1;
    if (poLocation && poSpeed && poRotation) {
        FVector Start = *poLocation + FVector(0, 0, 10.0f);
        FVector Point;
        if (AssociatedNavMesh->NavMesh->FindTriangle(NAME_None, Start, iTri, Point, -1, 1, 0, 0, 0x1001)) {
            if (bDirectional) {
                UENavMesh *Mesh = AssociatedNavMesh->NavMesh;
                const INT *Corners = (const INT *)&Mesh->Triangles(iTri);
                *poRotation = (Mesh->Vertices(Corners[1]) - Mesh->Vertices(Corners[0]))
                    ^ (Mesh->Vertices(Corners[2]) - Mesh->Vertices(Corners[0]));
                FVector Side = *poRotation ^ Rotation.Vector();
                *poSpeed = Side ^ *poRotation;
                poSpeed->Normalize();
                return 1;
            }
            AssociatedNavMesh->NavMesh->GetTriangleNormal(iTri, poRotation);
            UBOOL bCircular;
            if (IsInCircularPart(iTri, &bCircular) && GetNextTriangle(iTri, &iNext)) {
                if (bCircular) {
                    if (!GetPreviousTriangle(iTri, &iPrev))
                        return 0;
                } else if (!GetPreviousTriangleLinear(iTri, &iPrev)) {
                    iPrev = iTri;
                    iTri = iNext;
                    if (!GetNextTriangle(iTri, &iNext))
                        return 0;
                }
                INT EdgeBefore[2];
                INT EdgeAfter[2];
                AssociatedNavMesh->NavMesh->GetCommonEdge(iTri, iPrev, EdgeBefore);
                AssociatedNavMesh->NavMesh->GetCommonEdge(iTri, iNext, EdgeAfter);
                FVector Before = InterpolateVector(0.5f, AssociatedNavMesh->NavMesh->Vertices(EdgeBefore[0]),
                    AssociatedNavMesh->NavMesh->Vertices(EdgeBefore[1]));
                FVector After = InterpolateVector(0.5f, AssociatedNavMesh->NavMesh->Vertices(EdgeAfter[0]),
                    AssociatedNavMesh->NavMesh->Vertices(EdgeAfter[1]));
                *poSpeed = InterpolateVector(0.75f, After - Point, After - Before);
                poSpeed->Normalize();
                return 1;
            }
        }
    }
    return 0;
}
