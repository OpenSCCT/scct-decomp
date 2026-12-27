// corona_render.cpp -- draws the coronas of the lights and actors in view (Versus)
#include "corona_render.h"

// FAKEMATCH: the original uses the plain members of versus/math/core_math.h here. These stand-ins do the
// same work and make their temporaries in the order that retail's x87 code shows. The names are invented.
inline FLOAT Length(const FVector &V)
{
    return appSqrt(V.X * V.X + (V.Y * V.Y + V.Z * V.Z));
}
#include "../core/array_remove.h"

// The colour of a light at full brightness, from its hue.
__forceinline FVector GetHueColor(BYTE Hue)
{
    // guess: an integer hue in three spans, red to green to blue to red
    FVector Tint = Hue < 86 ? FVector((85 - Hue) / 85.f, Hue / 85.f, 0.f)
        : Hue < 171 ? FVector(0.f, (170 - Hue) / 85.f, (Hue - 85) / 85.f)
        : FVector((Hue - 170) / 85.f, 0.f, (255 - Hue) / 84.f);
    return Tint;
}

// FCoronaRenderer::Render
void FCoronaRenderer::Render(FSceneNode *SceneNode, FRenderInterface *RI)
{
    FCoronaVertexStream Stream;

    FadeRate = Min(1.f, (FLOAT)((SceneNode->Viewport->CurrentTime - LastRenderTime) * 3.0)) * 2.f;
    LastRenderTime = SceneNode->Viewport->CurrentTime;

    for (INT i = 0; i < 64; i++) {
        if (Entries[i].Actor) {
            Entries[i].Brightness -= Entries[i].Actor->unk_258 * FadeRate;
            if (Entries[i].Brightness < 0.f)
                Entries[i].Actor = 0;
        }
    }
    for (INT j = 0; j < 64; j++)
        UpdateLight(SceneNode, Lights[j], FadeRate);
    FirstFreeEntry = 0;

    RI->SetDistanceFog(0, 0.f, 0.f, 0);
    RI->SetTransform(TT_LocalToWorld, GIdentityMatrix);

    FVector Center = SceneNode->ScreenToWorld.TransformFVector(FVector(0.f, 0.f, 0.f));
    FVector ViewUp = SceneNode->ScreenToWorld.TransformFVector(FVector(0.f, -1.f, 0.f)) - Center;
    FVector ViewRight = SceneNode->ScreenToWorld.TransformFVector(FVector(1.f, 0.f, 0.f)) - Center;
    FVector ViewDirection = ViewRight ^ ViewUp;
    ViewUp.Normalize();
    ViewRight.Normalize();
    ViewDirection.Normalize();

    Stream.Vertices[0].U = 0.f;
    Stream.Vertices[0].V = 0.f;
    Stream.Vertices[1].U = 1.f;
    Stream.Vertices[1].V = 0.f;
    Stream.Vertices[2].U = 1.f;
    Stream.Vertices[2].V = 1.f;
    Stream.Vertices[3].U = 0.f;
    Stream.Vertices[3].V = 1.f;

    for (INT k = 0; k < 64; k++) {
        AActor *Actor = GetEntry(k).Actor;
        ALight *Light = Cast<ALight>(Actor);
        if (Actor
            && GetEntry(k).ActorIndex <= SceneNode->GetLevel()->Actors.Num()
            && SceneNode->GetLevel()->Actors(GetEntry(k).ActorIndex) == Actor
            && !Actor->IsDeleted() && Actor->Skins.Num()) {
            if (SceneNode->Viewport->HitTesting())
                SceneNode->Viewport->PushHit(HActor(Actor), sizeof(HActor));

            FVector Tint = GetHueColor(Actor->LightHue);
            FVector BaseColor = Lerp(Tint, *GHSVWhite, Actor->LightSaturation / 255.f)
                * (GetEntry(k).Brightness * 0.5f);
            FPlane Color(BaseColor, 0.f);
            FLOAT Distance = Clamp(Length(Actor->Location - SceneNode->ViewOrigin) * 0.001f,
                                   0.01f, 10.f);
            FCoords Coords = GMath.UnitCoords * Actor->Rotation;
            FVector Right, Up;
            if (Actor->DrawScale3D.X != Actor->DrawScale3D.Y && Actor->DrawScale3D.Z > 0.f) {
                FVector XAxis = GMath_UnitX.Vector->TransformVectorBy(Coords);
                FVector YAxis = GMath_UnitY.Vector->TransformVectorBy(Coords);
                Right = XAxis;
                FLOAT Fade = appSqrt((1.f - Abs(XAxis | ViewDirection))
                                     * (1.f - Abs(YAxis | ViewDirection)));
                Color *= Fade;
                Up = YAxis;
            } else {
                Right = ViewRight;
                Up = ViewUp;
                if (Light && (Light->CoronaRotation != 0.f || Light->CoronaRotationOffset != 0.f)) {
                    INT Angle = (INT)(Distance * Light->CoronaRotation * 16384.f
                                      + Light->CoronaRotationOffset);
                    Right = Right.RotateAngleAxis(Angle, ViewDirection);
                    Up = Up.RotateAngleAxis(Angle, ViewDirection);
                }
            }

            FLOAT Scale = Distance * Actor->DrawScale;
            Scale = Scale * GetEntry(k).Brightness * 512.f;
            FLOAT SizeX = Scale * Actor->DrawScale3D.X;
            FLOAT SizeY = Scale * Actor->DrawScale3D.Y;
            if (Light) {
                SizeX = Clamp(SizeX, Light->MinCoronaSize, Light->MaxCoronaSize);
                SizeY = Clamp(SizeY, Light->MinCoronaSize, Light->MaxCoronaSize);
            }
            Right *= SizeX;
            Up *= SizeY;

            FColor VertexColor(Color);
            VertexColor.A = 255;
            FVector Sum = Right + Up;
            FVector Difference = Right - Up;
            Stream.Vertices[0].Set(Actor->Location - Sum, VertexColor, 0.f, 0.f);
            Stream.Vertices[1].Set(Actor->Location + Difference, VertexColor, 1.f, 0.f);
            Stream.Vertices[2].Set(Actor->Location + Sum, VertexColor, 1.f, 1.f);
            Stream.Vertices[3].Set(Actor->Location - Difference, VertexColor, 0.f, 1.f);

            INT FirstIndex = RI->SetDynamicStream(0, &Stream);

            UBOOL bAlphaTest = 0;
            UTexture *Texture = Cast<UTexture>(Actor->GetSkin(0));
            if (Texture && Texture->bAlphaTexture)
                bAlphaTest = 1;
            static UFinalBlend *FinalBlend;
            if (!FinalBlend) {
                FinalBlend = (UFinalBlend *)ConstructObject(&UFinalBlend::PrivateStaticClass,
                                                            UObject::GObjTransientPkg);
                GGlobalTempObjects->AddReference((UObject **)&FinalBlend);
            }
            FinalBlend->Material = Actor->GetSkin(0);
            FinalBlend->TwoSided = 1;
            FinalBlend->FrameBufferBlending = FB_Translucent;
            FinalBlend->ZWrite = 0;
            FinalBlend->ZTest = 0;
            FinalBlend->AlphaTest = bAlphaTest;
            FinalBlend->AlphaRef = 0;

            RI->EnableLighting(0, 1, 0, 0, FSphere(GMath_Zero, 0.f));
            RI->SetMaterial(Light && Light->UseOwnFinalBlend ? Actor->GetSkin(0) : FinalBlend);
            RI->SetIndexBuffer(0, 0);
            RI->DrawPrimitive(PT_TriangleFan, FirstIndex, 2);

            if (SceneNode->Viewport->HitTesting())
                SceneNode->Viewport->PopHit(0);
        } else {
            GetEntry(k).Actor = 0;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Corona(FCoronaRenderer *Renderer, FSceneNode *SceneNode, FRenderInterface *RI)
{
    Escape((void *)&GMath_Zero);
    Escape((void *)&GMath_UnitX);
    Escape((void *)&GMath_UnitY);
    Renderer->FCoronaRenderer::Render(SceneNode, RI);
    Renderer->FCoronaRenderer::Render(SceneNode, RI);
}
