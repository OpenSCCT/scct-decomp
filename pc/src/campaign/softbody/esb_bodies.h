// esb_bodies.h -- the soft bodies of the game: ropes, cloth, strip doors and the shapes of the editor
//
// The class names come from the class registrations. The names of the members follow the Versus sources or are
// invented.
#ifndef CAMPAIGN_SOFTBODY_ESB_BODIES_H
#define CAMPAIGN_SOFTBODY_ESB_BODIES_H

#include "../level/check_result.h"
#include "../render/render_interface.h"
#include "../static_mesh/line_box_intersection.h"
#include "soft_body.h"

enum { INDEX_NONE = -1 };

// How near two stretches come to each other.                                                   0x3fa230
FLOAT SegmentSegmentDist(const FVector &P0, const FVector &P1, const FVector &Q0, const FVector &Q1);
// Where a ray meets a triangle. The name is invented.                                          0x3fa9e0
UBOOL RayTriangleIntersect(const FVector &Origin, const FVector &Direction, const FVector &A, const FVector &B,
                           const FVector &C, const FVector &Normal, FLOAT &T, FLOAT &U, FLOAT &V);

// Echelon.ESBRope: a chain of particles drawn as a tube
class UESBRope : public UESoftBody {
public:
    INT                   HitParticles[2];  // 0x1fc: the ends of the link that was hit last
    INT                   NumSides;         // 0x204: of the tube
    INT                   RingSize;         // 0x208: vertices around the tube, one more than there are sides
    FLOAT                 StepU;            // 0x20c: of the texture from one side to the next
    FLOAT                 StepAngle;        // 0x210
    FSoftBodyVertexStream VertexStream;     // 0x214
    FRawIndexBuffer       IndexBuffer;      // 0x238

    UESBRope() {}                                                                           // 0x37d200
    UESBRope(AActor *InOwner, INT InNumSides);                                              // 0x37d330
    virtual ~UESBRope() { ConditionalDestroy(); }                                           // 0x37d2b0

    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, FVector End, FVector Start,
                            FVector Extent, DWORD TraceFlags);                              // 25: 0x37b1f0
    virtual void Render(FDynamicActor *Actor, FLevelSceneNode *SceneNode, void *unk1, FDynamicLightLink *Lights,
                        void *unk2, FRenderInterface *RI, INT Option);                      // 32: 0x37af70
    virtual void BuildRenderData();                                                         // 33: 0x37b550
    virtual void SerializeStreams(FArchive &Ar);                                            // 36: 0x37d160
    virtual void Update();                                                                  // 38: 0x37af50
    virtual void BulletHit(const FVector &Momentum);                                        // 54: 0x37b120

    DECLARE_LAZY_CLASS_IN(UESBRope, L"Echelon")
};

// Echelon.ESBPatch: a grid of particles, cloth
class UESBPatch : public UESoftBody {
public:
    INT                   HitParticles[4];  // 0x1fc: the corners of the quad that was hit last
    FSoftBodyVertexStream VertexStream;     // 0x20c
    FRawIndexBuffer       IndexBuffer;      // 0x230

    UESBPatch() {}                                                                          // 0x378690
    UESBPatch(AActor *InOwner);                                                             // 0x3787c0
    virtual ~UESBPatch() { ConditionalDestroy(); }                                          // 0x378740

    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, FVector End, FVector Start,
                            FVector Extent, DWORD TraceFlags);                              // 25: 0x3748f0
    virtual void Render(FDynamicActor *Actor, FLevelSceneNode *SceneNode, void *unk1, FDynamicLightLink *Lights,
                        void *unk2, FRenderInterface *RI, INT Option);                      // 32: 0x374660
    virtual void BuildRenderData();                                                         // 33: 0x374e90
    virtual void SerializeStreams(FArchive &Ar);                                            // 36: 0x378630
    virtual void Update();                                                                  // 38: 0x3746f0
    virtual void BulletHit(const FVector &Momentum);                                        // 54: 0x374840

    DECLARE_LAZY_CLASS_IN(UESBPatch, L"Echelon")
};

// Echelon.ESBStripDoor: strips that hang side by side
class UESBStripDoor : public UESBPatch {
public:
    UESBStripDoor() {}                                                                      // 0x37ae40
    UESBStripDoor(AActor *InOwner);                                                         // 0x37ae90
    virtual ~UESBStripDoor() { ConditionalDestroy(); }

    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, FVector End, FVector Start,
                            FVector Extent, DWORD TraceFlags);                              // 25: 0x378a20
    virtual void BuildRenderData();                                                         // 33: 0x378fd0

    DECLARE_LAZY_CLASS_IN(UESBStripDoor, L"Echelon")
};

#pragma pack(push, 4)

// A triangle of a shape: 0x3c bytes.
struct FESBTriangle {
    INT     Corners[3];                     // into Corners of the body
    INT     Edges[3];                       // 0x0c
    FVector Normal;                         // 0x18
    FVector TangentX;                       // 0x24
    FVector TangentY;                       // 0x30

    friend FArchive &operator<<(FArchive &Ar, FESBTriangle &T);                     // 0x371210
};

// A corner of a shape: 0x28 bytes.
struct FESBCorner {
    INT     Particle;
    FVector Normal;                         // 0x04
    BYTE    unk_10[0x18];

    friend FArchive &operator<<(FArchive &Ar, FESBCorner &C);                       // 0x371360
};

// What each of FESBTriangle::Edges counts in: 0x40 bytes.
struct FESBEdge {
    INT     A;
    INT     B;
    FVector unk_8;
    FVector unk_14;
    BYTE    unk_20[0x18];
    INT     unk_38;
    INT     unk_3c;

    friend FArchive &operator<<(FArchive &Ar, FESBEdge &E);                         // 0x3712b0
};

// Echelon.ESBCustom: a shape that the editor makes from a brush
class UESBCustom : public UESoftBody {
public:
    FSoftBodyVertexStream  VertexStream;    // 0x1fc
    FRawIndexBuffer        IndexBuffer;     // 0x220
    TArray<FESBTriangle>   Triangles;       // 0x24c
    TArray<FESBCorner>     Corners;         // 0x258
    TArray<TArray<INT> >   unk_264;
    TArray<FESBEdge>       Edges;           // 0x270
    TArray<INT>            unk_27c;
    INT                    HitTriangle;     // 0x288
    SQWORD                 LastNormalsTime; // 0x28c: when the triangles got their normals
    INT                    SubDivision;     // 0x294

    UESBCustom() : HitTriangle(INDEX_NONE) {}                                               // 0x374250
    UESBCustom(AActor *InOwner);                                                            // 0x3744e0
    virtual ~UESBCustom() { ConditionalDestroy(); }

    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, FVector End, FVector Start,
                            FVector Extent, DWORD TraceFlags);                              // 25: 0x371bd0
    virtual void Render(FDynamicActor *Actor, FLevelSceneNode *SceneNode, void *unk1, FDynamicLightLink *Lights,
                        void *unk2, FRenderInterface *RI, INT Option);                      // 32: 0x370a80
    virtual void BuildRenderData();                                                         // 33: 0x372630
    virtual void SerializeStreams(FArchive &Ar);                                            // 36: 0x374170
    virtual void Update();                                                                  // 38: 0x370b10
    virtual void BulletHit(const FVector &Momentum);                                        // 54: 0x371910
    virtual void UpdateNormals();                                                           // 66: 0x371650

    void SetSubDivision(INT NewSubDivision);                                                // 0x3725c0

    DECLARE_LAZY_CLASS_IN(UESBCustom, L"Echelon")
};

#pragma pack(pop)

#endif // CAMPAIGN_SOFTBODY_ESB_BODIES_H
