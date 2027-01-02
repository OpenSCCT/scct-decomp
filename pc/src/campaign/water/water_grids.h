// water_grids.h -- the grids of corners that water is drawn with, and the objects and actors that
// hold them
//
// The names of the classes that scripts know are those of their registrations, and their members
// are those of the script classes. The names of the buffers and of all other members are invented.
#ifndef CAMPAIGN_WATER_WATER_GRIDS_H
#define CAMPAIGN_WATER_WATER_GRIDS_H

#include "../actor/level_infos.h"
#include "../level/primitive.h"
#include "../render/vertex_streams.h"

class USCX_water_material;

// VIEW: FOceanPatchStream, to be joined with water/ocean_patches.h: the constructor is added.
// The corners of a square with 48 cells on each side at level 0 and half as many at each further
// level: 0x1c bytes (table 0x110ccbe0).
class FWaterPatchStream : public FVertexStream {
public:
    INT Revision;                   // 0x14
    INT Level;                      // 0x18

    FWaterPatchStream() : Level(-1), Revision(1)
    {
        CacheId = MakeCacheID(GNextCacheId, CID_BspVertexStream);
    }

    static INT GetCellCount(INT Level) { return 48 >> Level; }

    virtual INT GetRevision() { return (DWORD)Level < 4 ? Revision : 0; }       // 0xab9a0
    virtual INT GetStride() { return 4; }
    virtual INT GetSize()                                                       // 0xab9b0
    {
        return (GetCellCount(Level) + 1) * (GetCellCount(Level) + 1) * 4;
    }
    virtual void GetStreamData(void *Dest, INT First, INT Count);               // 0xaaae0
    virtual void GetRawStreamData(void **Dest, INT FirstVertex) { *Dest = 0; }
};

// The corners of a grid of any size: 0x20 bytes (table 0x110ccbfc).
class FWaterGridStream : public FVertexStream {
public:
    INT Revision;                   // 0x14
    INT Width;                      // 0x18: in cells
    INT Height;                     // 0x1c

    FWaterGridStream() : Width(0), Height(0)
    {
        CacheId = MakeCacheID(GNextCacheId, CID_BspVertexStream);
        Revision = 1;
    }

    virtual INT GetRevision() { return Width && Height ? Revision : 0; }        // 0xaba90
    virtual INT GetStride() { return 4; }
    virtual INT GetSize() { return (Width + 1) * (Height + 1) * 4; }            // 0xabab0
    virtual void GetStreamData(void *Dest, INT First, INT Count);               // 0xaa010
    virtual void GetRawStreamData(void **Dest, INT FirstVertex) { *Dest = 0; }
    virtual void SetSize(INT NewWidth, INT NewHeight)                           // 7: 0xaba70
    {
        Width = NewWidth;
        Height = NewHeight;
    }
};

// The triangles of a square: 0x38 bytes.
struct FWaterPatch {
    INT unk_0;
    INT Level;                      // 0x4
    INT TriangleCount;              // 0x8
    FRawIndexBuffer IndexBuffer;    // 0xc

    FWaterPatch() : Level(-1), TriangleCount(0) {}
};

// Engine.PatchTemplate: 0x338 bytes. The corners and triangles that all squares of an ocean share.
class PatchTemplate : public UObject {
public:
    FWaterPatchStream Streams[4];   // 0x28: one for each level
    FWaterPatch Patches[4][3];      // 0x98: by the level

    PatchTemplate();                                                            // 0xad930
    virtual ~PatchTemplate() { ConditionalDestroy(); }
};

// Engine.EWaterPatch: 0xb0 bytes
class UEWaterPatch : public UObject {
public:
    BYTE unk_28;
    BYTE unk_29;
    BYTE unk_2a;
    BYTE unk_2b;
    INT SizeX;                      // 0x2c
    INT SizeY;                      // 0x30
    FVector unk_34;
    FVector unk_40;
    FVector unk_4c;
    BYTE unk_58[0x7c - 0x58];
    INT unk_7c;
    INT Level;                      // 0x80
    FRawIndexBuffer IndexBuffer;    // 0x84

    UEWaterPatch() {}
    UEWaterPatch(INT InLevel, INT InSizeX, INT InSizeY, INT In7c, const FVector &In34,
                 const FVector &In40, const FVector &In4c, BYTE In2b);          // 0xaddf0
    virtual ~UEWaterPatch() { ConditionalDestroy(); }

    void *operator new(unsigned int, void *Place) { return Place; }
    static void InternalConstructor(void *Place);                               // 0xae040
};

inline FArchive &operator<<(FArchive &Ar, UEWaterPatch *&Patch)
{
    return Ar << *(UObject **)&Patch;
}

class AEVirtualWaterPlane;
class AEInteractiveWaterInfo;

// Engine.EVirtualWaterPrimitive: 0x204 bytes
class UEVirtualWaterPrimitive : public UPrimitive {
public:
    AEVirtualWaterPlane *Owner;     // 0x54
    INT PatchWidth;                 // 0x58
    INT PatchHeight;                // 0x5c
    INT unk_60;
    INT unk_64;
    INT unk_68;
    INT unk_6c;
    INT unk_70;
    FRawIndexBuffer IndexBuffers[5];    // 0x74
    FWaterGridStream Streams[5];    // 0x150
    BYTE unk_1f0[0x204 - 0x1f0];

    UEVirtualWaterPrimitive();                                                  // 0xad3d0
    UEVirtualWaterPrimitive(AEVirtualWaterPlane *InOwner);                      // 0xada60
    virtual ~UEVirtualWaterPrimitive() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(UEVirtualWaterPrimitive, L"Engine")
};

// Engine.EWaterPrimitive: 0x2d4 bytes
class UEWaterPrimitive : public UPrimitive {
public:
    AEInteractiveWaterInfo *Owner;  // 0x54
    BYTE unk_58[0x74 - 0x58];
    FRawIndexBuffer IndexBuffers[4];    // 0x74
    FWaterGridStream Stream;        // 0x124
    FRawIndexBuffer PatchIndexBuffers[5];   // 0x144
    FWaterGridStream PatchStreams[5];   // 0x220
    BYTE unk_2c0[0x2d4 - 0x2c0];

    UEWaterPrimitive();                                                         // 0xad5e0
    UEWaterPrimitive(AEInteractiveWaterInfo *InOwner);                          // 0xadc00
    virtual ~UEWaterPrimitive() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(UEWaterPrimitive, L"Engine")
};

// Engine.EVirtualWaterPlane: 0x2f8 bytes
class AEVirtualWaterPlane : public AInfo {
public:
    BITFIELD bInitialized : 1;      // 0x2b4
    BITFIELD bUpdated : 1;
    BITFIELD bDrawn : 1;
    INT PatchSizeX;                 // 0x2b8
    INT PatchSizeY;                 // 0x2bc
    INT PatchWidth;                 // 0x2c0
    INT PatchHeight;                // 0x2c4
    FLOAT fRadius;                  // 0x2c8
    FLOAT fCellSize;                // 0x2cc
    FVector vExtent;                // 0x2d0
    FVector vCenter;                // 0x2dc
    TArrayNoInit<UEWaterPatch *> PatchGrid;     // 0x2e8
    UEVirtualWaterPrimitive *Primitive;         // 0x2f4

    AEVirtualWaterPlane();                                                      // 0xaed90
    virtual UPrimitive *GetPrimitive(UBOOL StaticMeshCylinder = 0);             // 63: 0xae980
};

// Engine.EInteractiveWaterInfo: 0x320 bytes
class AEInteractiveWaterInfo : public AInfo {
public:
    BITFIELD bInitialized : 1;      // 0x2b4
    BITFIELD bUpdated : 1;
    BITFIELD bDrawn : 1;
    INT PatchSizeX;                 // 0x2b8
    INT PatchSizeY;                 // 0x2bc
    INT PatchWidth;                 // 0x2c0
    INT PatchHeight;                // 0x2c4
    INT lTurbulanceFactor;          // 0x2c8
    FLOAT fCurrentDeltaT;           // 0x2cc
    FLOAT fTurbulanceAmplitude;     // 0x2d0
    FLOAT fRadius;                  // 0x2d4
    FLOAT fRadiusCut;               // 0x2d8
    FLOAT fDamping;                 // 0x2dc
    FLOAT fDampingOutsideRadius;    // 0x2e0
    FLOAT fPerturbanceAmplitudeModifier;        // 0x2e4
    FLOAT fPropagationSpeed;        // 0x2e8
    FLOAT fCellSize;                // 0x2ec
    BYTE WaveHeight;                // 0x2f0
    FLOAT WaterWidth;               // 0x2f4
    FLOAT WaterHeight;              // 0x2f8
    FVector vExtent;                // 0x2fc
    INT RenderOrder;                // 0x308
    TArrayNoInit<UEWaterPatch *> PatchGrid;     // 0x30c
    UEWaterPrimitive *Primitive;    // 0x318
    USCX_water_material *WaterMaterial;         // 0x31c

    AEInteractiveWaterInfo();                                                   // 0xaee50
    virtual void PostLoad();                                                    // 8: 0xaeb40
    virtual void Serialize(FArchive &Ar);                                       // 10: 0xaec00
    virtual void PostEditChange();                                              // 16: 0xaea80
    virtual UPrimitive *GetPrimitive(UBOOL StaticMeshCylinder = 0);             // 63: 0xaea00
};

#endif // CAMPAIGN_WATER_WATER_GRIDS_H
