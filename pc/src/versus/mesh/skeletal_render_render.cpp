// skeletal_render_render.cpp -- draws a skeletal mesh instance
//
// The instance picks a level of detail once per frame, updates its bones and vertices, sets up
// the lights and view modes, then draws the smoothly skinned and the rigid sections. Projectors
// are drawn over each section. The name Render and its slot are those of the other primitives.

#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#include "skeletal_render_types.h"
#include "../math/core_math.h"

#include "../engine/engine_globals.h"

extern "C" double __cdecl tan(double);
#pragma intrinsic(tan)

inline FLOAT appTan(FLOAT Value) { return (FLOAT)tan(Value); }

#define PI 3.1415926535897932f

// USkeletalMeshInstance::Render (0xbf000)
void USkeletalMeshInstance::Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                                   TList<FDynamicLight *> *Lights,
                                   TList<FProjectorRenderInfo *> *ProjectorList,
                                   FRenderInterface *RI)
{
    INT Pass = RI->CurrentPass;
    AActor *Owner = DynamicActor->Actor;
    USkeletalMesh *Mesh = (USkeletalMesh *)GetMesh();
    if (!Mesh->LODModels.Num())
        return;

    INT VertexCount = 0;
    FMatrix LocalToWorld = MeshToWorld();
    FVector Position;
    Position = Owner->Location;
    if (LastLODFrame != GFrameCounter) {
        FSceneNode *View = SceneNode->AsSceneNode();
        FLOAT FovScale = appTan(View->Viewport->Actor->FovAngle * (PI / 360.f));
        FLOAT DetailScale = Mesh->LODModels(0).NumVertices * 0.003f + 0.25f;
        FLOAT WidthScale = (Max(820, View->RenderTarget->GetWidth()) * 0.00109375f) + 0.3f;
        INT Depth = (INT)(View->Project(Position).W - Mesh->LODZDisplace);
        FLOAT Distance = Max(1.f, (FLOAT)abs(Depth));
        FLOAT Range = Distance * Mesh->LODDistanceScale * DetailScale * FovScale;
        FLOAT MaxScale
            = Max(Max(Owner->DrawScale3D.X, Owner->DrawScale3D.Y), Owner->DrawScale3D.Z);
        FLOAT Quality = Owner->DrawScale / Range * Owner->LODBias * Mesh->LODStrength * MaxScale
            * WidthScale * 420.f;
        CurrentLODQuality = Quality;
        INT Level = 0;
        if (Mesh->LODModels.Num() > 1) {
            while (Level < Mesh->LODModels.Num() - 1
                   && Mesh->LODModels(Level).DisplayFactor >= Quality)
                Level++;
            if (CurrentLODLevel < Level) {
                FLOAT Hysteresis = Mesh->LODModels(CurrentLODLevel).Hysteresis;
                FLOAT DisplayFactor = Mesh->LODModels(CurrentLODLevel).DisplayFactor;
                if (DisplayFactor <= (Hysteresis + Quality))
                    Level = CurrentLODLevel;
            }
            CurrentLODLevel = Level;
        }
        LastLODFrame = GFrameCounter;
    }

    GetFrame(Owner, SceneNode, 0, 0, VertexCount, 0);
    RI->SetTransform(0, LocalToWorld);

    INT NumLights = 0;
    if (Mesh->LODModels(CurrentLODLevel).SmoothSections.Num() > 0
        || Mesh->LODModels(CurrentLODLevel).RigidSections.Num() > 0) {
        if (!Owner->GetLightingActor()->bUnlit && SceneNode->Viewport->IsLit()) {
            // The passes that take no dynamic lights stop here. With a plain else the compiler
            // assigns other registers than retail, from the head of the function on.
            if (RI->CurrentPass != 0 && RI->CurrentPass != 5) {
                RI->EnableLighting(0, 1, 0, 0, 0, FSphere(GMath_Zero, 0.f));
                goto LightsDone;
            }
            INT MaxLights = Owner->MaxLights;
            FPlane Offset(LocalToWorld.TransformFVector(CachedCoords(0).Origin)
                              - DynamicActor->Actor->Location, 0.f);
            RI->EnableLighting(1, 0, 0, 0, 0,
                               FSphere((const FVector &)Offset + DynamicActor->BoundingSphere,
                                       DynamicActor->BoundingSphere.W));
            for (TList<FDynamicLight *> *Light = Lights; Light && NumLights < MaxLights;
                 Light = Light->Next)
                RI->SetLight(NumLights++, Light->Element);
            RI->SetAmbientLight(DynamicActor->AmbientColor);
        } else {
            RI->EnableLighting(1, 0, 0, 0, 0, DynamicActor->BoundingSphere);
            RI->SetAmbientLight(FColor(255, 255, 255, 255));
        }
    }
LightsDone:

    if (RI->CurrentPass == 1) {
        RI->SetHeatMaterial(0, DynamicActor->Actor->bSideFadeEffect,
                            DynamicActor->Actor->HeatIntensity);
    } else if (RI->CurrentPass == 13) {
        if (DynamicActor->Actor->IsKindOfClass(&APawn::PrivateStaticClass))
            RI->SetEMFMaterial(DynamicActor->Actor->bEMFIsOn, DynamicActor->Actor->EMFIntensity,
                               ((APawn *)DynamicActor->Actor)->unk_4a0);
        else
            RI->SetEMFMaterial(DynamicActor->Actor->bEMFIsOn, DynamicActor->Actor->EMFIntensity, 0);
    } else if (RI->CurrentPass == 14) {
        if (DynamicActor->Actor->IsKindOfClass(&APawn::PrivateStaticClass))
            RI->SetEMFOpacity(DynamicActor->Actor->bEMFIsOn, DynamicActor->Actor->EMFOpacity,
                              ((APawn *)DynamicActor->Actor)->unk_4a0);
        else
            RI->SetEMFOpacity(DynamicActor->Actor->bEMFIsOn, DynamicActor->Actor->EMFOpacity, 0);
    }

    if (Mesh->LODModels(CurrentLODLevel).SmoothSections.Num() > 0) {
        SmoothVertexStream.bDirty = 1;
        SmoothVertexStream.Instance = this;
        FVertexPool *Pool = GetVertexPool(&SmoothVertexStream);
        Pool->SetStream(&SmoothVertexStream);
        FVertexStream *Stream = Pool;
        RI->SetVertexStreams(0, &Stream, 1);
        if (Mesh->LODModels(CurrentLODLevel).SmoothIndexBuffer.Revision <= 0)
            Mesh->LODModels(CurrentLODLevel).SmoothIndexBuffer.Revision = 1;
        RI->SetIndexBuffer(&Mesh->LODModels(CurrentLODLevel).SmoothIndexBuffer, 0);

        INT FirstIndex = 0;
        INT i;
        for (i = 0; i < Mesh->LODModels(CurrentLODLevel).SmoothSections.Num(); i++) {
            FSkelMeshSection &Section = Mesh->LODModels(CurrentLODLevel).SmoothSections(i);
            if (Section.TotalFaces) {
                UMaterial *Material
                    = GetMaterial(Mesh->Materials(Section.MaterialIndex).TextureIndex, Owner);
                if (RI->CurrentPass == 8 && Material && Material->RequiresSorting())
                    continue;
                RI->SetMaterial(Material);
                RI->DrawPrimitive(0, FirstIndex, Section.TotalFaces, Section.MinIndex,
                                  Section.MaxIndex);
                FirstIndex += Section.TotalFaces * 3;
            }
        }

        if (Pass == 0 || Pass == 6) {
            AActor *ProjectorBase = DynamicActor->Actor->GetProjectorBase();
            if (ProjectorBase->Projectors.Num() || ProjectorList) {
                RI->PushState();
                FirstIndex = 0;
                RI->SetZBias(1);
                RI->EnableLighting(0, 0, 0, 0, 0, FSphere(GMath_Zero, 0.f));
                for (i = 0; i < Mesh->LODModels(CurrentLODLevel).SmoothSections.Num(); i++) {
                    FSkelMeshSection &Section = Mesh->LODModels(CurrentLODLevel).SmoothSections(i);
                    if (Section.TotalFaces) {
                        UMaterial *Material = GetMaterial(
                            Mesh->Materials(Section.MaterialIndex).TextureIndex, Owner);
                        for (INT j = 0; j < ProjectorBase->Projectors.Num(); j++) {
                            FProjectorRenderInfo *Info = ProjectorBase->Projectors(j);
                            if (!Info->Render(DynamicActor->Actor->Level->TimeSeconds)) {
                                ProjectorBase->Projectors.Remove(j--);
                            } else {
                                RI->SetProjectorMaterial(
                                    SceneNode->GetProjectorMaterial(Info, Material), 0);
                                RI->DrawPrimitive(0, FirstIndex, Section.TotalFaces,
                                                  Section.MinIndex, Section.MaxIndex);
                            }
                        }
                        for (TList<FProjectorRenderInfo *> *Link = ProjectorList; Link;
                             Link = Link->Next) {
                            FProjectorRenderInfo *Info = Link->Element;
                            if (Info->Render(DynamicActor->Actor->Level->TimeSeconds)) {
                                RI->SetProjectorMaterial(
                                    SceneNode->GetProjectorMaterial(Info, Material), 0);
                                RI->DrawPrimitive(0, FirstIndex, Section.TotalFaces,
                                                  Section.MinIndex, Section.MaxIndex);
                            }
                        }
                        FirstIndex += Section.TotalFaces * 3;
                    }
                }
                RI->PopState();
            }
        }
    }

    if (Mesh->LODModels(CurrentLODLevel).RigidSections.Num()) {
        RI->SetIndexBuffer(&Mesh->LODModels(CurrentLODLevel).RigidIndexBuffer, 0);
        FVertexStream *Stream = &Mesh->LODModels(CurrentLODLevel).RigidVertices;
        RI->SetVertexStreams(0, &Stream, 1);

        TArray<FMatrix> BoneMatrices;
        BoneMatrices.Add(CachedCoords.Num());
        for (INT Bone = 0; Bone < CachedCoords.Num(); Bone++) {
            const FCoords &Current = CachedCoords(Bone);
            const FCoords &Reference = Mesh->RefBasesInverse(Bone);
            FVector XAxis = Reference.XAxis * Current.XAxis.X + Reference.YAxis * Current.XAxis.Y
                + Reference.ZAxis * Current.XAxis.Z;
            FVector YAxis = Reference.XAxis * Current.YAxis.X + Reference.YAxis * Current.YAxis.Y
                + Reference.ZAxis * Current.YAxis.Z;
            FVector ZAxis = Reference.XAxis * Current.ZAxis.X + Reference.YAxis * Current.ZAxis.Y
                + Reference.ZAxis * Current.ZAxis.Z;
            FMatrix &Matrix = BoneMatrices(Bone);
            Matrix.M[3][0] = (Current.XAxis | Reference.Origin) + Current.Origin.X;
            Matrix.M[3][1] = (Current.YAxis | Reference.Origin) + Current.Origin.Y;
            Matrix.M[3][2] = (Current.ZAxis | Reference.Origin) + Current.Origin.Z;
            Matrix.M[3][3] = 1.f;
            Matrix.M[0][0] = XAxis.X;
            Matrix.M[0][1] = YAxis.X;
            Matrix.M[0][2] = ZAxis.X;
            Matrix.M[0][3] = 0.f;
            Matrix.M[1][0] = XAxis.Y;
            Matrix.M[1][1] = YAxis.Y;
            Matrix.M[1][2] = ZAxis.Y;
            Matrix.M[1][3] = 0.f;
            Matrix.M[2][0] = XAxis.Z;
            Matrix.M[2][1] = YAxis.Z;
            Matrix.M[2][2] = ZAxis.Z;
            Matrix.M[2][3] = 0.f;
        }

        INT LastMaterial = -1, LastBone = -1;
        UMaterial *Material = 0;
        for (INT i = 0; i < Mesh->LODModels(CurrentLODLevel).RigidSections.Num(); i++) {
            FSkelMeshSection &Section = Mesh->LODModels(CurrentLODLevel).RigidSections(i);
            if (LastBone != Section.BoneIndex && CachedCoords.Num() > Section.BoneIndex) {
                LastBone = Section.BoneIndex;
                FMatrix BoneToWorld = BoneMatrices(Section.BoneIndex) * LocalToWorld;
                RI->SetTransform(0, BoneToWorld);
            }
            if (Section.TotalFaces) {
                if (Section.MaterialIndex != LastMaterial) {
                    Material = GetMaterial(Mesh->Materials(Section.MaterialIndex).TextureIndex,
                                           Owner);
                    if (RI->CurrentPass == 8 && Material->RequiresSorting())
                        continue;
                    LastMaterial = Section.MaterialIndex;
                    RI->SetMaterial(Material);
                }
                RI->DrawPrimitive(0, Section.MinStreamIndex, Section.TotalFaces, Section.MinIndex,
                                  Section.MaxIndex);
                AActor *ProjectorBase = DynamicActor->Actor->GetProjectorBase();
                if ((ProjectorBase->Projectors.Num() || ProjectorList)
                    && (Pass == 0 || Pass == 6)) {
                    LastMaterial = -1;
                    RI->PushState();
                    RI->SetZBias(1);
                    RI->EnableLighting(0, 0, 0, 0, 0, FSphere(GMath_Zero, 0.f));
                    for (INT j = 0; j < ProjectorBase->Projectors.Num(); j++) {
                        FProjectorRenderInfo *Info = ProjectorBase->Projectors(j);
                        if (!Info->Render(DynamicActor->Actor->Level->TimeSeconds)) {
                            ProjectorBase->Projectors.Remove(j--);
                        } else {
                            RI->SetProjectorMaterial(
                                SceneNode->GetProjectorMaterial(Info, Material), 0);
                            RI->DrawPrimitive(0, Section.MinStreamIndex, Section.TotalFaces,
                                              Section.MinIndex, Section.MaxIndex);
                        }
                    }
                    for (TList<FProjectorRenderInfo *> *Link = ProjectorList; Link;
                         Link = Link->Next) {
                        FProjectorRenderInfo *Info = Link->Element;
                        if (Info->Render(DynamicActor->Actor->Level->TimeSeconds)) {
                            RI->SetProjectorMaterial(
                                SceneNode->GetProjectorMaterial(Info, Material), 0);
                            RI->DrawPrimitive(0, Section.MinStreamIndex, Section.TotalFaces,
                                              Section.MinIndex, Section.MaxIndex);
                        }
                    }
                    RI->PopState();
                }
            }
        }
    }
}

// Never a unit of its own. Link-time code generation passes these functions their arguments in
// registers. The bodies are as large as their register use requires; noinline stands for the
// callers this link does not have.

// The link reads the functions below as context. Other sources record them.

// FAKEMATCH: the original is FSceneNode::Project, 0x112d60
__declspec(noinline) FPlane FSceneNode::Project(const FVector &Point)
{
    const FMatrix &WorldToScreen = *(const FMatrix *)((const BYTE *)this + 0x114);
    FPlane Result = WorldToScreen.TransformFPlane(FPlane(Point, 1.f));
    FLOAT RHW = 1.f / Result.W;
    return FPlane(Result.X * RHW, Result.Y * RHW, Result.Z * RHW, Result.W);
}

// FAKEMATCH: the original is FMatrix::TransformFVector, 0x4ff40
__declspec(noinline) FVector FMatrix::TransformFVector(const FVector &V) const
{
    return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.f));
}

__declspec(noinline)
#include "../math/matrix_product.inl"

void FRenderInterface::EnableLighting(UBOOL Dynamic, UBOOL Static, UBOOL Unused, UBOOL Modulate,
                                      UBOOL LightingOnly, FSphere LightSphere)
{
    Target->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
}

class URenderDevice : public UObject {
public:
    BYTE unk_28[0x58 - 0x28];
    UBOOL unk_58;
};
class UClient;
class UEngine : public UObject {
public:
    BYTE unk_28[8];
    UClient *Client;
    void *Audio;
    URenderDevice *GRenDev;
};
class UClient : public UObject {
public:
    UEngine *Engine;
    BYTE unk_2c[0x4c - 0x2c];
    UBOOL Decals;
    UBOOL unk_50;
    UBOOL Projectors;
};
#include "../render/projector_render_info.inl"

// The program exports IsA, so its callers keep the declared convention.
UBOOL (UObject::*GIsAExport)(UClass *) const = &UObject::IsKindOfClass;

// FAKEMATCH: the original is AActor::GetLightingActor, 0x86200
inline AActor *AActor::GetLightingActor()
{
    return bUseLightingFromBase && Base ? Base->GetLightingActor() : this;
}
AActor *(AActor::*GLightExport)() = &AActor::GetLightingActor;
