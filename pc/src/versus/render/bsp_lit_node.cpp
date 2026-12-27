// bsp_lit_node.cpp -- adds a BSP node to a draw list with its lights and projectors
//
// Each dynamic light that reaches the node gets the node in a list of its own. The projectors on
// the node become primitives of the projector batches: those cut in advance, then those of this
// frame, whose frustum clips the node's polygon here.

#include "bsp_lit_node_types.h"
#include "../math/poly_init.inl"

extern TList<FProjectorRenderBatch *> *GProjectorList;

// FProjectorRenderBatch::FProjectorRenderBatch
inline FProjectorRenderBatch::FProjectorRenderBatch(UMaterial *Base, FProjectorRenderInfo *Info,
                                                    UBOOL TwoSided)
    : BaseMaterial(Base), ProjectedMaterial(Info->Material),
      MaterialBlendingOp(Info->MaterialBlendingOp),
      FrameBufferBlendingOp(Info->FrameBufferBlendingOp), bTwoSided(TwoSided),
      bBorderClampMode((Info->ProjectorFlags & PRF_BorderClampMode) != 0), VertexDataSize(0),
      IndexDataSize(0)
{
    VertexStride = 28;
    if (Base)
        VertexStride = 36;
}

// FBspDrawList::AddLitNode (the name is invented)
void FBspDrawList::AddLitNode(INT iNode, FDynamicLight **Lights, INT NumLights,
                              FProjectorRenderInfo **Projectors, INT NumProjectors,
                              FLevelSceneNode *SceneNode)
{
    FBspSection &Section = Model->Sections(iSection);
    FBspNode &Node = Model->Nodes(iNode);
    FBspSurf &Surf = Model->Surfs(Node.iSurf);

    AddNode(iNode);

    if (!(Section.PolyFlags & PF_Unlit) && Section.iLightMap != INDEX_NONE) {
        for (INT i = 0; i < NumLights; i++) {
            FDynamicLight *Light = Lights[i];
            if (!Light->Dynamic)
                continue;
            if (Light->Actor->LightEffect == LE_Sunlight) {
                if (!((-Light->Direction | Node.Plane) > 0.f ||
                      ((-Light->Direction | Node.Plane) < 0.f && (Surf.PolyFlags & PF_TwoSided))))
                    continue;
            } else {
                if ((Light->Position - Node.Sphere).SizeSquared() >
                    Square(Light->Radius + Node.Sphere.W))
                    continue;
                if (!(Section.PolyFlags & PF_TwoSided) && Node.Plane.PlaneDot(Light->Position) < 0.f)
                    continue;
            }
            if (Light->Actor->bAffectOwnZoneOnly &&
                Light->Actor->Region.ZoneNumber != Node.iZone[1])
                continue;

            FBspLightDrawList *List = 0;
            for (TList<FBspLightDrawList *> *Link = LightDrawLists; Link; Link = Link->Next)
                if (Link->Element->Light == Light) {
                    List = Link->Element;
                    break;
                }
            if (!List) {
                List = new (GSceneMem) FBspLightDrawList(*this, Light);
                LightDrawLists = new (GSceneMem) TList<FBspLightDrawList *>(List, LightDrawLists);
            }
            List->AddNode(iNode);
        }
    }

    for (INT i = 0; i < Node.Projectors.Num(); i++) {
        FStaticProjectorInfo *Info = Node.Projectors(i);
        if (!Info->RenderInfo->Render(
                SceneNode->Viewport->Actor->GetViewTarget()->Level->TimeSeconds)) {
            delete Node.Projectors(i);
            Node.Projectors.Remove(i--);
        }
    }

    for (INT i = 0; i < Node.Projectors.Num(); i++) {
        FStaticProjectorInfo *Ref = Node.Projectors(i);
        if (!(Section.PolyFlags & PF_Unlit) || (Ref->RenderInfo->ProjectorFlags & PRF_ProjectOnUnlit)) {
            FProjectorRenderBatch *Batch = 0;
            for (TList<FProjectorRenderBatch *> *Link = GProjectorList; Link; Link = Link->Next) {
                FProjectorRenderBatch *B = Link->Element;
                if (B->ProjectedMaterial == Ref->RenderInfo->Material &&
                    B->FrameBufferBlendingOp == Ref->RenderInfo->FrameBufferBlendingOp &&
                    B->MaterialBlendingOp == Ref->RenderInfo->MaterialBlendingOp &&
                    B->BaseMaterial == Ref->BaseMaterial && B->bTwoSided == Ref->bTwoSided &&
                    B->VertexDataSize < 100000)
                    Batch = B;
            }
            if (!Batch) {
                Batch = new (GSceneMem)
                    FProjectorRenderBatch(Ref->BaseMaterial, Ref->RenderInfo, Ref->bTwoSided);
                GProjectorList =
                    new (GSceneMem) TList<FProjectorRenderBatch *>(Batch, GProjectorList);
            }
            Batch->AddPrimitive(new (GSceneMem) FBspStaticProjectorPrimitive(Ref));
        }
    }

    for (INT i = 0; i < NumProjectors; i++) {
        FProjectorRenderInfo *Info = Projectors[i];
        if (!(Section.PolyFlags & PF_Unlit) || (Info->ProjectorFlags & PRF_ProjectOnUnlit)) {
            FPoly Poly;
            Poly.Init();
            for (INT VertexIndex = 0; VertexIndex < Node.NumVertices; VertexIndex++)
                Poly.Vertex[VertexIndex] =
                    Model->Points(Model->Verts(Node.iVertPool + VertexIndex).pVertex);
            Poly.Normal = Node.Plane;
            Poly.NumVertices = Node.NumVertices;

            INT PlaneIndex;
            if (Info->ProjectorFlags & PRF_unk_40)
                PlaneIndex = 1;
            else
                PlaneIndex = 0;
            for (; PlaneIndex < 6; PlaneIndex++) {
                FPlane &Plane = Info->FrustumPlanes[PlaneIndex];
                if (!Poly.Split(Plane, Plane * Plane.W, 1)) {
                    Poly.NumVertices = 0;
                    break;
                }
            }

            if (Poly.NumVertices > 0) {
                UMaterial *BaseMaterial = 0;
                UBOOL bTwoSided = 0;
                if (Info->MaterialBlendingOp) {
                    BaseMaterial = Section.Material;
                } else {
                    UTexture *Texture = Cast<UTexture>(Section.Material);
                    if (Texture && (Texture->bMasked || Texture->bAlphaTexture)) {
                        BaseMaterial = Section.Material;
                    } else if (UShader *Shader = Cast<UShader>(Section.Material)) {
                        if (Shader->Opacity)
                            BaseMaterial = Section.Material;
                        bTwoSided = Shader->TwoSided;
                    } else if (UFinalBlend *FinalBlend = Cast<UFinalBlend>(Section.Material)) {
                        if (FinalBlend->FrameBufferBlending == FB_AlphaBlend) {
                            BaseMaterial = Section.Material;
                            bTwoSided = FinalBlend->TwoSided;
                        }
                    }
                }

                FProjectorRenderBatch *Batch = 0;
                for (TList<FProjectorRenderBatch *> *Link = GProjectorList; Link;
                     Link = Link->Next) {
                    FProjectorRenderBatch *B = Link->Element;
                    if (B->ProjectedMaterial == Info->Material &&
                        B->FrameBufferBlendingOp == Info->FrameBufferBlendingOp &&
                        B->MaterialBlendingOp == Info->MaterialBlendingOp &&
                        B->BaseMaterial == BaseMaterial && B->bTwoSided == bTwoSided &&
                        B->VertexDataSize < 100000)
                        Batch = B;
                }
                if (!Batch) {
                    Batch = new (GSceneMem) FProjectorRenderBatch(BaseMaterial, Info, bTwoSided);
                    GProjectorList =
                        new (GSceneMem) TList<FProjectorRenderBatch *>(Batch, GProjectorList);
                }

                FVector *Vertices = New<FVector>(GSceneMem, Poly.NumVertices);
                for (INT VertexIndex = 0; VertexIndex < Poly.NumVertices; VertexIndex++)
                    Vertices[VertexIndex] = Poly.Vertex[Poly.NumVertices - 1 - VertexIndex];
                Batch->AddPrimitive(new (GSceneMem) FProjectorPolygonStream(
                    BaseMaterial, Info, Vertices, Poly.NumVertices, Poly.Normal));
            }
        }
    }
}

// Scaffolding for the link, not part of the unit. The caller keeps its stack aligned to eight
// bytes for its own double. The link then knows that the function above need not align its own.
void Escape(void *);
void Driver_14e9f0(FBspDrawList *List, INT iNode, FDynamicLight **Lights, INT NumLights,
                   FProjectorRenderInfo **Projectors, INT NumProjectors,
                   FLevelSceneNode *SceneNode)
{
    INT Local;
    Escape(&GMalloc);
    Escape(&GSceneMem);
    Escape(&FMemStack::UnusedChunks);
    Escape(&Local);
    DOUBLE CurrentTime = SceneNode->Viewport->Actor->Level->TimeSeconds;
    Projectors[0]->Render(CurrentTime);
    List->AddLitNode(iNode, Lights, NumLights, Projectors, NumProjectors, SceneNode);
    List[1].AddLitNode(iNode + 1, Lights + 1, NumLights + 1, Projectors + 1, NumProjectors + 1,
                       SceneNode + 1);
    Projectors[1]->Render(CurrentTime);
}

// The link reads the functions below as context. Other sources record them.

// FBspNodeList::FBspNodeList
__declspec(noinline) FBspNodeList::FBspNodeList(UModel *InModel, INT InSection)
{
    Model = InModel;
    iSection = InSection;
    NumNodes = 0;
    NumTriangles = 0;
    Nodes = New<INT>(GSceneMem, Model->Sections(iSection).NumNodes);
}

// FBspLightDrawList::FBspLightDrawList
__declspec(noinline) FBspLightDrawList::FBspLightDrawList(const FBspNodeList &DrawList,
                                                          FDynamicLight *InLight)
    : FBspNodeList(DrawList.Model, DrawList.iSection), Light(InLight)
{
}
