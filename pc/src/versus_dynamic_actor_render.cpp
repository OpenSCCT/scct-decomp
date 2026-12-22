// versus_dynamic_actor_render.cpp -- FDynamicActor::Render, which draws one actor (Versus)
#include "versus_dynamic_actor_render_types.h"

// 0x92b40: the class test by prime numbers. Its callers treat it as an ordinary member call.
__declspec(noinline) inline UBOOL UObject::IsA_92b40(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

// 0x114fe0: FDynamicActor::Render
__declspec(noinline) void FDynamicActor::Render(FLevelSceneNode *SceneNode,
                                                FDynamicLightList *InLights,
                                                FProjectorList *InProjectors,
                                                FRenderInterface *RI, INT Pass,
                                                FDynamicActorNode **PostRender)
{
    if (SceneNode->Viewport->IsHitTesting())
        SceneNode->Viewport->PushHit(HActor(Actor), sizeof(HActor));

    Actor->LastRenderTime = Actor->Level->TimeSeconds;

    if (Actor->UsesLightBeam && RI->CurrentPass == 9) {
        if (Actor->LightBeamMesh) {
            Actor->StaticMesh = Actor->LightBeamMesh;
            BYTE DrawType = Actor->DrawType;
            Actor->DrawType = DT_StaticMesh;
            RenderStaticMesh(this, SceneNode, InLights, InProjectors, RI);
            Actor->StaticMesh = 0;
            Actor->DrawType = DrawType;
        }
    } else if (Actor->DrawType == DT_StaticMesh && Actor->StaticMesh) {
        RenderStaticMesh(this, SceneNode, InLights, InProjectors, RI);
    } else if (Actor->DrawType == DT_Mesh && Actor->Mesh) {
        APawn *Pawn = Actor->IsA_92b40(&APawn::PrivateStaticClass) ? (APawn *)Actor : 0;
        if (Pawn)
            RI->unk_va0(Pawn->SelfIllumFactor);
        Actor->Mesh->MeshGetInstance(Actor)->Render(this, SceneNode, InLights, InProjectors, RI);

        USkeletalMesh *SkeletalMesh = Cast<USkeletalMesh>(Actor->Mesh);
        if (SkeletalMesh) {
            for (INT i = 0; i < Actor->Attached.Num(); i++) {
                AActor *Attached = Actor->Attached(i);
                if (Attached && !Attached->bDeleteMe && Attached->AttachmentBone.Index) {
                    FName Bone = Attached->AttachmentBone;
                    BYTE bLightingPass = RI->CurrentPass == 4 || RI->CurrentPass == 7 ||
                                         RI->CurrentPass == 8 || RI->CurrentPass == 6;
                    if (RI->CurrentPass == 1) {
                        if (Attached->HeatOpacity != 1.f)
                            continue;
                    } else if (RI->CurrentPass == 13) {
                        if (Attached->EMFOpacity != 1.f)
                            continue;
                    }
                    if (bLightingPass && Attached->bIgnoreEchelonLighting &&
                        Attached->bIgnoreDynamicEchelonLighting)
                        continue;

                    Attached->AttachmentBone.Index = 0;
                    UBOOL bVisible = SceneNode->FilterActor(Attached);
                    Attached->AttachmentBone = Bone;
                    if (bVisible && SceneNode->unk_v2c(Attached) &&
                        SkeletalMesh->SetAttachmentLocation(Actor, Attached)) {
                        Attached->Invalidate();
                        FDynamicActor *DynamicActor = Attached->GetDynamicActor();
                        if (DynamicActor->BoundingBox.CheckValid()) {
                            if (Attached->DrawType == DT_Particle ||
                                ActorRequiresSorting(Attached)) {
                                if (Pass == 0)
                                    DynamicActor->Render(SceneNode, InLights, InProjectors, RI,
                                                         Pass, PostRender);
                                else if (Pass == 1)
                                    *PostRender = new (GSceneMem)
                                        FDynamicActorNode(DynamicActor, *PostRender);
                            } else {
                                DynamicActor->Render(SceneNode, InLights, InProjectors, RI, Pass,
                                                     PostRender);
                            }
                        }
                    }
                }
            }
        }
        RI->unk_va0(255);
    } else if (Actor->DrawType == DT_SoftBody) {
        UESoftBody *SoftBody = ((AESoftBodyActor *)Actor)->SoftBody;
        if (SoftBody)
            SoftBody->Render(this, SceneNode, InLights, InProjectors, RI);
    } else if (Actor->DrawType == DT_Brush && Actor->IsA_92b40(&ABrush::PrivateStaticClass) &&
               Actor->Brush) {
        // Brushes are not drawn here; retail jumps to the end.
    } else if (Actor->DrawType == DT_Sprite && Actor->Texture) {
        RenderSprite(Actor, SceneNode, RI);
    } else if (Actor->DrawType == DT_Particle && Actor->IsA_92b40(&AEmitter::PrivateStaticClass)) {
        if (SceneNode->Viewport->Actor->RendMap != 38 && RI->CurrentPass != 2)
            Cast<AEmitter>(Actor)->Render(this, SceneNode, InLights, RI);
    } else if (Actor->DrawType == DT_Rain && Actor->IsA_92b40(&AERainVolume::PrivateStaticClass)) {
        DrawRainVolume(Actor, SceneNode, RI);
    }

    if (SceneNode->Viewport->IsHitTesting())
        SceneNode->Viewport->PopHit(0);
}

typedef double DOUBLE;
void Escape(void *);
void UseTime(DOUBLE Time);

// Scaffolding for the link, not part of the unit.
void Driver_dynamic_actor_render(FDynamicActor *First, FDynamicActor *Second,
                                 FLevelSceneNode *SceneNode, FDynamicLightList *Lights,
                                 FProjectorList *Projectors, FRenderInterface *RI,
                                 FDynamicActorNode **PostRender)
{
    FVector Local;
    Escape(&Local);
    DOUBLE Aligned = SceneNode->Viewport->Actor->Level->TimeSeconds;
    UseTime(Aligned);
    First->Render(SceneNode, Lights, Projectors, RI, 0, PostRender);
    Second->Render(SceneNode, Lights, Projectors, RI, 1, PostRender);
    UseTime(Aligned);
}

UBOOL (UObject::*GIsA_92b40)(UClass *) const = &UObject::IsA_92b40;
