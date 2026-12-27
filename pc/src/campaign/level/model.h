// model.h -- UModel, a brush or the solid part of a level as a tree of planes, and UPolys
//
// Sizes and offsets come from the serializers named at each structure and from the constructor of
// UModel at 0x853c0. Names of members are taken over from Versus where the use agrees; the names
// of structures without a counterpart are invented. unk_<offset> members are saved but not yet
// understood.
#ifndef CAMPAIGN_LEVEL_MODEL_H
#define CAMPAIGN_LEVEL_MODEL_H

#include "../core/array_archive.h"
#include "../render/projector_info.h"
#include "../render/vertex_streams.h"
#include "primitive.h"

class ABrush;
class FPoly;
class AZoneInfo;
class UMaterial;

// A set of up to 128 zones, one bit each. The name is invented.
struct FZoneSet {
    DWORD Bits[4];

    FZoneSet() { Clear(); }
    FZoneSet(INT Zone)
    {
        Clear();
        Set(Zone);
    }
    FZoneSet(const FZoneSet &Other)
    {
        for (INT i = 0; i < 4; i++)
            Bits[i] = Other.Bits[i];
    }
    void operator=(QWORD Old);                   // 0x7f900, from the sets of older files
    FZoneSet &operator=(const FZoneSet &Other)
    {
        for (INT i = 0; i < 4; i++)
            Bits[i] = Other.Bits[i];
        return *this;
    }

    void Clear()
    {
        for (INT i = 0; i < 4; i++)
            Bits[i] = 0;
    }
    void  Set(INT Zone) { Bits[Zone >> 5] |= 1 << (Zone & 31); }
    UBOOL Test(INT Zone) const { return Bits[Zone >> 5] & (1 << (Zone & 31)); }
    void operator|=(const FZoneSet &Other)
    {
        for (INT i = 0; i < 4; i++)
            Bits[i] |= Other.Bits[i];
    }
};

FArchive &operator<<(FArchive &Ar, FZoneSet &Zones);        // 0x7f960

// One use of a point by a node (0x836e0).
struct FVert {
    INT pVertex;        // index into Points
    INT iSide;          // unproved

    friend FArchive &operator<<(FArchive &Ar, FVert &Vert)
    {
        return Ar << *(FCompactIndex *)&Vert.pVertex << *(FCompactIndex *)&Vert.iSide;
    }
};

// A projector on a node and the outline of its picture there: 0x10 bytes (0x84300). The names are invented.
struct FBspNodeProjector {
    UProjectorRenderInfo *Projector;    // the class is unproved
    TArray<FVector>       Points;       // 0x04

    friend FArchive &operator<<(FArchive &Ar, FBspNodeProjector &Item)
    {
        return Ar << *(UObject **)&Item.Projector << Item.Points;
    }
};

// Bits of NodeFlags. The first two keep a node from parting solid from open space; the last two say on which
// side of the plane a sphere lies (0x199be0). The names are invented.
enum {
    NODEFLAG_Unk01       = 0x01,
    NODEFLAG_Unk20       = 0x20,
    NODEFLAG_SphereFront = 0x40,
    NODEFLAG_SphereBack  = 0x80
};

// A node of the tree, 0x80 bytes (0x84830, constructor inside 0x85000).
struct FBspNode {
    FPlane         Plane;           // 0x00
    FZoneSet       ZoneMask;        // 0x10
    INT            iVertPool;       // 0x20, index into Verts; unproved
    INT            iSurf;           // 0x24, index into Surfs, proved by PostLoad
    INT            iChild[2];       // 0x28, back then front; unproved
    INT            iPlane;          // 0x30, unproved
    FPlane         unk_34;          // a plane or a sphere
    FPlane         unk_44;          // a plane or a sphere
    INT            iCollisionBound; // 0x54, unproved
    INT            iRenderBound;    // 0x58, unproved
    BYTE           iZone[2];        // 0x5c, unproved
    BYTE           NumVertices;     // 0x5e, unproved
    BYTE           NodeFlags;       // 0x5f, the upper three bits are cleared when a file is read
    INT            iLeaf[2];        // 0x60, unproved
    INT            unk_68;
    INT            unk_6c;
    TArray<FBspNodeProjector> Projectors;   // 0x70, name invented
    INT            unk_7c;          // 0 at first and when a file is read

    FBspNode() : unk_7c(0) {}

    // Whether the plane parts solid from open space (0x199180), and whether the space on one side of it is
    // open when the space around the node is (0x1991b0). The names are those Versus uses; both are invented.
    UBOOL IsDividing(DWORD ExtraFlags = 0) const
    {
        return NumVertices > 0 && !(NodeFlags & (NODEFLAG_Unk20 | NODEFLAG_Unk01 | ExtraFlags));
    }
    UBOOL ChildOutside(INT Child, UBOOL Outside, DWORD ExtraFlags = 0) const
    {
        return Child ? (Outside || IsDividing(ExtraFlags)) : (Outside && !IsDividing(ExtraFlags));
    }
};

// A surface, 0x7c bytes (0x7f520, constructor 0x82540).
struct FBspSurf {
    UMaterial  *Material;           // 0x00, an object
    DWORD       PolyFlags;          // 0x04, bit 28 is cleared when a file is read
    INT         pBase;              // 0x08, index into Points of a point on the plane; first of four compact indices
    INT         unk_c;
    INT         unk_10;
    INT         unk_14;
    INT         unk_18;             // -1 at first
    INT         unk_1c;
    AActor     *Actor;              // 0x20, an object; its class is unproved
    TSArray<INT> Nodes;             // 0x24, the nodes that lie on the surface, filled by PostLoad
    FPlane      Plane;              // 0x2c
    INT         unk_3c[5];          // -1 at first
    INT         unk_50;
    DWORD       unk_54;
    DWORD       unk_58;
    UObject    *Lights[4];          // 0x5c, the lights that shine on it
    FLOAT       unk_6c;             // 0.9 at first
    FLOAT       unk_70;             // 1000 at first
    FLOAT       unk_74;             // 1 at first
    FLOAT       unk_78;             // 1 at first

    FBspSurf();                     // 0x82540
};

// A convex piece of the space between the planes, 0x14 bytes (0x7eb40).
struct FLeaf {
    INT              iZone;         // the zone the leaf belongs to; the name is that of Versus
    INT              unk_4;
    INT              unk_8;
    BYTE             unk_c[0x8];    // saved as one piece of eight bytes
};

// A zone of the level, 0x80 bytes (0x824a0, constructor 0x83d00).
struct FZoneProperties {
    AZoneInfo   *ZoneActor;         // 0x00
    FLOAT        LastRenderTime;    // 0x04, unproved
    FZoneSet     Connectivity;      // 0x08, unproved
    FZoneSet     Visibility;        // 0x18, unproved
    FZoneSet     unk_28;
    FZoneSet     unk_38;
    FZoneSet     unk_48;
    FZoneSet     unk_58;
    TArray<AActor *> Actors;        // 0x68, the actors in the zone; not saved, the name is invented
    TArray<INT>  unk_74;
};

// The place of a surface in a light map, 0xc0 bytes (0x7ebd0). The name is invented.
struct FLightMapSurface {
    INT     unk_0;
    INT     unk_4;
    FMatrix unk_8;
    FMatrix unk_48;
    FVector unk_88;
    FVector unk_94;
    FVector unk_a0;
    BYTE    unk_ac;
    BYTE    unk_ad;
    INT     unk_b0;
    INT     unk_b4;
    INT     unk_b8;
    INT     unk_bc;
};

// The points of a light map as bytes, 0x18 bytes (0x82590). The name is invented.
struct FLightMapData {
    UObject       *Object;          // 0x00
    TSArray<BYTE>  Data;            // 0x04
    INT            unk_c;
    INT            unk_10;
    INT            unk_14;
};

// How an archive stores the parts of a model.
FArchive &operator<<(FArchive &Ar, FBspNode &Node);             // 0x84830
FArchive &operator<<(FArchive &Ar, FBspSurf &Surf);             // 0x7f520
FArchive &operator<<(FArchive &Ar, FLeaf &Leaf);                // 0x7eb40
FArchive &operator<<(FArchive &Ar, FZoneProperties &Zone);      // 0x824a0
FArchive &operator<<(FArchive &Ar, FLightMapSurface &Surface);  // 0x7ebd0
FArchive &operator<<(FArchive &Ar, FLightMapData &Data);        // 0x82590
FArchive &operator<<(FArchive &Ar, FPoly &Poly);                // 0x7f760

// A polygon of the editor, 0x1a0 bytes (0x7f760).
class FPoly {
public:
    enum { MAX_VERTICES = 16 };

    FVector    Base;                    // 0x000
    FVector    Normal;                  // 0x00c
    FVector    unk_18;
    FVector    unk_24;
    FVector    Vertex[MAX_VERTICES];    // 0x030
    DWORD      PolyFlags;               // 0x0f0, bit 28 is cleared when a file is read
    UObject   *unk_f4;                  // saved as an object
    UMaterial *Material;                // 0x0f8
    FName      unk_fc;
    INT        NumVertices;             // 0x100
    INT        unk_104;                 // two compact indices
    INT        unk_108;
    BYTE       unk_10c[0x90];
    INT        unk_19c;             // 0 when a file is read
};

// Engine.Polys: 0x38 bytes, 24 virtual functions
class UPolys : public UObject {
public:
    virtual void Serialize(FArchive &Ar);

    TTransArray<FPoly> Element;     // 0x28, name unproved

    UPolys() : Element(this) {}

    DECLARE_LAZY_CLASS_IN(UPolys, L"Engine")
};

// Engine.Model: 0x120 bytes, 33 virtual functions (table at 0x110c1778)
class UModel : public UPrimitive {
public:
    UModel() : Nodes(this), Verts(this), Vectors(this), Points(this), Surfs(this) {}
    UModel(ABrush *InOwner, UBOOL InRootOutside = 1);       // 0x853c0

    virtual ~UModel() { ConditionalDestroy(); }
    void ModifyPolys(UBOOL Unused);                         // 0x7e2c0, name invented
    void ShrinkModel();                                     // 0x830f0
    void UpdateAfterCopy();                                 // 0x7e310, does nothing; name invented
    virtual void PostLoad();                                // 0x80590
    virtual void Destroy();                                 // 0x84c00
    virtual void Serialize(FArchive &Ar);                   // 0x851c0
    virtual UBOOL PointCheck(FCheckResult &Result, AActor *Owner, FVector Location, FVector Extent,
                             DWORD ExtraNodeFlags);         // 0x19aa00
    // Whether nothing of the tree of planes lies between two places. The name is that of the engine's line checks.
    BYTE FastLineCheck(FVector End, FVector Start);            // 0x199400
    FPointRegion PointRegion(AZoneInfo *Zone, FVector Location) const;  // 0x199ad0
    void MarkSphereSides(const FSphere &Sphere);                // 0x199c70, name invented
    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, FVector End, FVector Start,
                            FVector Extent, DWORD TraceFlags);  // 0x19b9b0
    virtual FBox GetRenderBoundingBox(const AActor *Owner);     // 0x199070
    virtual FBox GetCollisionBoundingBox(const AActor *Owner);  // 0x199e50
    virtual void RebuildLighting(AActor *Owner, UBOOL bOption);  // 0x1b6780
    virtual FVector GetEncroachExtent(AActor *Owner);           // 0x199200
    virtual FVector GetEncroachCenter(AActor *Owner);           // 0x199260
    virtual void VirtualSlot32(INT Option1, INT Option2);       // 0xa9e00

    UPolys                      *Polys;             // 0x54
    TTransArray<FBspNode>        Nodes;             // 0x58
    TTransArray<FVert>           Verts;             // 0x68
    TTransArray<FVector>         Vectors;           // 0x78
    TTransArray<FVector>         Points;            // 0x88
    TTransArray<FBspSurf>        Surfs;             // 0x98
    TArray<FLightMapSurface>     LightMap;          // 0xa8, name unproved
    TArray<FLightMapData>        LightMapData;      // 0xb4, name invented
    TArray<FBox>                 Bounds;            // 0xc0, name unproved
    TArray<INT>                  LeafHulls;         // 0xcc
    TArray<FLeaf>                Leaves;            // 0xd8, name unproved
    TArray<AActor *>             Lights;            // 0xe4, objects; name and class unproved
    TArray<FBspVertexStream>     VertexStreams;     // 0xf0, name invented
    TArray<FRawIndexBuffer>      IndexBuffers;      // 0xfc, name invented
    UBOOL                        RootOutside;       // 0x108
    INT                          unk_10c;           // saved
    INT                          unk_110;
    INT                          unk_114;           // saved
    INT                          NumZones;          // 0x118
    FZoneProperties             *Zones;             // 0x11c, allocated with new[]

    DECLARE_LAZY_CLASS_IN(UModel, L"Engine")
};

#endif // CAMPAIGN_LEVEL_MODEL_H
