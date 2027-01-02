// ai_controller_ways_around.cpp -- how AEAIController finds a way around what stands between it and its goal
#include "../../actor/actor.h"
#include "ai_controller_action_views.h"

// AEAIController::AvoidOnSide (0x2a9130) -- a way around what stands between two places, on one side only.
INT AEAIControllerView::AvoidOnSide(FVector &Point, FVector &From, FVector &To, INT &Count, UBOOL bLeft)
{
    INT Unused = 0;
    INT Result = AvoidObjects(Point, From, To, Unused, 0, 0, 0, 0);
    if (Result < 0 || bLastIsLeft != bLeft)
        return -1;
    Point = To;
    Point.Z = 0.0f;
    if (Point.X != From.X || Point.Y != From.Y || Point.Z != From.Z) {
        Result = AvoidObjects(Point, From, To, Unused, bLastIsLeft, LastAvoidObject, 0, 0);
        if (Result < 0 || bLastIsLeft != bLeft)
            return -1;
    }
    return Result;
}
