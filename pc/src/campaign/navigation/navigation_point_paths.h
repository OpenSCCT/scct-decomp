// navigation_point_paths.h -- ANavigationPoint with the functions that find and thin out its ways
//
// VIEW: the class of actor/info_points.h with the right parameters of the new virtual functions and with three more
// functions, to be joined with it. The names of the three are invented.
#ifndef CAMPAIGN_NAVIGATION_NAVIGATION_POINT_PATHS_H
#define CAMPAIGN_NAVIGATION_NAVIGATION_POINT_PATHS_H

#include "../actor/actor.h"

class APawn;
class UMesh;
class UReachSpec;

// Engine.NavigationPoint: 0x314 bytes
class ANavigationPoint : public AActor {
public:
    TArrayNoInit<UReachSpec *> PathList;
    FName ProscribedPaths[4];
    FName ForcedPaths[4];
    INT visitedWeight;
    INT bestPathWeight;
    ANavigationPoint *nextNavigationPoint;
    ANavigationPoint *nextOrdered;
    ANavigationPoint *prevOrdered;
    ANavigationPoint *previousPath;
    INT cost;
    INT ExtraCost;
    DWORD bEndPoint : 1;
    DWORD bSpecialCost : 1;
    DWORD taken : 1;
    DWORD bBlocked : 1;
    DWORD bPropagatesSound : 1;
    DWORD bOneWayPath : 1;
    DWORD bNeverUseStrafing : 1;
    DWORD startCrouched : 1;
    DWORD bAutoBuilt : 1;
    DWORD bSpecialMove : 1;
    DWORD bNoAutoConnect : 1;
    DWORD bNotBased : 1;
    DWORD bAutoPlaced : 1;
    DWORD bPathsChanged : 1;
    DWORD bLadderPoint : 1;
    DWORD bCoverPoint : 1;
    DWORD bDoorPoint : 1;
    DWORD bFindBaseOnBuild : 1;
    DWORD bIsLadderTop : 1;
    DWORD bSearchPoint : 1;
    DWORD bHidePoint : 1;
    DWORD bIgnoreAwarenessForAnim : 1;
    DWORD bDoNotUseAsHidePoint : 1;
    INT LadderID;
    FLOAT LastTimeCalculated;
    FLOAT LastTimeUsed;
    UMesh *StartMesh;

    DECLARE_LAZY_CLASS_IN(ANavigationPoint, L"Engine")

    virtual ~ANavigationPoint() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void Destroy();  // 9: 0x1896f0
    virtual void PostEditMove();  // 45: 0x1896d0
    virtual void Spawned();  // 51: 0x1896e0

    // New virtual functions, with their slots.
    // 166: how the way to another point stands: 0 open, 1 too far or behind, 2 ruled out by name
    virtual INT VirtualSlot166(ANavigationPoint *Nav);              // 0x189740
    // 167: finds the ways to all other points
    virtual void VirtualSlot167(APawn *Scout, UBOOL bOnlyChanged);  // 0x18a000
    virtual void VirtualSlot168(INT);  // 168: 0x95040
    virtual void VirtualSlot169();  // 169: 0x95050
    virtual void VirtualSlot170();  // 170: 0x189eb0
    virtual void VirtualSlot171();  // 171: 0x189880

    UBOOL HasOtherWay(UReachSpec *Path, INT Distance);              // 0x189a40
    void RemovePruned();                                            // 0x189db0
    INT PrunePaths();                                               // 0x189f00
};

// VIEW: part of APlayerStart, whose members stand in engine/load_map_views.h.
class APlayerStart : public ANavigationPoint {
public:
    virtual ~APlayerStart() { ConditionalDestroy(); }

    virtual void PostScriptDestroyed();                                     // 61: 0x189840
    virtual void VirtualSlot167(APawn *Scout, UBOOL bOnlyChanged);          // 167: 0x18a4b0
};

#endif // CAMPAIGN_NAVIGATION_NAVIGATION_POINT_PATHS_H
