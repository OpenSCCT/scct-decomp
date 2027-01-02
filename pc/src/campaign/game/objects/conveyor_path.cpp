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
