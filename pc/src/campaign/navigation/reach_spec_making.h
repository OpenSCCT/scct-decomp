// reach_spec_making.h -- UReachSpec with the functions that make and measure a way
//
// VIEW: the class of reach_spec.h with more functions, to be joined with it. The names of the members and of the
// functions are invented: each follows what the functions do with it.
#ifndef CAMPAIGN_NAVIGATION_REACH_SPEC_MAKING_H
#define CAMPAIGN_NAVIGATION_REACH_SPEC_MAKING_H
#define CAMPAIGN_NAVIGATION_REACH_SPEC_H

#include "../object/object.h"

class APawn;
class ANavigationPoint;
struct FPlane;

// What a pawn has to be able to do to take a way. The names are invented, and so are the colours' meanings.
enum EReachFlags {
    REACH_Flag2 = 0x002,
    REACH_Flag8 = 0x008,
    REACH_Flag10 = 0x010,
    REACH_Flag20 = 0x020,
    REACH_Flag40 = 0x040,
    REACH_Flag80 = 0x080,
    REACH_Flag100 = 0x100,
    REACH_Flag400 = 0x400,
    REACH_Flag800 = 0x800
};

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

    virtual ~UReachSpec() { ConditionalDestroy(); }

    UBOOL       operator==(const UReachSpec &Other);        // 0x1ed840
    FPlane      GetColor();                                 // 0x1ed8a0
    UReachSpec *Combine(const UReachSpec &Next);            // 0x1ed9e0
    UBOOL       Measure(APawn *Scout);                      // 0x1edae0
    UBOOL       PlaceScout(APawn *Scout);                   // 0x1edca0

    DECLARE_LAZY_CLASS_IN(UReachSpec, L"Engine")
};

#endif // CAMPAIGN_NAVIGATION_REACH_SPEC_MAKING_H
