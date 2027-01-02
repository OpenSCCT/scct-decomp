// ai_controller_path_lengths.cpp -- how AEAIController measures its way to the goal
#include "ai_controller_action_views.h"

// AEAIController::GoalDistanceOnPath (0x2aed80) -- how far the goal is on the way to it.
FLOAT AEAIControllerView::GoalDistanceOnPath()
{
    if (m_bFollowWall) {
        FLOAT Distance = 0.0f;
        for (INT i = 1; i < m_vFollowWallPath.Num(); i++) {
            if (i == 1)
                Distance += (m_vFollowWallPath(i) - EPawn->Location).Size2D();
            else
                Distance += (m_vFollowWallPath(i) - m_vFollowWallPath(i - 1)).Size2D();
        }
        return Distance;
    }
    TArray<FVector> Points;
    return GetPathLength(EPawn->Location, AdjustedDestination, ForcedPath, Points, 0);
}
