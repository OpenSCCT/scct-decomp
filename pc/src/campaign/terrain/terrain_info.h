// terrain_info.h -- ATerrainInfo, a landscape made from a height map
//
// The members are those that the retail script package declares.
#ifndef CAMPAIGN_TERRAIN_TERRAIN_INFO_H
#define CAMPAIGN_TERRAIN_TERRAIN_INFO_H

#include "../actor/level_infos.h"

class UTerrainPrimitive;
class UTerrainSector;

// Engine.TerrainInfo.TerrainLayer: 0x2c bytes
struct FTerrainLayer {
    UTexture *Texture;
    UTexture *AlphaMap;
    FLOAT     UScale;
    FLOAT     VScale;
    FLOAT     UPan;
    FLOAT     VPan;
    BYTE      TextureMapAxis;       // ETexMapAxis
    FLOAT     TextureRotation;
    FRotator  LayerRotation;
};

// Engine.TerrainInfo.DecorationLayer: 0x50 bytes
struct FDecorationLayer {
    INT          ShowOnTerrain;
    UTexture    *ScaleMap;
    UTexture    *DensityMap;
    UTexture    *ColorMap;
    UStaticMesh *StaticMesh;
    FLOAT        ScaleMultiplier[6];    // a RangeVector
    FLOAT        FadeoutRadius[2];      // a Range
    FLOAT        DensityMultiplier[2];  // a Range
    INT          MaxPerQuad;
    INT          Seed;
    INT          AlignToTerrain;
    BYTE         DrawOrder;             // ESortOrder
    INT          ShowOnInvisibleTerrain;
};

struct FDecorationLayerData;
struct FTerrainNormalPair;

// Engine.TerrainInfo: 0x930 bytes
class ATerrainInfo : public AInfo {
public:
    UTexture                      *TerrainMap;          // 0x2b4
    FVector                        TerrainScale;        // 0x2b8
    FTerrainLayer                  Layers[32];          // 0x2c4
    TArrayNoInit<FDecorationLayer> DecoLayers;          // 0x844
    DWORD                          Inverted : 1;        // 0x850
    TArrayNoInit<FDecorationLayerData *> DecoLayerData; // 0x854, holds the structures themselves
    TArrayNoInit<UTerrainSector *> Sectors;             // 0x860
    TArrayNoInit<FVector>          Vertices;            // 0x86c
    INT                            HeightmapX;          // 0x878
    INT                            HeightmapY;          // 0x87c
    INT                            SectorsX;            // 0x880
    INT                            SectorsY;            // 0x884
    UTerrainPrimitive             *Primitive;           // 0x888
    TArrayNoInit<FTerrainNormalPair *> FaceNormals;     // 0x88c, holds the structures themselves
    FCoords                        ToWorld;             // 0x898
    FCoords                        ToHeightmap;         // 0x8c8
    TArrayNoInit<INT>              SelectedVertices;    // 0x8f8
    INT                            ShowGrid;            // 0x904
    TArrayNoInit<INT>              QuadVisibilityBitmap;    // 0x908
    TArrayNoInit<INT>              EdgeTurnBitmap;      // 0x914
    UTexture                      *OldTerrainMap;       // 0x920
    TArrayNoInit<BYTE>             OldHeightmap;        // 0x924

    DECLARE_LAZY_CLASS_IN(ATerrainInfo, L"Engine")
};

#endif // CAMPAIGN_TERRAIN_TERRAIN_INFO_H
