// versus_beam_emitter_render_types.h -- what a beam emitter needs to draw itself
//
// Offsets and slots are read from UBeamEmitter::RenderParticles and from the sprite emitter's
// render function, which reaches the same objects (versus_sprite_emitter.h). UParticleMaterial's
// members are those of versus_d3d_material_types.h.
#ifndef VERSUS_BEAM_EMITTER_RENDER_TYPES_H
#define VERSUS_BEAM_EMITTER_RENDER_TYPES_H

#define VECTOR_COPY_CONSTRUCTOR    // its copies of a vector load each member from the source
#include "versus_beam_emitter_types.h"

#pragma pack(push, 4)

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}
    FCoords operator/(const FRotator &Rotation) const;      // RVA 0x411a0
    FCoords operator+(const FVector &Point) const;          // RVA 0x7c470
};
void ASMTransformPoint(const FCoords &Coords, const FVector &In, FVector &Out);    // RVA 0x40a30

struct FGlobalMath {
    FCoords UnitCoords;

    void SinCos(INT Angle, FLOAT *Sine, FLOAT *Cosine);
};
extern FGlobalMath GMath;
extern FMatrix GIdentityMatrix;

struct FSphere : public FPlane {
    FSphere(const FVector &Center, FLOAT Radius) : FPlane(Center, Radius) {}
};

class FVertexStream {
public:
    virtual void VirtualSlot0();
};

class FIndexBuffer {
public:
    virtual void VirtualSlot0();
};

struct FBeamVertex {
    FVector Position;
    FColor Diffuse;
    FLOAT U;
    FLOAT V;
};

// A vertex stream that owns its vertices. Its name in the executable is not recovered.
class UnnamedClass_b29a0 : public FVertexStream {
public:
    UnnamedClass_b29a0();                                   // RVA 0xb29a0
    virtual void VirtualSlot0();

    TArray<FBeamVertex> Vertices;
    unsigned __int64 CacheId;
};

class FRawIndexBuffer : public FIndexBuffer {
public:
    FRawIndexBuffer();                                      // RVA 0x1126e0
    virtual void VirtualSlot0();

    TArray<_WORD> Indices;
    unsigned __int64 CacheId;
    INT Revision;
};

class UParticleMaterial : public UObject {
public:
    BYTE unk_28[0x4c - 0x28];
    INT ParticleBlending;
    UBOOL BlendBetweenSubdivisions;
    UBOOL RenderTwoSided;
    UBOOL UseTFactor;
    UTexture *BitmapMaterial;
    UBOOL AlphaTest;
    INT AlphaRef;
    UBOOL ZTest;
    UBOOL ZWrite;
    UBOOL Wireframe;
    DWORD AcceptsProjectors : 1;
};

class AEmitter {
public:
    virtual void VirtualSlot0();

    // The emitter's rotation and position, without its scale.
    FMatrix ParticleToWorld() const
    {
        return FRotationMatrix(Rotation) * FTranslationMatrix(Location);
    }

    BYTE unk_4[0x80 - 0x4];
    FVector Location;
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;
    BYTE unk_ec[0x35c - 0xec];
    UParticleMaterial *ParticleMaterial;
};

class FLevelSceneNode {
public:
    BYTE unk_0[0x194];
    FVector ViewOrigin;    // guess: the camera's position
};

class FRenderInterface;

class FRenderTransformTarget {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void EnableLighting(FRenderInterface *RI, INT Dynamic, INT Static, INT Modulate,
                                INT LightingOnly, FSphere LightSphere);
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void VirtualSlot7();
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Index, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UParticleMaterial *Material, INT Flags);
};

class FRenderInterface {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual INT SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
                               INT MaxIndex);

    void EnableLighting(INT Dynamic, INT Static, INT Modulate, INT LightingOnly,
                        FSphere LightSphere)
    {
        TransformTarget->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
    }
    void SetTransform(INT Type, const FMatrix &Matrix)
    {
        TransformTarget->SetTransform(this, Type, Matrix);
    }
    void SetMaterial(UParticleMaterial *Material, INT Flags)
    {
        TransformTarget->SetMaterial(this, Material, Flags);
    }
    INT SetDynamicStream(INT Index, FVertexStream *Stream)
    {
        return TransformTarget->SetDynamicStream(this, Index, Stream);
    }

    BYTE unk_4[0x14 - 0x4];
    FRenderTransformTarget *TransformTarget;
};

#pragma pack(pop)

#endif // VERSUS_BEAM_EMITTER_RENDER_TYPES_H
