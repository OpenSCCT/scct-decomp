// actor_shapes.cpp -- the meshes an actor shows and collides with, and the glow of its materials
#include "../level/level.h"
#include "../materials/material.h"
#include "../mesh/skeletal_mesh.h"
#include "../mesh/static_mesh.h"
#include "../object/class.h"
#include "../script/script_frame.h"
#include "actor.h"

// AActor::execAnimBlendParams: how much a channel of the skeleton's animation counts, and from which bone on.
void AActor::execAnimBlendParams(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_GET_FLOAT_OPTX(BlendAlpha, 0.0f);
    P_GET_FLOAT_OPTX(InTime, 0.0f);
    P_GET_FLOAT_OPTX(OutTime, 0.0f);
    P_GET_NAME_OPTX(BoneName, NAME_None);
    P_FINISH;
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        ((USkeletalMeshInstance *)MeshInstance)->ApplyBlendParams(Channel, BlendAlpha, InTime, OutTime, BoneName);
    }
}

// AActor::SetDASkinGlowIntensity: the colour of the glow in every material of the actor. The name is that of the native
// function that calls it.
void AActor::SetDASkinGlowIntensity(BYTE A, BYTE R, BYTE G, BYTE B)
{
    if (DrawType == DT_StaticMesh && StaticMesh) {
        for (INT i = 0; i < StaticMesh->Materials.Num(); i++) {
            FStaticMeshSection &Section = StaticMesh->Materials(i);
            if (Section.Material) {
                UEGlow *Glow = FindGlow(Section.Material);
                if (Glow && Glow->GlowMaterial) {
                    Glow->GlowColorScale.R = R;
                    Glow->GlowColorScale.G = G;
                    Glow->GlowColorScale.B = B;
                    Glow->GlowColorScale.A = A;
                }
            }
        }
    } else if (DrawType == DT_Mesh) {
        USkeletalMesh *SkeletalMesh = (USkeletalMesh *)Mesh;
        for (INT i = 0; i < SkeletalMesh->Sections.Num(); i++) {
            FSkinSection &Section = SkeletalMesh->Sections(i);
            UMaterial *Material = Mesh->MeshGetInstance(this)->GetMaterial(
                SkeletalMesh->LodMaterials(Section.LodMaterial).MaterialIndex, this);
            UEGlow *Glow = FindGlow(Material);
            if (Glow && Glow->GlowMaterial) {
                Glow->GlowColorScale.R = R;
                Glow->GlowColorScale.G = G;
                Glow->GlowColorScale.B = B;
                Glow->GlowColorScale.A = A;
            }
        }
    }
}

// AActor::SetStaticMesh: shows another static mesh. The name is that of the native function that calls it.
void AActor::SetStaticMesh(UStaticMesh *NewStaticMesh)
{
    if (!NewStaticMesh || Cast<UStaticMesh>(NewStaticMesh)) {
        if (bUseCollision && GetLevel() && GetLevel()->Hash) {
            GetLevel()->Hash->RemoveActor(this);
        }
        StaticMesh = NewStaticMesh;
        if (StaticMeshInstance) {
            StaticMeshInstance->SaveCount = 0;
        }
        if (bUseCollision && GetLevel() && GetLevel()->Hash) {
            GetLevel()->Hash->AddActor(this);
        }
        ClearRenderData();
    }
}

// AActor::SetCollisionPrim: collides with another static mesh. The name is that of the native function that calls it.
void AActor::SetCollisionPrim(UStaticMesh *NewPrimitive)
{
    if (NewPrimitive && Cast<UStaticMesh>(NewPrimitive)) {
        if (bUseCollision && GetLevel()->Hash) {
            GetLevel()->Hash->RemoveActor(this);
        }
        CollisionPrimitive = NewPrimitive;
        if (bUseCollision && GetLevel()->Hash) {
            GetLevel()->Hash->AddActor(this);
        }
        ClearRenderData();
    }
}
