// FD3DStats::Init (Versus RVA 0x5e790): registers the D3D render device's
// "Hardware" statistics with GStats, or, when they were registered before,
// copies the existing indices back into this object.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/containers.h"
#include "../engine/stats_data.h"
#include "d3d_stats.h"

void FD3DStats::Init()
{
    // Already registered: retrieve the indices from GStats.
    if (GStats.Registered[STATSTYPE_Hardware])
    {
        INT *Dummy = &STATS_FirstEntry + 1;
        for (INT i = 0; i < GStats.Stats[STATSTYPE_Hardware].Num(); i++)
            *Dummy++ = GStats.Stats[STATSTYPE_Hardware](i).Index;
        return;
    }

    NumPrimitives = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"NumPrimitives",
        L"Hardware", STATSUNIT_Default);
    NumSVPVertices = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"NumSVPVertices", L"Hardware", STATSUNIT_Default);
    NumTextures = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"NumTextures",
        L"Hardware", STATSUNIT_Default);
    Textures = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"Textures",
        L"Hardware", STATSUNIT_KByte);
    TotalResources = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"Total Resources", L"Hardware", STATSUNIT_KByte);
    PushState_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"PushState",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    PushState_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"PushState",
        L"Hardware", STATSUNIT_MSec);
    PopState_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"PopState",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    PopState_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"PopState",
        L"Hardware", STATSUNIT_MSec);
    SetRenderTarget_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"SetRenderTarget", L"Hardware", STATSUNIT_Combined_Default_MSec);
    SetRenderTarget_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"SetRenderTarget", L"Hardware", STATSUNIT_MSec);
    SetMaterial_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"SetMaterial", L"Hardware", STATSUNIT_Combined_Default_MSec);
    SetMaterial_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"SetMaterial", L"Hardware", STATSUNIT_MSec);
    SetMaterialBlending_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"SetMaterialBlending", L"Hardware", STATSUNIT_Combined_Default_MSec);
    SetMaterialBlending_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"SetMaterialBlending", L"Hardware", STATSUNIT_MSec);
    SetVertexStream_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"SetVertexStream", L"Hardware", STATSUNIT_Combined_Default_MSec);
    SetVertexStream_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"SetVertexStream", L"Hardware", STATSUNIT_MSec);
    SetDynStream_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"SetDynStream", L"Hardware", STATSUNIT_Combined_Default_MSec);
    SetDynStream_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"SetDynStream", L"Hardware", STATSUNIT_MSec);
    SetIB_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"SetIB",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    SetIB_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"SetIB",
        L"Hardware", STATSUNIT_MSec);
    SetDynIB_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"SetDynIB",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    SetDynIB_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"SetDynIB",
        L"Hardware", STATSUNIT_MSec);
    DrawPrimitive_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"DrawPrimitive", L"Hardware", STATSUNIT_Combined_Default_MSec);
    DrawPrimitive_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"DrawPrimitive", L"Hardware", STATSUNIT_MSec);
    Lock_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"Lock",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    Lock_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"Lock",
        L"Hardware", STATSUNIT_MSec);
    Unlock_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"Unlock",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    Unlock_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"Unlock",
        L"Hardware", STATSUNIT_MSec);
    Present_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"Present",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    Present_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"Present",
        L"Hardware", STATSUNIT_MSec);
    StateChanges_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"StateChanges", L"Hardware", STATSUNIT_Combined_Default_MSec);
    StateChanges_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"StateChanges", L"Hardware", STATSUNIT_MSec);
    TextureChanges_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"TextureChanges", L"Hardware", STATSUNIT_Combined_Default_MSec);
    TextureChanges_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"TextureChanges", L"Hardware", STATSUNIT_MSec);
    TransformChanges_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"TransformChanges", L"Hardware", STATSUNIT_Combined_Default_MSec);
    TransformChanges_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"TransformChanges", L"Hardware", STATSUNIT_MSec);
    LightChanges_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"LightChanges", L"Hardware", STATSUNIT_Combined_Default_MSec);
    LightChanges_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"LightChanges", L"Hardware", STATSUNIT_MSec);
    LightSet_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"LightSet",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    LightSet_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"LightSet",
        L"Hardware", STATSUNIT_MSec);
    Clear_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"Clear",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    Clear_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"Clear",
        L"Hardware", STATSUNIT_MSec);
    DynVBLock_Count = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"DynVBLock",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    DynVBLock_Cycles = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"DynVBLock",
        L"Hardware", STATSUNIT_MSec);
    DynVBDiscards = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"DynVBDiscards",
        L"Hardware", STATSUNIT_Default);
    DynVBBytes = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"DynVBBytes",
        L"Hardware", STATSUNIT_KByte);
    DynIBBytes = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer, L"DynIBBytes",
        L"Hardware", STATSUNIT_KByte);
    NumVertexStreams = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"NumVertexStreams", L"Hardware", STATSUNIT_Default);
    NumIndexBuffers = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"NumIndexBuffers", L"Hardware", STATSUNIT_Default);
    VertexStreamBytes = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"VertexStreamBytes", L"Hardware", STATSUNIT_KByte);
    IndexBufferBytes = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"IndexBufferBytes", L"Hardware", STATSUNIT_KByte);
    StreamSourceChanges = GStats.RegisterStats(STATSTYPE_Hardware, STATSDATATYPE_Integer,
        L"StreamSourceChanges", L"Hardware", STATSUNIT_Default);

    GStats.Registered[STATSTYPE_Hardware] = 1;
}
