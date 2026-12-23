// versus_canvas_batch.cpp -- FCanvasUtil and FLineBatcher: lines, quads and the start of a batch
#include "versus_canvas_batch.h"
#include "versus_render_globals.h"

// Static pointers of the functions below in the original (0x10ccad54, 0x10ccad50, 0x10ccad4c,
// 0x10ccad48 and 0x10c9231c). They are named here because the build binds public symbols only.
extern UProxyBitmapMaterial *GreyMaterial;
extern UFinalBlend *GreyLineMaterial;
extern UProxyBitmapMaterial *WhiteMaterial;
extern UFinalBlend *WhiteLineMaterial;

// 0x111790: FLineBatcher::Flush draws the collected lines through a grey blend material
void FLineBatcher::Flush(DWORD Flags)
{
    if (Vertices.Num() && RI->FillMode != 4) {
        INT OldFillMode = RI->FillMode;
        RI->SetFillMode(0);
        INT FirstVertex = RI->SetDynamicStream(0, this);

        static FSolidColorTexture GreyTexture(FColor(128, 128, 128, 255));
        if (!GreyMaterial) {
            GreyMaterial = ConstructObject<UProxyBitmapMaterial>();
            GGlobalTempObjects->Pointers.AddItem((UObject **)&GreyMaterial);
            GreyMaterial->SetTexture(&GreyTexture);
        }
        if (!GreyLineMaterial) {
            GreyLineMaterial = ConstructObject<UFinalBlend>();
            GGlobalTempObjects->Pointers.AddItem((UObject **)&GreyLineMaterial);
            GreyLineMaterial->Material = GreyMaterial;
        }
        GreyLineMaterial->ZTest = ZTest;
        RI->SetAmbientLight(0, 1, 0, 0, FPlane(GMath_Zero, 0.0f));
        RI->SetMaterial(GreyLineMaterial, 0);
        RI->SetIndexBuffer(0, 0);
        RI->DrawPrimitive(4, FirstVertex, Vertices.Num() / 2, 0, Vertices.Num() - 1);
        Vertices.Empty();
        RI->SetFillMode(OldFillMode);
    }
}

// 0x111d80: FCanvasUtil::DrawLine
void FCanvasUtil::DrawLine(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FColor Color)
{
    static FSolidColorTexture WhiteTexture(FColor(255, 255, 255, 255));
    if (!WhiteMaterial) {
        WhiteMaterial = ConstructObject<UProxyBitmapMaterial>();
        GGlobalTempObjects->Pointers.AddItem((UObject **)&WhiteMaterial);
        WhiteMaterial->SetTexture(&WhiteTexture);
    }
    if (!WhiteLineMaterial) {
        WhiteLineMaterial = ConstructObject<UFinalBlend>();
        GGlobalTempObjects->Pointers.AddItem((UObject **)&WhiteLineMaterial);
        WhiteLineMaterial->Material = WhiteMaterial;
    }
    BeginPrimitive(4, WhiteLineMaterial, 2);
    new (Vertices) FCanvasVertex(X1, Y1, 0.0f, Color, 0.0f, 0.0f);
    new (Vertices) FCanvasVertex(X2, Y2, 0.0f, Color, 0.0f, 0.0f);
    NumPrimitives++;
}

// 0x112180: FCanvasUtil::BeginBatch sets the canvas coordinates up for several quads
void FCanvasUtil::BeginBatch()
{
    RI->PushState();
    RI->EnableFog(0, 0, 0, FColor(0, 0, 0));
    RI->SetTransform(0, GIdentityMatrix);
    RI->SetTransform(1, GIdentityMatrix);
    RI->SetTransform(2, CanvasToScreen);
    RI->SetAmbientLight(0, 1, 0, 0, FPlane(GMath_Zero, 0.0f));
    RI->SetIndexBuffer(0, 0);
    RI->SetCullMode(2);
}

// 0x112240: FCanvasUtil::FlushBatch
void FCanvasUtil::FlushBatch()
{
    if (NumPrimitives > 0) {
        INT FirstVertex = RI->SetDynamicStream(0, this);
        RI->SetMaterial(Material, 0);
        RI->DrawPrimitive(PrimitiveType, FirstVertex, NumPrimitives, 0, Vertices.Num() - 1);
        Vertices.ArrayNum = 0;
        NumPrimitives = 0;
    }
}

// 0x1122a0: FCanvasUtil::DrawBlendedQuad
void FCanvasUtil::DrawBlendedQuad(const FVector *Points, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                                  UMaterial *InMaterial, FColor Color1, FColor Color2,
                                  FColor Color3, FColor Color4, BYTE Blending, UBOOL ZWrite,
                                  UBOOL AlphaTest)
{
    if (!BlendMaterial) {
        BlendMaterial = ConstructObject<UFinalBlend>();
        GGlobalTempObjects->Pointers.AddItem((UObject **)&BlendMaterial);
        BlendMaterial->TwoSided = 0;
        BlendMaterial->ZTest = 1;
        BlendMaterial->AlphaRef = 0;
    }
    if (Material == BlendMaterial
        && (BlendMaterial->Material != InMaterial || BlendMaterial->ZWrite != ZWrite
            || BlendMaterial->AlphaTest != AlphaTest
            || BlendMaterial->FrameBufferBlending != Blending))
        FlushBatch();
    BlendMaterial->Material = InMaterial;
    BlendMaterial->ZWrite = ZWrite;
    BlendMaterial->AlphaTest = AlphaTest;
    BlendMaterial->FrameBufferBlending = Blending;
    if (PrimitiveType != 0 || Material != BlendMaterial
        || Vertices.Num() + 6 > CANVAS_MaxVertices) {
        FlushBatch();
        PrimitiveType = 0;
        Material = BlendMaterial;
    }
    AddQuad(Points, U1, V1, U2, V2, Color1, Color2, Color3, Color4);
}

// 0x112ab0: FCanvasUtil::AddQuad
void FCanvasUtil::AddQuad(const FVector *Points, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                          FColor Color1, FColor Color2, FColor Color3, FColor Color4)
{
    new (Vertices) FCanvasVertex(Points[0], Color1, U1, V1);
    new (Vertices) FCanvasVertex(Points[2], Color2, U2, V1);
    new (Vertices) FCanvasVertex(Points[1], Color3, U2, V2);
    new (Vertices) FCanvasVertex(Points[0], Color1, U1, V1);
    new (Vertices) FCanvasVertex(Points[1], Color3, U2, V2);
    new (Vertices) FCanvasVertex(Points[3], Color4, U1, V2);
    NumPrimitives += 2;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_canvas_batch(FCanvasUtil *Canvas, FCanvasUtil *Other, FLineBatcher *Lines,
                         const FVector *Points, UMaterial *Material, FColor *Colors, FLOAT U,
                         FLOAT V, UBOOL Flag)
{
    Escape(&GMalloc);
    Escape(&GError);
    Escape(&GObjTransientPkg);
    Escape(&GGlobalTempObjects);
    Lines->Flush(0);
    Lines->Flush(Flag);
    Canvas->BeginBatch();
    Other->BeginBatch();
    Canvas->DrawLine(U, V, V, U, Colors[0]);
    Other->DrawLine(V, V, U, U, Colors[1]);
    Canvas->DrawBlendedQuad(Points, U, V, V, U, Material, Colors[0], Colors[1], Colors[2],
                            Colors[3], 2, 0, Flag);
    Other->DrawBlendedQuad(Points + 4, V, V, U, U, Material, Colors[0], Colors[0], Colors[2],
                           Colors[2], 5, Flag, 0);
}
