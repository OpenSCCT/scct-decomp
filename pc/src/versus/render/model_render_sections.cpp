// model_render_sections.cpp -- builds the vertex streams a model is drawn from

#include "model_render_sections.h"

// Poly flags that separate one render section from another. The flag names are invented.
#define PF_SectionMask 0x2400100
// Set by the section itself for a material that asks for it.
#define PF_SectionMaterial 0x80000

// UModel::ClearRenderData -- drops the sections and the nodes' links to them
void UModel::ClearRenderData(URenderDevice *RenDev)
{
    if (Sections.Num()) {
        if (RenDev)
            for (INT SectionIndex = 0; SectionIndex < Sections.Num(); SectionIndex++)
                RenDev->FlushResource(Sections(SectionIndex).CacheId);

        for (INT NodeIndex = 0; NodeIndex < Nodes.Num(); NodeIndex++) {
            Nodes(NodeIndex).iSection = INDEX_NONE;
            Nodes(NodeIndex).iFirstVertex = INDEX_NONE;
        }

        Sections.Empty();
    }
}

// UModel::BuildRenderData -- sorts the nodes into sections by material, flags and light map
// texture, and writes each node's vertices to its section
void UModel::BuildRenderData()
{
    ClearRenderData(0);

    for (INT NodeIndex = 0; NodeIndex < Nodes.Num(); NodeIndex++) {
        FBspNode &Node = Nodes(NodeIndex);
        FBspSurf &Surf = Surfs(Node.iSurf);
        FLightMap *LightMap = Node.iLightMap != INDEX_NONE ? &LightMaps(Node.iLightMap) : 0;
        UMaterial *Material = Surf.Material ? Surf.Material : GEngine->DefaultMaterial;
        DWORD PolyFlags = Surf.PolyFlags & PF_SectionMask;
        INT iLightMapTexture = LightMap ? LightMap->iTexture : INDEX_NONE;
        INT LightMap10 = LightMap ? LightMap->iZone : INDEX_NONE;

        if (Node.NumVertices > 0) {
            FBspSection *Section = 0;
            for (INT SectionIndex = 0; SectionIndex < Sections.Num(); SectionIndex++) {
                if (Sections(SectionIndex).Material == Material
                    && (Sections(SectionIndex).PolyFlags & ~PF_SectionMaterial) == PolyFlags
                    && Sections(SectionIndex).iLightMapTexture == iLightMapTexture
                    && Sections(SectionIndex).Vertices.Num() + Node.NumVertices < 65535
                    && (GSys->CurrentPlatform != 1
                        || Sections(SectionIndex).unk_2c == LightMap10)) {
                    Section = &Sections(SectionIndex);
                    break;
                }
            }
            if (!Section)
                Section = new (Sections) FBspSection(Material, PolyFlags, iLightMapTexture,
                                                     LightMap10);

            Node.iSection = Section - &Sections(0);
            Node.iFirstVertex = Section->Vertices.Add(Node.NumVertices);

            FMatrix WorldToTexture = FCoords(Points(Surf.pBase), Vectors(Surf.vTextureU),
                                             Vectors(Surf.vTextureV),
                                             Vectors(Surf.vNormal)).Matrix();
            FLOAT USize = Material->MaterialUSize();
            FLOAT VSize = Material->MaterialVSize();
            FBspVertex *DestVertices = &Section->Vertices(Node.iFirstVertex);
            FLOAT TotalU = 0.0f;
            FLOAT TotalV = 0.0f;

            for (INT VertexIndex = 0; VertexIndex < Node.NumVertices; VertexIndex++) {
                FVector Position = Points(Verts(Node.iVertPool + VertexIndex).pVertex);
                FVector TexCoord = WorldToTexture.TransformFPlane(FPlane(Position, 1.0f));
                DestVertices[VertexIndex].Position = Position;
                DestVertices[VertexIndex].U = TexCoord.X * (1.0f / USize);
                DestVertices[VertexIndex].V = TexCoord.Y * (1.0f / VSize);
                TotalU += DestVertices[VertexIndex].U;
                TotalV += DestVertices[VertexIndex].V;
                if (LightMap) {
                    FVector LightMapCoord = LightMap->WorldToLightMap.TransformFVector(
                        DestVertices[VertexIndex].Position);
                    DestVertices[VertexIndex].U2 = (LightMap->OffsetX + LightMapCoord.X)
                                                   * (1.0f / LIGHTMAP_TEXTURE_SIZE);
                    DestVertices[VertexIndex].V2 = (LightMap->OffsetY + LightMapCoord.Y)
                                                   * (1.0f / LIGHTMAP_TEXTURE_SIZE);
                }
                DestVertices[VertexIndex].Normal = Node.Plane;
            }

            // Move the texture coordinates close to the origin.
            FLOAT UBase = appFloor(TotalU / Node.NumVertices + 0.5f);
            FLOAT VBase = appFloor(TotalV / Node.NumVertices + 0.5f);
            for (VertexIndex = 0; VertexIndex < Node.NumVertices; VertexIndex++) {
                DestVertices[VertexIndex].U -= UBase;
                DestVertices[VertexIndex].V -= VBase;
            }

            Section->NumNodes++;
            Section->Revision++;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_BuildRenderData(UModel *First, UModel *Second)
{
    Escape(&GMalloc);
    First->BuildRenderData();
    Second->BuildRenderData();
}

// Bodies of functions that UModel::BuildRenderData calls, so that the linker gives each call the
// registers retail has.

// The link reads the functions below as context. Other sources record them.

// FCoords::Matrix (0x50830)
__declspec(noinline) FMatrix FCoords::Matrix() const
{
    FMatrix M;
    M.M[0][0] = XAxis.X; M.M[0][1] = YAxis.X; M.M[0][2] = ZAxis.X; M.M[0][3] = 0.f;
    M.M[1][0] = XAxis.Y; M.M[1][1] = YAxis.Y; M.M[1][2] = ZAxis.Y; M.M[1][3] = 0.f;
    M.M[2][0] = XAxis.Z; M.M[2][1] = YAxis.Z; M.M[2][2] = ZAxis.Z; M.M[2][3] = 0.f;
    M.M[3][0] = -Origin | XAxis;
    M.M[3][1] = -Origin | YAxis;
    M.M[3][2] = -Origin | ZAxis;
    M.M[3][3] = 1.f;
    return M;
}

// The constructor that FBspSection calls first (0x10a250).
__declspec(noinline) FBspVertexStream::FBspVertexStream()
{
    CacheId = GCacheIdCounter++ * 0x100 + 0xe1;
    Revision = 0;
}

// FBspSection::FBspSection (0x10a730)
__declspec(noinline) FBspSection::FBspSection(UMaterial *InMaterial, DWORD InPolyFlags,
                                              INT InLightMapTexture, INT In2c)
    : NumNodes(0), Material(InMaterial), PolyFlags(InPolyFlags),
      iLightMapTexture(InLightMapTexture), unk_2c(In2c)
{
    if (Material->IsEchelonLightFriendly())
        PolyFlags |= 0x80000;
    else
        PolyFlags &= ~0x80000;
}

// FAKEMATCH: the original is the section destructor that frees both arrays, 0xa8c70.
__declspec(noinline) FBspSection::~FBspSection()
{
}
