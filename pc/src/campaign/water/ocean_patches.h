// ocean_patches.h -- the squares that open water is drawn with
//
// The layout is that of 0x3bc450, which draws the squares, and of 0xa9e80, which adds up the sizes
// of their buffers. All names but UOceanPatchSet are invented.
#ifndef CAMPAIGN_WATER_OCEAN_PATCHES_H
#define CAMPAIGN_WATER_OCEAN_PATCHES_H

#include "../object/object.h"
#include "../render/vertex_streams.h"

// The corners of a square with 48 cells on each side at level 0 and half as many at each further
// level: 0x1c bytes.
class FOceanPatchStream : public FVertexStream {
public:
    INT Revision;                           // 0x14
    INT Level;                              // 0x18

    virtual INT  GetRevision();
    virtual INT  GetStride();
    virtual INT  GetSize();
    virtual void GetStreamData(void *Dest, INT First, INT Count);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);

    // GetCellCount: the number of cells on a side at a level. The name is invented.
    static INT GetCellCount(INT Level) { return 48 >> Level; }      // 0xaa880

    // GetVertexCount: the number of corners, one more on a side than cells. The name is invented.
    INT GetVertexCount()                                            // 0x3bc430
    {
        return (GetCellCount(Level) + 1) * (GetCellCount(Level) + 1);
    }
};

// The triangles of a square: 0x38 bytes.
struct FOceanPatch {
    INT unk_0;
    INT Level;                              // 0x4
    INT TriangleCount;                      // 0x8
    FRawIndexBuffer IndexBuffer;            // 0xc
};

// The corners and triangles that all squares share: 0x338 bytes or more.
struct FOceanPatchShapes {
    BYTE unk_0[0x28];
    FOceanPatchStream Streams[4];           // 0x28: one for each level
    FOceanPatch Patches[4][3];              // 0x98: by the level
};

// A place in the grid: what lies there, null for nothing, and by how many quarter turns.
struct FOceanPatchCell {
    FOceanPatch *Patch;
    INT Turns;
};

// Engine.OceanPatchSet: 0x48 bytes
// VIEW: part of UOceanPatchSet, to be joined with campaign/water/ocean_patch_set.cpp
class UOceanPatchSet : public UObject {
public:
    FOceanPatchShapes *Shapes;              // 0x28
    INT unk_2c;
    INT unk_30;
    INT unk_34;
    DWORD Width;                            // 0x38: of the grid
    DWORD Height;                           // 0x3c
    FOceanPatchCell *Cells;                 // 0x40
    INT unk_44;
};

#endif // CAMPAIGN_WATER_OCEAN_PATCHES_H
