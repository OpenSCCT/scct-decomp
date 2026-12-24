// static_mesh_actor.h -- AStaticMeshActor
#ifndef CAMPAIGN_ACTOR_STATIC_MESH_ACTOR_H
#define CAMPAIGN_ACTOR_STATIC_MESH_ACTOR_H

#include "actor.h"

class ALight;
class UEAdInfoObject;
class USound;
class UTexture;

// Engine.StaticMeshActor: 0x340 bytes, 166 virtual functions
class AStaticMeshActor : public AActor {
public:
    FMatrix globalMatrix;
    BYTE globalValid;
    DWORD bElectric : 1;
    BYTE StaticInvIntensity;
    DWORD bAlreadyVisited : 1;
    DWORD bTriggerOnlyOnce : 1;
    DWORD bQuietWhenCrouched : 1;
    DWORD bMakeAINoise : 1;
    DWORD NPCTrigger : 1;
    BYTE SoundType;  // ESoundSlot
    USound *SoundEvent;
    FLOAT Radius;
    DWORD SoundOccluder : 1;
    USound *BulletHitMetal;
    FLOAT OpeningFactor;
    UTexture *Environment;
    BYTE EnvironmentBrightness;
    BYTE HDRBrightness;
    DWORD bUseNearestCubemap : 1;
    ALight *PerPixelLightsList[4];
    DWORD bDisablePerPixelLights : 1;
    UEAdInfoObject *AdSystemData;

    virtual ~AStaticMeshActor() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AStaticMeshActor, L"Engine")
};

#endif // CAMPAIGN_ACTOR_STATIC_MESH_ACTOR_H
