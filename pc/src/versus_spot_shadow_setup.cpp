// versus_spot_shadow_setup.cpp -- matrices and view volume of a shadow-casting spot light (Versus)
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_spot_shadow_setup.h"

enum { LE_ESpotShadow = 22 };

// FSpotShadowLight::SetupMatrices
void FSpotShadowLight::SetupMatrices(FSceneNode *SceneNode)
{
    FMatrix Projection;

    if (Actor->LightEffect == LE_ESpotShadow && Actor->NearPlaneRatio < 0.99f) {
        FLOAT Ratio = Actor->NearPlaneRatio > 0.f ? Actor->NearPlaneRatio : 0.f;
        FLOAT Near = Ratio * Actor->EchelonRange / (1.f - Ratio);
        FLOAT NearWidth = Ratio * Actor->SpotWidth;
        FLOAT NearHeight = Ratio * Actor->SpotHeight;
        FLOAT MinZ = Near;
        FLOAT MaxZ;
        FLOAT Scale;
        if (Actor->bTorchLightHack) {
            MinZ = Near + 8.f;
            MaxZ = Near + Actor->EchelonRange;
            Scale = MaxZ / (Actor->EchelonRange - 8.f);
        } else {
            MaxZ = Near + Actor->EchelonRange;
            Scale = MaxZ / Actor->EchelonRange;
        }
        FLOAT InvRange = 1.f / (MaxZ - MinZ);
        unk_278 = InvRange;
        unk_27c = -(InvRange * MinZ);
        Projection = FMatrix(FPlane(Near / NearWidth, 0.f, 0.f, 0.f),
                             FPlane(0.f, Near / NearHeight, 0.f, 0.f),
                             FPlane(0.f, 0.f, Scale, 1.f),
                             FPlane(0.f, 0.f, -(Scale * MinZ), 0.f));
        ShadowOrigin = Actor->Location - Actor->Rotation.Vector() * Near;
        unk_34_b2 = 0;
        unk_34_b3 = 0;
    } else {
        Projection = FMatrix(FPlane(1.f / Actor->SpotWidth, 0.f, 0.f, 0.f),
                             FPlane(0.f, 1.f / Actor->SpotHeight, 0.f, 0.f),
                             FPlane(0.f, 0.f, 1.f / Actor->EchelonRange, 0.f),
                             FPlane(0.f, 0.f, 0.f, 1.f));
        ShadowOrigin = Actor->Location;
        unk_34_b2 = 1;
        unk_34_b3 = 0;
    }

    Radius = appSqrt(Actor->SpotHeight * Actor->SpotHeight +
                     Actor->EchelonRange * Actor->EchelonRange +
                     Actor->SpotWidth * Actor->SpotWidth);
    FCoords LightCoords = GMath_UnitCoords / Actor->Rotation + ShadowOrigin;
    WorldToLight = LightCoords.Matrix();

    FViewFrustum LightFrustum;
    LightFrustum.Set(WorldToLight * Projection);
    Frustum = LightFrustum;

    FMatrix LightView = WorldToLight;
    FLOAT Bias;
    if (Actor->bIsPerspective) {
        Bias = BuildPerspectiveShadow(LightToScreen, WorldToLight, Actor, ShadowOrigin,
                                      SceneNode);
    } else {
        LightToScreen = Projection;
        WorldToLight = LightView;
        Actor->bInversZTest = 0;
        if (GShadowMapFormat == 21)
            Bias = 0.f;
        else
            Bias = Actor->EchelonBias;
    }

    if (!Actor->FrustumPointer)
        Actor->FrustumPointer = (FViewFrustum *)appMalloc(sizeof(FViewFrustum), L"ActorFrustum");
    *Actor->FrustumPointer = Frustum;
    InLightList = 0;
    unk_34_b5 = 0;

    WorldToScreen = LightView * Projection * GMath_Identity;

    // Clip space to texture coordinates. An inverted depth test takes the bias the other way.
    FLOAT DepthRange = unk_10c78b90;
    FLOAT DepthBias = -((DepthRange + GUnnamedOne_114b90) * Bias);
    FMatrix TexMatrix;
    if (Actor->bInversZTest)
        TexMatrix = FMatrix(FPlane(0.5f, 0.f, 0.f, 0.f),
                            FPlane(0.f, -0.5f, 0.f, 0.f),
                            FPlane(0.f, 0.f, DepthRange, 0.f),
                            FPlane(0.5f / unk_10c78b68 + 0.5f, 0.5f / unk_10c78b8c + 0.5f,
                                   -DepthBias, GUnnamedOne_114b90));
    else
        TexMatrix = FMatrix(FPlane(0.5f, 0.f, 0.f, 0.f),
                            FPlane(0.f, -0.5f, 0.f, 0.f),
                            FPlane(0.f, 0.f, DepthRange, 0.f),
                            FPlane(0.5f / unk_10c78b68 + 0.5f, 0.5f / unk_10c78b8c + 0.5f,
                                   DepthBias, GUnnamedOne_114b90));
    if (GShadowMapFormat == 21) {
        TexMatrix.M[2][2] = 1.f;
        TexMatrix.M[3][2] = DepthBias / unk_10c78b90;
    }
    WorldToTexture = WorldToLight * LightToScreen * TexMatrix;
    const FMatrix *Texture = &WorldToTexture;
    if (Actor->UsesLightBeam)
        WorldToBeamTexture = *Texture;

    unk_260 = Color.X * Actor->EchelonNormalInfluence;
    unk_264 = Color.Y * Actor->EchelonNormalInfluence;
    unk_268 = Color.Z * Actor->EchelonNormalInfluence;
    unk_26c = Color.X * (1.f - Actor->EchelonNormalInfluence);
    unk_270 = Color.Y * (1.f - Actor->EchelonNormalInfluence);
    unk_274 = Color.Z * (1.f - Actor->EchelonNormalInfluence);
    unk_34_b7 = 0;
    Visible = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_SpotShadowSetup(FSpotShadowLight *Light, FSceneNode *SceneNode)
{
    Light[0].SetupMatrices(SceneNode);
    Light[1].SetupMatrices(SceneNode);
}
