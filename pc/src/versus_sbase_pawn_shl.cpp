// versus_sbase_pawn_shl.cpp -- finds where a pawn can stand to hoist itself on to a high ledge
#include "versus_sbase_ledge_types.h"

// ASBasePawn::CheckIfCanStartSHL: the point under the nearest reachable ledge, the direction the
// pawn faces there and the ends of the ledge.
UBOOL ASBasePawn::CheckIfCanStartSHL(FVector &Start, FVector &Direction, FVector &LedgeStart,
                                     FVector &LedgeEnd, UBOOL bThroughPawns)
{
    FVector CurrentStart, CurrentDirection, NextStart, NextDirection;
    FGeometricElement *Current = 0;
    FGeometricElement *Next = 0;
    {
        FVector ArmsZone = m_CurrentArmsZone;
        FLOAT ArmsRadius = m_CurrentArmsRadius;
        m_CurrentArmsZone = FVector(0.0f, 0.0f, 512.0f - CollisionHeight);
        m_CurrentArmsRadius = 150.0f;
        FindClimbables(Current, Next);
        m_CurrentArmsZone = ArmsZone;
        m_CurrentArmsRadius = ArmsRadius;
    }

    if (Current) {
        if (FindSHLStart(Current, CurrentStart, CurrentDirection, bThroughPawns)) {
            Start = CurrentStart;
            Direction = CurrentDirection;
            LedgeStart = ((FLedgeElement *)Current)->Start;
            LedgeEnd = ((FLedgeElement *)Current)->End;
            if (Next) {
                if (FindSHLStart(Next, NextStart, NextDirection, bThroughPawns)) {
                    if (Square(CurrentStart.X - Location.X) + Square(CurrentStart.Y - Location.Y)
                        > Square(NextStart.X - Location.X) + Square(NextStart.Y - Location.Y)) {
                        Start = NextStart;
                        Direction = NextDirection;
                        LedgeStart = ((FLedgeElement *)Next)->Start;
                        LedgeEnd = ((FLedgeElement *)Next)->End;
                    }
                }
            }
            return 1;
        }
    }
    if (Next) {
        if (FindSHLStart(Next, NextStart, NextDirection, bThroughPawns)) {
            Start = NextStart;
            Direction = NextDirection;
            LedgeStart = ((FLedgeElement *)Next)->Start;
            LedgeEnd = ((FLedgeElement *)Next)->End;
            return 1;
        }
    }
    return 0;
}
