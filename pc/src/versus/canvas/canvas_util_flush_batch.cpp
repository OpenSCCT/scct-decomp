// Work item 0351: FCanvasUtil members, RVA 0x111f50-0x112415 (LTCG unit).
// Layout follows w3_item_0207 (FCanvasUtil: type 0x04, material 0x08,
// primitive count 0x0c, render interface 0x10, projection 0x54, vertices 0x94).
// Retail passes `this` in EAX (DrawTile variants) or ESI (the batch helpers).
// Names of the render-interface slots and of the 0x112180/0x112240/0x1122a0
// members are neutral guesses.
// try_ltcg.py /O2 /Gy with all four Driver_* roots: DrawTile (0x111f50) and
// FlushBatch (0x112240) MATCH; BeginBatch (0x112180) and DrawBlendTile
// (0x1122a0) are near misses (FPlane temp / zero-register allocation, and the
// register LTCG picks for the 0x112ab0 Points argument).

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/output_device.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "../materials/material.h"
#include "canvas_util.h"
#include "../core/array_new.h"

extern FMatrix GIdentityMatrix;            // 0x10cc9560

// Neutral: the static blend material built by 0x1122a0 (UFinalBlend-like).
class UnnamedBlend_1122a0 : public UMaterial
{
public:
    BYTE unk_4[0x48];
    UMaterial *Material;        // 0x4c
    BYTE FrameBufferBlending;   // 0x50
    BYTE unk_51[3];
    DWORD ZWrite : 1;           // 0x54 bit 0
    DWORD TwoSided : 1;         // bit 1
    DWORD ZTest : 1;            // bit 2
    DWORD AlphaTest : 1;        // bit 3
    BYTE AlphaRef;              // 0x58
};
class UClass;
class UObject;
class FOutputDevice;
UObject *StaticConstructObject(UClass *Class, UObject *Outer, INT Name, DWORD Flags,
                               UObject *Template, FOutputDevice *Error, UObject *A, UObject *B);
extern UClass UnnamedBlend_1122a0_Class;    // 0x10cc4470
extern UObject *GTransientPackage;          // 0x10c925b4
extern void (*GUnnamedHook_cc4574)(UObject *);  // 0x10cc4574
extern UnnamedBlend_1122a0 *FCanvasUtil_BlendMaterial;  // 0x10c9231c, was a local static

struct FUnnamedRoots { BYTE unk_0[0x28]; FArray Roots; };
extern FUnnamedRoots *GUnnamedRoots_c92540;  // 0x10c92540

class FRenderInterface;
class FRenderInterfaceSub
{
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2(); virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void SetLight(FRenderInterface *RI, INT A, INT B, INT C, INT D, FPlane Color);  // 0x14
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &M);         // 0x18
    virtual void VirtualSlot7();
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Type, FCanvasUtil *Stream);   // 0x20
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *M, INT A);                 // 0x24
};
class FRenderInterface
{
public:
    virtual void PushState();                                   // 0x00
    virtual void PopState();                                    // 0x04
    virtual void VirtualSlot2(); virtual void VirtualSlot3();
    virtual void VirtualSlot4(); virtual void VirtualSlot5(); virtual void VirtualSlot6();
    virtual void SetCullMode(INT Mode);                         // 0x1c
    virtual void VirtualSlot8();
    virtual void Clear(UBOOL A, UBOOL B, UBOOL C, FColor Color);    // 0x24
    virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14(); virtual void VirtualSlot15();
    virtual void VirtualSlot16(); virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual void VirtualSlot20(); virtual void VirtualSlot21(); virtual void VirtualSlot22();
    virtual void SetZBias(INT A, INT B);                        // 0x5c
    virtual void VirtualSlot24();
    virtual void DrawPrimitive(INT Type, INT BaseIndex, INT NumPrimitives, INT MinIndex, INT MaxIndex); // 0x64
    BYTE unk_4[0x10];
    FRenderInterfaceSub *Sub;   // 0x14
};

struct FCanvasVertexArray
{
    FCanvasVertex *Data;
    INT ArrayNum;
    INT ArrayMax;
    INT Add(INT Count, INT ElementSize);
};

void FCanvasUtil::DrawTile(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FLOAT U1, FLOAT V1,
                           FLOAT U2, FLOAT V2, FLOAT Z, UMaterial *InMaterial, FColor Color)
{
    if (PrimitiveType != 0 || Material != InMaterial || Vertices.ArrayNum + 6 > 0x552)
    {
        Flush();
        PrimitiveType = 0;
        Material = InMaterial;
    }
    INT USize, VSize;
    if (InMaterial) { USize = InMaterial->MaterialUSize(); VSize = InMaterial->MaterialVSize(); }
    else { USize = 1; VSize = 1; }
    FLOAT UScale = 1.f / USize, VScale = 1.f / VSize;
    new (Vertices) FCanvasVertex(X1, Y1, Z, Color, U1 * UScale, V1 * VScale);
    new (Vertices) FCanvasVertex(X2, Y1, Z, Color, U2 * UScale, V1 * VScale);
    new (Vertices) FCanvasVertex(X2, Y2, Z, Color, U2 * UScale, V2 * VScale);
    new (Vertices) FCanvasVertex(X1, Y1, Z, Color, U1 * UScale, V1 * VScale);
    new (Vertices) FCanvasVertex(X2, Y2, Z, Color, U2 * UScale, V2 * VScale);
    new (Vertices) FCanvasVertex(X1, Y2, Z, Color, U1 * UScale, V2 * VScale);
    NumPrimitives += 2;
}

void FCanvasUtil::BeginBatch()
{
    RI->PushState();
    RI->Clear(0, 0, 0, FColor(0, 0, 0, 255));
    RI->Sub->SetTransform(RI, 0, GIdentityMatrix);
    RI->Sub->SetTransform(RI, 1, GIdentityMatrix);
    RI->Sub->SetTransform(RI, 2, ScreenToClip);
    const FVector &V = GMath_Zero;
    RI->Sub->SetLight(RI, 0, 1, 0, 0, FPlane(V.X, V.Y, V.Z, 0.f));
    RI->SetZBias(0, 0);
    RI->SetCullMode(2);
}

void FCanvasUtil::FlushBatch()
{
    if (NumPrimitives > 0)
    {
        INT BaseIndex = RI->Sub->SetDynamicStream(RI, 0, this);
        RI->Sub->SetMaterial(RI, Material, 0);
        RI->DrawPrimitive(PrimitiveType, BaseIndex, NumPrimitives, 0, Vertices.ArrayNum - 1);
        Vertices.ArrayNum = 0;
        NumPrimitives = 0;
    }
}

void FCanvasUtil::DrawBlendedQuad(const FVector *Points, FLOAT A2, FLOAT A3, FLOAT A4, FLOAT A5, UMaterial *Material,
                                FColor A7, FColor A8, FColor A9, FColor A10, BYTE Blending,
                                UBOOL ZWrite, UBOOL ZTest)
{
    if (!FCanvasUtil_BlendMaterial)
    {
        UObject *Obj = StaticConstructObject(&UnnamedBlend_1122a0_Class, GTransientPackage, 0, 0, 0, GError, 0, 0);
        if (Obj)
            GUnnamedHook_cc4574(Obj);
        FCanvasUtil_BlendMaterial = (UnnamedBlend_1122a0 *)Obj;
        FArray &Roots = GUnnamedRoots_c92540->Roots;
        ((void **)Roots.Data)[Roots.Add(1, 4)] = &FCanvasUtil_BlendMaterial;
        FCanvasUtil_BlendMaterial->AlphaTest = 0;
        FCanvasUtil_BlendMaterial->TwoSided = 1;
        FCanvasUtil_BlendMaterial->AlphaRef = 0;
    }
    if (Material == FCanvasUtil_BlendMaterial &&
        (FCanvasUtil_BlendMaterial->Material != Material ||
         FCanvasUtil_BlendMaterial->ZWrite != ZWrite ||
         FCanvasUtil_BlendMaterial->ZTest != ZTest ||
         FCanvasUtil_BlendMaterial->FrameBufferBlending != Blending))
        FlushBatch();
    FCanvasUtil_BlendMaterial->Material = Material;
    FCanvasUtil_BlendMaterial->ZWrite = ZWrite;
    FCanvasUtil_BlendMaterial->ZTest = ZTest;
    FCanvasUtil_BlendMaterial->FrameBufferBlending = Blending;
    if (PrimitiveType != 0 || Material != FCanvasUtil_BlendMaterial || Vertices.ArrayNum + 6 > 0x552)
    {
        FlushBatch();
        PrimitiveType = 0;
        Material = FCanvasUtil_BlendMaterial;
    }
    AddQuad(Points, A2, A3, A4, A5, A7, A8, A9, A10);
}

// Scaffolding for the link, not part of the unit: stand-in bodies for the
// LTCG callees (retail 0x111c60 Flush, 0x112ab0) and drivers.
void ExtFlush(void *);
void ExtDraw(void *, const FVector *, FColor, FColor);
__declspec(noinline) void FCanvasUtil::Flush()
{
    if (NumPrimitives > 0)
    {
        RI->PushState();
        RI->Clear(0, 0, 0, FColor(0, 0, 0, 255));
        RI->Sub->SetTransform(RI, 0, GIdentityMatrix);
        RI->Sub->SetTransform(RI, 1, GIdentityMatrix);
        RI->Sub->SetTransform(RI, 2, ScreenToClip);
        INT BaseIndex = RI->Sub->SetDynamicStream(RI, 0, this);
        const FVector &V = GMath_Zero;
        RI->Sub->SetLight(RI, 0, 1, 0, 0, FPlane(V.X, V.Y, V.Z, 0.f));
        RI->Sub->SetMaterial(RI, Material, 0);
        RI->SetZBias(0, 0);
        RI->SetCullMode(2);
        RI->DrawPrimitive(PrimitiveType, BaseIndex, NumPrimitives, 0, Vertices.ArrayNum - 1);
        RI->PopState();
        Vertices.ArrayNum = 0;
        NumPrimitives = 0;
    }
}
__declspec(noinline) void FCanvasUtil::AddQuad(const FVector *Points, FLOAT A2, FLOAT A3, FLOAT A4, FLOAT A5,
                                                         FColor A7, FColor A8, FColor A9, FColor A10)
{
    new (Vertices) FCanvasVertex(Points[0], A7, A2, A3);
    new (Vertices) FCanvasVertex(Points[2], A8, A4, A3);
    new (Vertices) FCanvasVertex(Points[1], A9, A4, A5);
    new (Vertices) FCanvasVertex(Points[0], A7, A2, A3);
    new (Vertices) FCanvasVertex(Points[1], A9, A4, A5);
    new (Vertices) FCanvasVertex(Points[3], A10, A2, A5);
    NumPrimitives += 2;
}
void Escape(void *);
FCanvasUtil *MakeCanvas();
void Driver_111f50(FLOAT *F, UMaterial *M, FColor Col)
{
    MakeCanvas()->DrawTile(F[0], F[1], F[2], F[3], F[4], F[5], F[6], F[7], F[8], M, Col);
}
struct UnnamedOwner_10c5a0 { BYTE unk_0[0x7c]; FCanvasUtil *Canvas; };
void ExtBetween(UnnamedOwner_10c5a0 *);
void Driver_112180(UnnamedOwner_10c5a0 *O)
{
    O->Canvas->BeginBatch();
    ExtBetween(O);
    O->Canvas->FlushBatch();
    O->Canvas->RI->PopState();
}
void Driver_112240(FCanvasUtil *C) { C->FlushBatch(); }
void Driver_1122a0(const FVector *P, FLOAT *F, FColor *Col, UMaterial *M, BYTE B, UBOOL W, UBOOL T)
{
    Escape(&FCanvasUtil_BlendMaterial); Escape(&GUnnamedRoots_c92540);
    MakeCanvas()->DrawBlendedQuad(P, F[1], F[2], F[3], F[4], M, Col[0], Col[1], Col[2], Col[3], B, W, T);
}
