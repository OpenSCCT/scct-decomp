// versus_static_mesh_calculate_lighting.h -- what the static lighting of a mesh instance touches
//
// The names of the native members are descriptive. The mesh, instance and light members sit where
// versus_static_mesh_render_types.h has them: it describes the same classes for the function that
// draws the mesh. unk_<offset> covers the ranges the function here does not touch.
#ifndef VERSUS_STATIC_MESH_CALCULATE_LIGHTING_H
#define VERSUS_STATIC_MESH_CALCULATE_LIGHTING_H

#include "versus_static_mesh_arrays.h"
#include "versus_core_math.h"

class FVertexStream {
public:
    virtual void VirtualSlot0();
};

struct FStaticMeshVertex {
    FVector Position;
    FVector Normal;
};

class FStaticMeshVertexStream : public FVertexStream {
public:
    TArray<FStaticMeshVertex> Vertices;                         // 0x04
    BYTE unk_10[0x1c - 0x10];
};

class FStaticMeshColorStream : public FVertexStream {
public:
    TArray<FColor> Colors;                                      // 0x04
    BYTE unk_10[0x18 - 0x10];
    INT Revision;                                               // 0x18
};

class UStaticMesh {
public:
    BYTE unk_0[0x5c];
    FStaticMeshVertexStream VertexStream;                       // 0x5c
    FStaticMeshColorStream ColorStream;                         // 0x78
    BYTE unk_94[0x148 - 0x94];
    UBOOL UseVertexColor;                                       // 0x148
};

class UStaticMeshInstance {
public:
    BYTE unk_0[0x28];
    TArray<FStaticMeshLightInfo> Lights;                        // 0x28
    FStaticMeshColorStream ColorStream;                         // 0x34
};

// The render data of a light.
class FDynamicLight {
public:
    BYTE unk_0[0x8];
    FVector Color;                                              // 0x08
    BYTE unk_14[0x34 - 0x14];
    DWORD Dynamic : 1;                                          // 0x34
    DWORD Changed : 1;

    UBOOL IsDynamic() const { return Dynamic || Changed; }
    FLOAT SampleIntensity(FVector Position, FVector Normal);    // 0x11e4f0
};

class AActor {
public:
    BYTE unk_0[0x258];
    FLOAT LightScale;                                           // 0x258
    TArray<AActor *> ExcludedLights;                            // 0x25c

    FDynamicLight *GetLightRenderData();                        // 0x90cf0
};

// An actor as the renderer keeps it.
struct FDynamicActor {
    AActor *Actor;
    BYTE unk_4[0x10 - 0x4];
    FMatrix LocalToWorld;                                       // 0x10

    UBOOL IsLightExcluded(AActor *Light)
    {
        for (INT i = 0; i < Actor->ExcludedLights.Num(); i++)
            if (Light == Actor->ExcludedLights(i))
                return 1;
        return 0;
    }
};

void CalculateStaticMeshLighting(UStaticMesh *StaticMesh, UStaticMeshInstance *Instance,
                                 FDynamicActor *DynamicActor);

#endif
