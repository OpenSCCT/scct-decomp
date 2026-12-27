// light.h -- ALight
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// ClampCoronaSize, ClampToRange.
#ifndef VERSUS_ACTOR_LIGHT_H
#define VERSUS_ACTOR_LIGHT_H

#include "actor.h"

// Engine.Light, 0x30c bytes
class ALight : public AActor {
public:
    virtual ~ALight();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual void ClampCoronaSize(FLOAT &Radius, FLOAT &Height);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void ClampToRange(FLOAT &A, FLOAT &B);

    FLOAT MinCoronaSize;
    FLOAT MaxCoronaSize;
    FLOAT CoronaRotation;
    FLOAT CoronaRotationOffset;
    BITFIELD UseOwnFinalBlend : 1;
};

#endif
