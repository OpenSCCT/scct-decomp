// projector.h -- AProjector, an actor that throws a picture on what lies in front of it
#ifndef CAMPAIGN_ACTOR_PROJECTOR_H
#define CAMPAIGN_ACTOR_PROJECTOR_H

#include "actor.h"

class UProjectorRenderInfo;

// Engine.Projector: 0x49c bytes
class AProjector : public AActor {
public:
    BYTE MaterialBlendingOp;  // EProjectorBlending
    BYTE FrameBufferBlendingOp;  // EProjectorBlending
    UMaterial *ProjTexture;
    INT FOV;
    INT MaxTraceDistance;
    DWORD bProjectBSP : 1;
    DWORD bProjectTerrain : 1;
    DWORD bProjectStaticMesh : 1;
    DWORD bProjectActor : 1;
    DWORD bLevelStatic : 1;
    DWORD bClipBSP : 1;
    DWORD bProjectOnUnlit : 1;
    FName ProjectTag;
    DWORD bGradient : 1;
    UTexture *GradientTexture;
    DWORD bProjectOnAlpha : 1;
    DWORD bProjectOnParallelBSP : 1;
    FPlane FrustumPlanes[6];
    FVector FrustumVertices[8];
    FBox Box;
    UProjectorRenderInfo *RenderInfo;
    FMatrix GradientMatrix;
    FMatrix SubTexMatrix;
    FMatrix Matrix;
    FVector OldLocation;
    DWORD Invert : 1;
    INT DecalX;
    INT DecalY;
    INT DecalWidth;
    INT DecalHeight;
    FLOAT DecalScale;

    DECLARE_LAZY_CLASS_IN(AProjector, L"Engine")
};

#endif // CAMPAIGN_ACTOR_PROJECTOR_H
