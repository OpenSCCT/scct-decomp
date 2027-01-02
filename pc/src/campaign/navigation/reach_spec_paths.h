// reach_spec_paths.h -- UReachSpec as the navigation points use it
//
// VIEW: the class of reach_spec.h with more functions, to be joined with it. The names of the members and of the
// functions are invented: each follows what the functions do with it.
#ifndef CAMPAIGN_NAVIGATION_REACH_SPEC_PATHS_H
#define CAMPAIGN_NAVIGATION_REACH_SPEC_PATHS_H
#define CAMPAIGN_NAVIGATION_REACH_SPEC_H

#include "../object/object.h"

class APawn;
class ANavigationPoint;

// Engine.ReachSpec: 24 virtual functions.
class UReachSpec : public UObject {
public:
    INT               Distance;             // 0x28
    ANavigationPoint *Start;                // 0x2c
    ANavigationPoint *End;                  // 0x30
    INT               CollisionRadius;      // 0x34: the widest pawn that fits
    INT               CollisionHeight;      // 0x38
    INT               MoveFlags;            // 0x3c: what a pawn has to be able to do
    INT               MaxFallSpeed;         // 0x40
    BYTE              bPruned;              // 0x44: another way makes this one needless

    virtual ~UReachSpec() { ConditionalDestroy(); }

    void  Init();                                                                   // 0x1ed810
    UBOOL IsAsGoodAs(UReachSpec *Other);                                            // 0x1eda90
    UBOOL Define(ANavigationPoint *InStart, ANavigationPoint *InEnd, APawn *Scout); // 0x1edeb0

    DECLARE_LAZY_CLASS_IN(UReachSpec, L"Engine")
};

#endif // CAMPAIGN_NAVIGATION_REACH_SPEC_PATHS_H
