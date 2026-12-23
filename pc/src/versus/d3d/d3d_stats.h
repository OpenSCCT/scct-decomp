#ifndef VERSUS_D3D_D3D_STATS_H
#define VERSUS_D3D_D3D_STATS_H

// The indices of the Direct3D device's "Hardware" statistics in GStats. The member names follow
// the description strings and the unit: Combined_Default_MSec is a count, MSec is cycles.
class FD3DStats
{
public:
    INT STATS_FirstEntry;
    INT PushState_Count; // 0x4
    INT PushState_Cycles; // 0x8
    INT PopState_Count; // 0xc
    INT PopState_Cycles; // 0x10
    INT SetRenderTarget_Count; // 0x14
    INT SetRenderTarget_Cycles; // 0x18
    INT SetMaterial_Count; // 0x1c
    INT SetMaterial_Cycles; // 0x20
    INT SetMaterialBlending_Count; // 0x24
    INT SetMaterialBlending_Cycles; // 0x28
    INT SetVertexStream_Count; // 0x2c
    INT SetVertexStream_Cycles; // 0x30
    INT SetDynStream_Count; // 0x34
    INT SetDynStream_Cycles; // 0x38
    INT SetIB_Count; // 0x3c
    INT SetIB_Cycles; // 0x40
    INT SetDynIB_Count; // 0x44
    INT SetDynIB_Cycles; // 0x48
    INT DrawPrimitive_Count; // 0x4c
    INT DrawPrimitive_Cycles; // 0x50
    INT NumPrimitives; // 0x54
    INT NumSVPVertices; // 0x58
    INT Lock_Count; // 0x5c
    INT Lock_Cycles; // 0x60
    INT Unlock_Count; // 0x64
    INT Unlock_Cycles; // 0x68
    INT Present_Count; // 0x6c
    INT Present_Cycles; // 0x70
    INT DynVBBytes; // 0x74
    INT DynIBBytes; // 0x78
    INT NumTextures; // 0x7c
    INT Textures; // 0x80
    INT NumVertexStreams; // 0x84
    INT VertexStreamBytes; // 0x88
    INT NumIndexBuffers; // 0x8c
    INT IndexBufferBytes; // 0x90
    INT StateChanges_Count; // 0x94
    INT StateChanges_Cycles; // 0x98
    INT TextureChanges_Count; // 0x9c
    INT TextureChanges_Cycles; // 0xa0
    INT TransformChanges_Count; // 0xa4
    INT TransformChanges_Cycles; // 0xa8
    INT LightChanges_Count; // 0xac
    INT LightChanges_Cycles; // 0xb0
    INT LightSet_Count; // 0xb4
    INT LightSet_Cycles; // 0xb8
    INT DynVBLock_Cycles; // 0xbc
    INT DynVBLock_Count; // 0xc0
    INT DynVBDiscards; // 0xc4
    INT Clear_Count; // 0xc8
    INT Clear_Cycles; // 0xcc
    INT StreamSourceChanges; // 0xd0
    INT TotalResources; // 0xd4

    void Init();
};

#endif
