// model_hull_check.h -- FModelHullCheck, what the cylinder checks of a UModel share
#ifndef CAMPAIGN_COLLISION_MODEL_HULL_CHECK_H
#define CAMPAIGN_COLLISION_MODEL_HULL_CHECK_H

#include "../actor/actor.h"
#include "../level/check_result.h"
#include "../level/model.h"

#define INDEX_NONE (-1)

// The bits of a hull item and of the sides a hull plane faces. The names are invented.
enum {
    MAX_HULL_PLANES = 64,
    HULL_FLIPPED    = 0x40000000,
    HULLSIDE_Left   = 0x01,         // the normal has a negative X
    HULLSIDE_Right  = 0x02,
    HULLSIDE_Back   = 0x04,
    HULLSIDE_Front  = 0x08,
    HULLSIDE_Down   = 0x10,
    HULLSIDE_Up     = 0x20
};

// FModelHullCheck: the convex hull of a leaf, seen from the world. The names here are those of Versus and invented.
// VIEW: the same class stands in model_checks.cpp, to be joined with it.
class FModelHullCheck {
public:
    FCheckResult *Hit;                      // 0x000
    UModel       *Model;                    // 0x004
    AActor       *Owner;                    // 0x008
    FCoords       Coords;                   // 0x00c
    FVector       Extent;                   // 0x03c
    DWORD         ExtraNodeFlags;           // 0x048
    INT           NumHullPlanes;            // 0x04c
    FVector       HitNormal;                // 0x050
    INT           iHitNode;                 // 0x05c
    FBox          HullBox;                  // 0x060
    FLOAT         T0;                       // 0x07c
    FLOAT         T1;                       // 0x080
    FPlane        HullPlanes[MAX_HULL_PLANES];      // 0x084
    DWORD         HullPlaneSides[MAX_HULL_PLANES];  // 0x484
    INT          *HullItems;                // 0x584

    FModelHullCheck(FCheckResult &InHit, UModel *InModel, AActor *InOwner, FVector InExtent,
                    DWORD InExtraNodeFlags);        // 0x185d50
    void SetupHull(const FBspNode &Node);           // 0x185e00
};

#endif // CAMPAIGN_COLLISION_MODEL_HULL_CHECK_H
