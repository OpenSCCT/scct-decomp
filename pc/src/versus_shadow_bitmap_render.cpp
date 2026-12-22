// versus_shadow_bitmap_render.cpp -- draws an actor's shadow into the shadow material's texture
//
// The actor is drawn from the light's side into the second texture through a render interface that
// paints everything in one colour. That texture is then blurred into the first one, which is the
// one UShadowBitmapMaterial::GetRenderInterface returns.
#include "versus_shadow_bitmap_render.h"

// Static pointers of the functions below in the original: the first two of
// UShadowBitmapMaterial::Get (0x10ccad7c and 0x10ccad78), the others of
// FShadowRenderState::SetMaterial (0x10ccad84 and 0x10ccad80). They are named here because the
// build binds public symbols only.
extern UProxyBitmapMaterial *ShadowMaterial;
extern UFinalBlend *FilterMaterial;
extern UConstantColor *ShadowColor;
extern UShader *ShadowShader;

// UShadowBitmapMaterial::Get (0xe3dc0)
UBitmapMaterial *UShadowBitmapMaterial::Get(DOUBLE Time, UViewport *Viewport)
{
    if (bBlobShadow || Invalid)
        return BlobShadow;

    if (Dirty && ShadowActor) {
        INT SavedActor1c0 = ShadowActor->unk_1c0;
        FRenderInterface *RI = Viewport->RI;
        INT SavedFillMode = RI->FillMode;
        RI->SetFillMode(0);

        FVector SavedLocation = Viewport->Actor->Location;
        FRotator SavedRotation = Viewport->Actor->Rotation;
        INT SavedSizeX = Viewport->SizeX;
        INT SavedSizeY = Viewport->SizeY;
        FLOAT SavedViewportA8 = Viewport->unk_a8;
        FLOAT SavedAspectRatio = Viewport->AspectRatio;
        INT SavedShowFlags = Viewport->Actor->ShowFlags;
        UBOOL SavedLetterBox = Viewport->bLetterBox;

        AActor *ViewActor = Viewport->Actor;
        FVector CameraLocation;
        FRotator CameraRotation;
        FLOAT Zoom = 1.f;
        if (ViewActor) {
            CameraLocation = ViewActor->Location;
            CameraRotation = ViewActor->Rotation;
            Zoom = appTan(Viewport->Actor->FovAngle * (PI / 360.f));
            Viewport->Actor->PlayerCalcView(ViewActor, CameraLocation, CameraRotation, 1);
        }

        USkeletalMeshInstance *Instance;
        FVector ShadowLocation =
            ShadowActor->DrawType == DT_Mesh && ShadowActor->Mesh
                && (Instance = Cast<USkeletalMeshInstance>(
                        ShadowActor->Mesh->MeshGetInstance(ShadowActor))) != 0
            ? Instance->GetBoneCoords(0).Origin
            : ShadowActor->Location + FVector(0.f, 0.f, 5.f);

        Viewport->Actor->Location = ShadowLocation + LightDirection * LightDistance;
        Viewport->Actor->Rotation = (-LightDirection).Rotation();
        Viewport->AspectRatio = 1.f;
        Viewport->unk_a8 = 1.f;
        Viewport->bLetterBox = 0;
        INT SavedEngine64 = Viewport->Actor->GetLevel()->Engine->unk_64;
        Viewport->Actor->GetLevel()->Engine->unk_64 = 0;

        RI->PushState();
        if (!TextureInterfaces[1])
            TextureInterfaces[1] = new FAuxRenderTarget(USize, VSize, (ETextureFormat)Format);
        if (RI->SetRenderTarget(TextureInterfaces[1])) {
            FLOAT Fade = 1.f;
            if (ViewActor && CullDistance > 0.f) {
                FLOAT Distance = (ShadowLocation - CameraLocation).Size() * Zoom;
                FLOAT Ratio = Distance / CullDistance;
                Fade = 1.0 - Clamp(pow(Ratio, 2.0), 0.0, 1.0);
            }

            RI->Clear(1, FColor(128, 128, 128, 255), 1, 1.f, 1, (DWORD)-1);
            FShadowRenderInterface ShadowRI(RI, (BYTE)appTrunc(ShadowDarkness * Fade));
            FActorSceneNode SceneNode(Viewport, TextureInterfaces[1], ShadowActor,
                                      Viewport->Actor, Viewport->Actor->Location,
                                      Viewport->Actor->Rotation, LightFOV);
            SceneNode.Render(&ShadowRI, 1);
            RI->PopState();

            RI->PushState();
            if (!TextureInterfaces[0])
                TextureInterfaces[0] = new FAuxRenderTarget(USize, VSize, (ETextureFormat)Format);
            if (RI->SetRenderTarget(TextureInterfaces[0])) {
                RI->Clear(1, FColor(0, 0, 0), 1, 1.f, 1, 0);

                FLOAT Filter[3][3] = {
                    { 1.f, 1.f, 1.f },
                    { 1.f, 1.f, 1.f },
                    { 1.f, 1.f, 1.f }
                };
                FLOAT FilterSum = 0.f;
                INT X, Y;
                for (Y = 0; Y < 3; Y++)
                    for (X = 0; X < 3; X++)
                        FilterSum += Filter[X][Y];

                if (!ShadowMaterial) {
                    ShadowMaterial = ConstructObject<UProxyBitmapMaterial>(
                        &UProxyBitmapMaterial::PrivateStaticClass, GObjTransientPkg);
                    GGlobalTempObjects->AddReference((UObject **)&ShadowMaterial);
                }
                ShadowMaterial->SetTextureInterface(TextureInterfaces[1]);
                if (!FilterMaterial) {
                    FilterMaterial = ConstructObject<UFinalBlend>(&UFinalBlend::PrivateStaticClass,
                                                                  GObjTransientPkg);
                    GGlobalTempObjects->AddReference((UObject **)&FilterMaterial);
                    FilterMaterial->FrameBufferBlending = FB_Brighten;
                    FilterMaterial->Material = ShadowMaterial;
                    FilterMaterial->ZWrite = 0;
                    FilterMaterial->ZTest = 0;
                }

                RI->EnableLighting(0, 1, 0, 0, 0, FSphere(GMath_Zero, 0.f));
                FColor Color(128, 128, 128);
                for (Y = 0; Y < 3; Y++) {
                    for (X = 0; X < 3; X++) {
                        Color.A = Clamp(appTrunc(1.f / FilterSum * Filter[X][Y] * 255.f), 0, 255);
                        FCanvasUtil(TextureInterfaces[0], RI)
                            .DrawTile(0.f, 0.f, USize, VSize, 1.5f - X * 1.5f, 1.5f - Y * 1.5f,
                                      USize - X * 1.5f + 1.5f, VSize - Y * 1.5f + 1.5f, 1.f,
                                      FilterMaterial, Color);
                    }
                }
                RI->SetMaterial(0);
                Invalid = 0;
            } else
                Invalid = 1;
        } else
            Invalid = 1;
        RI->PopState();

        Viewport->Actor->GetLevel()->Engine->unk_64 = SavedEngine64;
        Viewport->Actor->Location = SavedLocation;
        Viewport->Actor->Rotation = SavedRotation;
        Viewport->SizeX = SavedSizeX;
        Viewport->SizeY = SavedSizeY;
        Viewport->unk_a8 = SavedViewportA8;
        Viewport->AspectRatio = SavedAspectRatio;
        Viewport->bLetterBox = SavedLetterBox;
        Viewport->Actor->ShowFlags = SavedShowFlags;
        Dirty = 0;
        ShadowActor->unk_1c0 = SavedActor1c0;
        RI->SetFillMode(SavedFillMode);
    }
    if (Invalid)
        return BlobShadow;
    return this;
}

// FShadowRenderInterface::FShadowRenderInterface (0xe3950)
FShadowRenderInterface::FShadowRenderInterface(FRenderInterface *InRI, BYTE InDarkness)
{
    State = &ShadowState;
    FillMode = 5;
    RI = InRI;
    ShadowState.Darkness = InDarkness;
    RI->PushState();
    RI->EnableLighting(0, 0, 0, 0, 0, FSphere(GMath_Zero, 0.f));
}

// Everything but the state goes straight to the interface behind this one: the slots 0 to 6
// (0xe39e0 to 0xe3a40) and 20 to 25 (0xe3a50 to 0xe3aa0).
void FShadowRenderInterface::PushState()
{
    RI->PushState();
}

void FShadowRenderInterface::PopState()
{
    RI->PopState();
}

UBOOL FShadowRenderInterface::SetRenderTarget(FRenderTarget *RenderTarget)
{
    return RI->SetRenderTarget(RenderTarget);
}

void FShadowRenderInterface::SetViewport(INT X, INT Y, INT Width, INT Height)
{
    RI->SetViewport(X, Y, Width, Height);
}

void FShadowRenderInterface::Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth,
                                   UBOOL UseStencil, DWORD Stencil)
{
    RI->Clear(UseColor, Color, UseDepth, Depth, UseStencil, Stencil);
}

void FShadowRenderInterface::PushHit(const BYTE *Data, INT Count)
{
    RI->PushHit(Data, Count);
}

void FShadowRenderInterface::PopHit(INT Count, UBOOL Force)
{
    RI->PopHit(Count, Force);
}

void FShadowRenderInterface::SetZBias(INT ZBias)
{
    RI->SetZBias(ZBias);
}

void FShadowRenderInterface::VirtualSlot20()
{
    RI->VirtualSlot20();
}

void FShadowRenderInterface::VirtualSlot21(UBOOL unk_1)
{
    RI->VirtualSlot21(unk_1);
}

INT FShadowRenderInterface::SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex)
{
    return RI->SetIndexBuffer(IndexBuffer, BaseVertexIndex);
}

INT FShadowRenderInterface::SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex)
{
    return RI->SetDynamicIndexBuffer(IndexBuffer, BaseVertexIndex);
}

void FShadowRenderInterface::DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives,
                                           INT MinIndex, INT MaxIndex)
{
    RI->DrawPrimitive(Type, FirstIndex, NumPrimitives, MinIndex, MaxIndex);
}

// The state's calls carry the shadow interface; they go on with the interface behind it.
// FShadowRenderState::SetTransform (0xe3ab0)
void FShadowRenderState::SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix)
{
    ((FShadowRenderInterface *)RI)->RI->SetTransform(Type, Matrix);
}

// FShadowRenderState::SetVertexStreams (0xe3ad0)
void FShadowRenderState::SetVertexStreams(FRenderInterface *RI, INT Shader,
                                          FVertexStream **Streams, INT NumStreams)
{
    ((FShadowRenderInterface *)RI)->RI->SetVertexStreams(Shader, Streams, NumStreams);
}

// FShadowRenderState::SetDynamicStream (0xe3b00)
INT FShadowRenderState::SetDynamicStream(FRenderInterface *RI, INT Index, FVertexStream *Stream)
{
    return ((FShadowRenderInterface *)RI)->RI->SetDynamicStream(Index, Stream);
}

// FShadowRenderState::SetMaterial (0xe3b20) puts one colour in place of the material. Of a shader
// it keeps the opacity.
void FShadowRenderState::SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags)
{
    FShadowRenderInterface *ShadowRI = (FShadowRenderInterface *)RI;
    UShader *Shader = Cast<UShader>(Material);
    if (!ShadowColor) {
        ShadowColor = ConstructObject<UConstantColor>(&UConstantColor::PrivateStaticClass,
                                                      GObjTransientPkg);
        GGlobalTempObjects->GlobalObjectPtrs.AddItem((UObject **)&ShadowColor);
    }
    ShadowColor->Color = FColor(128, 128, 128, 255 - ShadowRI->ShadowState.Darkness);
    if (Shader) {
        if (!ShadowShader) {
            ShadowShader = ConstructObject<UShader>(&UShader::PrivateStaticClass,
                                                    GObjTransientPkg);
            GGlobalTempObjects->GlobalObjectPtrs.AddItem((UObject **)&ShadowShader);
        }
        ShadowShader->Diffuse = ShadowColor;
        ShadowShader->Opacity = Shader->Opacity;
        ShadowRI->RI->SetMaterial(ShadowShader, 0);
    } else
        ShadowRI->RI->SetMaterial(ShadowColor, 0);
}

// FAuxRenderTarget::FAuxRenderTarget (0x112a40)
FAuxRenderTarget::FAuxRenderTarget(INT InWidth, INT InHeight, ETextureFormat InFormat)
    : Width(InWidth), Height(InHeight), Format(InFormat)
{
    Revision = 1;
    CacheId = MakeCacheID(CID_RenderTexture);
}

// FRenderInterface::EnableLighting (0x68e00)
void FRenderInterface::EnableLighting(UBOOL Dynamic, UBOOL Static, UBOOL Unused, UBOOL Modulate,
                                      UBOOL LightingOnly, FSphere LightSphere)
{
    State->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }

void Driver_ShadowBitmapGet(void *Mem)
{
    Escape(&GMalloc);
    Escape(new (Mem) UShadowBitmapMaterial);
}
