// lights.h -- ALight
#ifndef CAMPAIGN_ACTOR_LIGHTS_H
#define CAMPAIGN_ACTOR_LIGHTS_H

#include "actor.h"

class AActor;
class AZoneInfo;
class UStaticMesh;
class UTexture;

enum ELightType {
    LT_None,
    LT_Steady,
    LT_Flicker,
};

enum ELightEffect {
    LE_Omni,
    LE_Spotlight,
    LE_EPP_Omni,
    LE_EPP_Spotlight,
    LE_PS2_ShadowSpotlight,
};

enum ELightSet {
    LS_All,
    LS_Characters,
    LS_NonCharacters,
    LS_Particles,
    LS_Selective,
};

// Engine.Light.CacheSurfaceInfo: 0x14 bytes
struct FCacheSurfaceInfo {
    INT SurfaceIndex;
    INT Zone;
    TArray<INT> Nodes;
};

// Engine.Light.RenderLightInfo: 0x4c bytes
struct FRenderLightInfo {
    INT Type;
    FVector Origin;
    FVector Direction;
    FVector Diffuse;
    FLOAT Range;
    FLOAT ConstantAttenuation;
    FLOAT LinearAttenuation;
    FLOAT QuadraticAttenuation;
    FLOAT Theta;
    FLOAT Phi;
    FLOAT Falloff;
    INT BindToTexture;
    AActor *LightActor;
};

// Engine.Light: 0x354 bytes, 169 virtual functions
class ALight : public AActor {
public:
    BYTE LightRadius;
    BYTE LightPeriod;
    BYTE LightPhase;
    BYTE FlickerMinIntensity;
    BYTE LightCone;
    BYTE ShadowMapScaling;
    BYTE VolumeBrightness;
    BYTE VolumeRadius;
    BYTE VolumeFog;
    FLOAT TurnOffDistance;
    FLOAT TurnOffDistancePercentageFadeIn;
    FLOAT ShadowsTurnOffStart;
    FLOAT ShadowsTurnOffDistance;
    FLOAT SpotNearWidth;
    FLOAT SpotNearHeight;
    FLOAT SpotCenterZ;
    FLOAT DiffuseRadius;
    FLOAT SpecularRadius;
    BYTE LightType;  // ELightType
    UTexture *SpotTexture;
    UStaticMesh *SpotVolume;
    FLOAT ShadowBiasOffset;
    FLOAT ShadowBiasSlopeScale;
    DWORD bCastShadows : 1;
    DWORD bEnableSpecular : 1;
    DWORD bEnableSpecularSpotRain : 1;
    BYTE LightEffect;  // ELightEffect
    BYTE LightSet;  // ELightSet
    DWORD bForceLightInclusion : 1;
    DWORD bOwnZoneThermalLighting : 1;
    AZoneInfo *ZoneList[4];
    DWORD bHasZoneList : 1;
    DWORD RelevantToAI : 1;
    BYTE LightBrightness;
    BYTE LightHue;
    BYTE LightSaturation;
    BYTE LightSpecularBrightness;
    BYTE LightSpecularHue;
    BYTE LightSpecularSaturation;
    DWORD bIndependentSpecularColor : 1;
    DWORD UsesSpotLightBeam : 1;
    UStaticMesh *VolumeLightMesh;
    FLOAT VolumeTotalFalloffScale;
    BYTE VolumeInitialAlpha;
    FLOAT MaxDistance;
    FLOAT VisibilityIntensityHack;
    TArrayNoInit<INT> LightLeaves;
    TArrayNoInit<FCacheSurfaceInfo> LightNodes;
    BYTE SM3_LightIntensity;
    BYTE SM3_LightSpecularIntensity;

    virtual ~ALight() { ConditionalDestroy(); }
    virtual void VirtualSlot166();  // 166
    virtual void VirtualSlot167();  // 167
    virtual void VirtualSlot168();  // 168

    DECLARE_LAZY_CLASS_IN(ALight, L"Engine")
};

#endif // CAMPAIGN_ACTOR_LIGHTS_H
