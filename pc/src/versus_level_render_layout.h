// versus_level_render_layout.h -- the per-frame state of the level renderer and the render data
// that its passes read, on top of versus_actor_render_layout.h. Script member names come from the
// retail packages. The other names follow versus_level_render_state.h and
// versus_projector_render_info.h.
#ifndef VERSUS_LEVEL_RENDER_LAYOUT_H
#define VERSUS_LEVEL_RENDER_LAYOUT_H

#include "versus_actor_render_layout.h"

void *operator new(unsigned int Size, FMemStack &Mem, INT Count, INT Align);

inline FLOAT appAbs(FLOAT Value)
{
    *(DWORD *)&Value &= 0x7fffffff;
    return Value;
}

// Eight corners and six bounding planes: the volume that a view, a spot light or a projector
// covers.
struct FViewFrustum {
    FVector Vertices[8];
    FPlane Planes[6];
    FSphere Bounds;

    UBOOL SphereCheck(const FSphere &Sphere) const;
    UBOOL Intersects(const FViewFrustum &Other) const;
};

struct FLevelRenderState;

class FSpotShadowLight : public FDynamicLight {
public:
    INT ShadowSlot;
    BYTE unk_44[0x50 - 0x44];
    FViewFrustum Frustum;

    UBOOL IsInViewFrustum(FLevelRenderState *Context, const FViewFrustum &ViewVolume);
};

class FProjectorRenderInfo {
public:
    AProjector *Projector;
    INT ReferenceCount;
    BYTE unk_8[0xa4 - 8];
    FVector BoxCenter;
    FVector BoxExtent;
    FPlane FrustumPlanes[6];

    // Inside or across the planes: the box is outside when it lies wholly behind one of them.
    __forceinline UBOOL BoxCheck(const FVector &Center, const FVector &Extent) const
    {
        for (INT i = 0; i < 6; i++) {
            const FPlane &Plane = FrustumPlanes[i];
            FLOAT PushOut = appAbs(Extent.X * Plane.X) + appAbs(Extent.Y * Plane.Y) +
                appAbs(Extent.Z * Plane.Z);
            FLOAT Distance = Plane.PlaneDot(Center);
            if (Distance < -PushOut)
                return 0;
        }
        return 1;
    }
};

struct FLeafLights {
    short unk_0;
    short iStaticLights;
};

class UModel : public UPrimitive {
public:
    BYTE unk_28[0xbc - 0x28];
    TArray<FLeafLights> LeafLights;
    TArray<AActor *> StaticLights;
};

class UStaticMesh : public UPrimitive {
public:
    BYTE unk_28[0x148 - 0x28];
    INT unk_148;
};

class UEngine : public UObject {
public:
    BYTE unk_28[0xa4 - 0x28];
    BITFIELD unk_a4_b0 : 1;
    BITFIELD unk_a4_b1 : 1;
};

class AMover : public AActor {
public:
    static UClass PrivateStaticClass;

    BYTE unk_2f8[0x4e4 - 0x2f8];
    BITFIELD unk_4e4_b0 : 6;
    BITFIELD bDynamicLightMover : 1;
};

struct FLevelRenderState {
    FLevelSceneNode *SceneNode;
    class FRenderInterface *RI;
    ULevel *Level;
    UModel *Model;
    BYTE unk_10[0x238 - 0x10];
    FDynamicLight ***LeafLights;
    FProjectorRenderInfo ***LeafProjectors;
};

#endif
