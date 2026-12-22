// versus_static_mesh_projector.cpp -- cuts a static mesh to a projector's frustum (Versus 0xc8700).

#include "versus_static_mesh_projector.h"

// FStaticMeshProjectorClipper::FStaticMeshProjectorClipper (0xc8700)
FStaticMeshProjectorClipper::FStaticMeshProjectorClipper(
    AActor *InPrimitive,
    FProjectorRenderInfo *InRenderInfo)
{
    Primitive = InPrimitive;
    RenderInfo = InRenderInfo;

    const FMatrix &LocalToWorld = Primitive->LocalToWorld();
    FVector Direction;
    Direction = RenderInfo->Projector->Rotation.Vector();
    FVector LocalDirection = Primitive->WorldToLocal().TransformNormal(-Direction).SafeNormal();
    FLOAT Determinant = Primitive->GetActorRenderData()->Determinant;
    FLOAT InvTraceDistance = 1.0f / RenderInfo->Projector->MaxTraceDistance;

    NearZ = RenderInfo->Material->MaterialUSize() * RenderInfo->Projector->DrawScale * 0.5
        / appTan(RenderInfo->Projector->FOV * PI / 360.0f);
    FarZ = NearZ + RenderInfo->Projector->MaxTraceDistance;

    Vertices.Add(Primitive->StaticMesh->Vertices.Num());
    INT i;
    for (i = 0; i < Primitive->StaticMesh->Vertices.Num(); i++) {
        FStaticMeshVertex &Source = Primitive->StaticMesh->Vertices(i);
        FClipVertex &Vertex = Vertices(i);

        Vertex.Position = LocalToWorld.TransformFVector(Source.Position);
        Vertex.Screen = RenderInfo->Matrix.TransformFVector(Vertex.Position);
        CalcOutcode(Vertex);

        FLOAT NormalAlpha = 1.0f;
        if (!(RenderInfo->ProjectorFlags & PRF_ProjectOnBackfaces))
            NormalAlpha = Max(Source.Normal | LocalDirection, 0.0f);
        FLOAT GradientAlpha = 1.0f;
        if (RenderInfo->ProjectorFlags & PRF_Gradient)
            GradientAlpha = Clamp(1.0f - ((Vertex.Position - RenderInfo->Projector->Location)
                | Direction) * InvTraceDistance, 0.0f, 1.0f);
        Vertex.Alpha = NormalAlpha * GradientAlpha;
    }

    UBOOL bAttached = 0;
    for (INT SectionIndex = 0; SectionIndex < Primitive->StaticMesh->Sections.Num();
        SectionIndex++) {
        FStaticMeshSection &Section = Primitive->StaticMesh->Sections(SectionIndex);
        FStaticProjectorInfo *Info = new(L"StaticMesh FStaticProjectorInfo") FStaticProjectorInfo;
        if (!Info)
            break;

        if (RenderInfo->MaterialBlendingOp) {
            Info->BaseMaterial = Primitive->StaticMesh->GetSkin(Primitive, SectionIndex);
        } else {
            UMaterial *Material = Primitive->StaticMesh->GetSkin(Primitive, SectionIndex);
            UShader *Shader = Cast<UShader>(Material);
            ULitSpecularMaterial *LitSpecular = Cast<ULitSpecularMaterial>(Material);
            UTexture *Texture = Cast<UTexture>(Material);
            UFinalBlend *FinalBlend = Cast<UFinalBlend>(Material);

            if (Texture && (Texture->bMasked || Texture->bAlphaTexture)) {
                Info->BaseMaterial = Material;
            } else if (Shader) {
                if (Shader->Opacity)
                    Info->BaseMaterial = Material;
                Info->bTwoSided = Shader->TwoSided;
            } else if (LitSpecular) {
                Info->bTwoSided = LitSpecular->TwoSided;
            } else if (FinalBlend && FinalBlend->FrameBufferBlending == FB_AlphaBlend) {
                Info->BaseMaterial = Material;
                Info->bTwoSided = FinalBlend->TwoSided;
            }
        }
        bHasUVs = Info->BaseMaterial != NULL;

        for (INT Triangle = 0; Triangle < Section.NumPrimitives; Triangle++) {
            _WORD V0, V1, V2;
            if (Section.IsStrip) {
                if (Triangle & 1) {
                    V0 = Primitive->StaticMesh->Indices(Section.FirstIndex + Triangle + 1);
                    V1 = Primitive->StaticMesh->Indices(Section.FirstIndex + Triangle);
                    V2 = Primitive->StaticMesh->Indices(Section.FirstIndex + Triangle + 2);
                } else {
                    V0 = Primitive->StaticMesh->Indices(Section.FirstIndex + Triangle);
                    V1 = Primitive->StaticMesh->Indices(Section.FirstIndex + Triangle + 1);
                    V2 = Primitive->StaticMesh->Indices(Section.FirstIndex + Triangle + 2);
                }
                if (V0 == V1 || V0 == V2 || V1 == V2)
                    continue;
            } else {
                V0 = Primitive->StaticMesh->Indices(Section.FirstIndex + Triangle * 3);
                V1 = Primitive->StaticMesh->Indices(Section.FirstIndex + Triangle * 3 + 1);
                V2 = Primitive->StaticMesh->Indices(Section.FirstIndex + Triangle * 3 + 2);
            }

            if (Vertices(V0).Outcode & Vertices(V1).Outcode & Vertices(V2).Outcode)
                continue;
            if (Vertices(V0).Alpha + Vertices(V1).Alpha + Vertices(V2).Alpha == 0.0f)
                continue;

            if (RenderInfo->Projector->bClipStaticMesh
                && (Vertices(V0).Outcode | Vertices(V1).Outcode | Vertices(V2).Outcode)) {
                if (Determinant < 0.0f)
                    ClipTriangle(Info->Indices, -1 - V2, -1 - V1, -1 - V0);
                else
                    ClipTriangle(Info->Indices, -1 - V0, -1 - V1, -1 - V2);
            } else if (Determinant < 0.0f) {
                Info->Indices.AddItem(Indices.AddUniqueItem(-1 - V2));
                Info->Indices.AddItem(Indices.AddUniqueItem(-1 - V1));
                Info->Indices.AddItem(Indices.AddUniqueItem(-1 - V0));
            } else {
                Info->Indices.AddItem(Indices.AddUniqueItem(-1 - V0));
                Info->Indices.AddItem(Indices.AddUniqueItem(-1 - V1));
                Info->Indices.AddItem(Indices.AddUniqueItem(-1 - V2));
            }
        }

        if (!Info->Indices.Num()) {
            delete Info;
        } else {
            Info->Vertices.Add(Indices.Num());
            for (i = 0; i < Indices.Num(); i++) {
                FClipVertex &Vertex = GetVertex(Indices(i));
                Info->Vertices(i).Position = Vertex.Position;
                Info->Vertices(i).Alpha = Vertex.Alpha;
            }

            if (Info->BaseMaterial) {
                Info->BaseUVs.Add(Indices.Num());
                for (i = 0; i < Indices.Num(); i++) {
                    if (Primitive->StaticMesh->UVStreams.Num() && Indices(i) < 0) {
                        FProjectorUV &UV = Primitive->StaticMesh->UVStreams(0).UVs(-1 - Indices(i));
                        Info->BaseUVs(i).U = UV.U;
                        Info->BaseUVs(i).V = UV.V;
                    } else if (Indices(i) >= 0) {
                        FClippedVertex &Vertex = ClippedVertices(Indices(i));
                        Info->BaseUVs(i).U = Vertex.UV.U;
                        Info->BaseUVs(i).V = Vertex.UV.V;
                    } else {
                        Info->BaseUVs(i).U = 0.0f;
                        Info->BaseUVs(i).V = 0.0f;
                    }
                }
            }

            Info->RenderInfo = RenderInfo->AddReference();
            bAttached = 1;
            Primitive->StaticMeshProjectors.AddItem(Info);
            Indices.Empty();
        }
    }

    if (bAttached)
        Primitive->GetLevel()->StaticMeshProjectors.AddUniqueItem(&Primitive->StaticMeshProjectors);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Memory) { return Memory; }
void Driver_ClipStaticMesh(
    FStaticMeshProjectorClipper *Clipper,
    AActor *Actor,
    FProjectorRenderInfo *Info)
{
    Escape(&GMalloc);
    new(Clipper) FStaticMeshProjectorClipper(Actor, Info);
    Escape(Clipper);
    new(Clipper + 1) FStaticMeshProjectorClipper(Actor + 1, Info + 1);
}
