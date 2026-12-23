// FD3DStats::Init (Versus RVA 0x5e790): registers the D3D render device's
// "Hardware" statistics with GStats, or, when they were registered before,
// copies the existing indices back into this object (UE2 FD3DStats pattern).
// FStats layout beyond the members used here is padding; field names follow
// the description strings and the unit (Combined_Default_MSec = count,
// MSec = cycles).

#include "../build.h"
#include "../../unreal_types.h"

class FString
{
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
    FString(const TCHAR *In);
    ~FString();
};

template<class T> class TArray
{
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return Data[i]; }
};

enum EStatsType { STATSTYPE_Global, STATSTYPE_Hardware, STATSTYPE_Render, STATSTYPE_MAX };
enum EStatsDataType { STATSDATATYPE_Integer, STATSDATATYPE_Float };
enum EStatsUnit
{
    STATSUNIT_Default,
    STATSUNIT_Combined_Default_MSec,
    STATSUNIT_Combined_Default_Default,
    STATSUNIT_Byte,
    STATSUNIT_KByte,
    STATSUNIT_MByte,
    STATSUNIT_MSec
};

struct FStatsData
{
    INT Index;
    INT Unknown[2];
};

class FStats
{
public:
    INT Unknown0;
    UBOOL Registered[STATSTYPE_MAX];
    BYTE Unknown10[0xb4 - 0x10];
    TArray<FStatsData> Stats[STATSTYPE_MAX];
    INT RegisterStats(EStatsType Type, EStatsDataType DataType, FString Description, FString SectionDescription, EStatsUnit StatsUnit);
};
extern FStats GStats;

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

void FD3DStats::Init()
{
    // Already registered: retrieve the indices from GStats.
    if (GStats.Registered[STATSTYPE_Render])
    {
        INT *Dummy = &STATS_FirstEntry + 1;
        for (INT i = 0; i < GStats.Stats[STATSTYPE_Render].Num(); i++)
            *Dummy++ = GStats.Stats[STATSTYPE_Render](i).Index;
        return;
    }

    NumPrimitives = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"NumPrimitives",
        L"Hardware", STATSUNIT_Default);
    NumSVPVertices = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"NumSVPVertices", L"Hardware", STATSUNIT_Default);
    NumTextures = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"NumTextures",
        L"Hardware", STATSUNIT_Default);
    Textures = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"Textures",
        L"Hardware", STATSUNIT_KByte);
    TotalResources = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"Total Resources", L"Hardware", STATSUNIT_KByte);
    PushState_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"PushState",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    PushState_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"PushState",
        L"Hardware", STATSUNIT_MSec);
    PopState_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"PopState",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    PopState_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"PopState",
        L"Hardware", STATSUNIT_MSec);
    SetRenderTarget_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"SetRenderTarget", L"Hardware", STATSUNIT_Combined_Default_MSec);
    SetRenderTarget_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"SetRenderTarget", L"Hardware", STATSUNIT_MSec);
    SetMaterial_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"SetMaterial", L"Hardware", STATSUNIT_Combined_Default_MSec);
    SetMaterial_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"SetMaterial", L"Hardware", STATSUNIT_MSec);
    SetMaterialBlending_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"SetMaterialBlending", L"Hardware", STATSUNIT_Combined_Default_MSec);
    SetMaterialBlending_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"SetMaterialBlending", L"Hardware", STATSUNIT_MSec);
    SetVertexStream_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"SetVertexStream", L"Hardware", STATSUNIT_Combined_Default_MSec);
    SetVertexStream_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"SetVertexStream", L"Hardware", STATSUNIT_MSec);
    SetDynStream_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"SetDynStream", L"Hardware", STATSUNIT_Combined_Default_MSec);
    SetDynStream_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"SetDynStream", L"Hardware", STATSUNIT_MSec);
    SetIB_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"SetIB",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    SetIB_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"SetIB",
        L"Hardware", STATSUNIT_MSec);
    SetDynIB_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"SetDynIB",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    SetDynIB_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"SetDynIB",
        L"Hardware", STATSUNIT_MSec);
    DrawPrimitive_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"DrawPrimitive", L"Hardware", STATSUNIT_Combined_Default_MSec);
    DrawPrimitive_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"DrawPrimitive", L"Hardware", STATSUNIT_MSec);
    Lock_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"Lock",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    Lock_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"Lock",
        L"Hardware", STATSUNIT_MSec);
    Unlock_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"Unlock",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    Unlock_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"Unlock",
        L"Hardware", STATSUNIT_MSec);
    Present_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"Present",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    Present_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"Present",
        L"Hardware", STATSUNIT_MSec);
    StateChanges_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"StateChanges", L"Hardware", STATSUNIT_Combined_Default_MSec);
    StateChanges_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"StateChanges", L"Hardware", STATSUNIT_MSec);
    TextureChanges_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"TextureChanges", L"Hardware", STATSUNIT_Combined_Default_MSec);
    TextureChanges_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"TextureChanges", L"Hardware", STATSUNIT_MSec);
    TransformChanges_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"TransformChanges", L"Hardware", STATSUNIT_Combined_Default_MSec);
    TransformChanges_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"TransformChanges", L"Hardware", STATSUNIT_MSec);
    LightChanges_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"LightChanges", L"Hardware", STATSUNIT_Combined_Default_MSec);
    LightChanges_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"LightChanges", L"Hardware", STATSUNIT_MSec);
    LightSet_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"LightSet",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    LightSet_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"LightSet",
        L"Hardware", STATSUNIT_MSec);
    Clear_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"Clear",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    Clear_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"Clear",
        L"Hardware", STATSUNIT_MSec);
    DynVBLock_Count = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"DynVBLock",
        L"Hardware", STATSUNIT_Combined_Default_MSec);
    DynVBLock_Cycles = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"DynVBLock",
        L"Hardware", STATSUNIT_MSec);
    DynVBDiscards = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"DynVBDiscards",
        L"Hardware", STATSUNIT_Default);
    DynVBBytes = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"DynVBBytes",
        L"Hardware", STATSUNIT_KByte);
    DynIBBytes = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer, L"DynIBBytes",
        L"Hardware", STATSUNIT_KByte);
    NumVertexStreams = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"NumVertexStreams", L"Hardware", STATSUNIT_Default);
    NumIndexBuffers = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"NumIndexBuffers", L"Hardware", STATSUNIT_Default);
    VertexStreamBytes = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"VertexStreamBytes", L"Hardware", STATSUNIT_KByte);
    IndexBufferBytes = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"IndexBufferBytes", L"Hardware", STATSUNIT_KByte);
    StreamSourceChanges = GStats.RegisterStats(STATSTYPE_Render, STATSDATATYPE_Integer,
        L"StreamSourceChanges", L"Hardware", STATSUNIT_Default);

    GStats.Registered[STATSTYPE_Render] = 1;
}
