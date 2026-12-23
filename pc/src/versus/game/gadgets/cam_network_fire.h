// cam_network_fire.h -- what the shocker of a network camera hits, and the impact it leaves
#ifndef VERSUS_GAME_GADGETS_CAM_NETWORK_FIRE_H
#define VERSUS_GAME_GADGETS_CAM_NETWORK_FIRE_H

#include "items_helpers.h"

// Engine.Actor.SDamageType and Core.Object.ESurfaceType; the values the camera uses.
enum { SDTStickyShocker = 12 };
enum { SURFACE_MetalHard = 14, SURFACE_MetalReverb = 16, SURFACE_MetalSheet = 17 };

// Engine.Material, up to the kind of surface it stands for.
class UMaterial : public UObject {
public:
    BYTE unk_28[0x48 - 0x28];
    BYTE SurfaceType;
};

class ASImpactEffectShocker {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class ASImpactEffectShockerMetal {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Engine.SImpactManager
class ASImpactManager : public AActor {
public:
    void eventAddImpact(UClass *EffectClass, FVector Location, FRotator Rotation);
};

#endif // VERSUS_CAM_NETWORK_FIRE_H
