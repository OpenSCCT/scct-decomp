// model_object.cpp -- UModel, a brush or the solid part of a level: making, loading, saving and freeing it
#include "model.h"
#include "../actor/volumes.h"

#define AR_INDEX(Value) (*(FCompactIndex *)&(Value))

// operator<<(FMatrix)
FArchive &operator<<(FArchive &Ar, FMatrix &M)
{
    return Ar << M.M[0][0] << M.M[0][1] << M.M[0][2] << M.M[0][3]
              << M.M[1][0] << M.M[1][1] << M.M[1][2] << M.M[1][3]
              << M.M[2][0] << M.M[2][1] << M.M[2][2] << M.M[2][3]
              << M.M[3][0] << M.M[3][1] << M.M[3][2] << M.M[3][3];
}

// operator<<(FLeaf)
FArchive &operator<<(FArchive &Ar, FLeaf &Leaf)
{
    Ar << AR_INDEX(Leaf.iZone) << AR_INDEX(Leaf.unk_4) << AR_INDEX(Leaf.unk_8);
    Ar.Serialize(Leaf.unk_c, sizeof(Leaf.unk_c));
    return Ar;
}

// operator<<(FLightMapSurface)
FArchive &operator<<(FArchive &Ar, FLightMapSurface &Surface)
{
    Ar << Surface.unk_0 << Surface.unk_4 << Surface.unk_8 << Surface.unk_48;
    Ar << Surface.unk_ac << Surface.unk_ad;
    Ar << Surface.unk_88 << Surface.unk_94 << Surface.unk_a0;
    Ar << AR_INDEX(Surface.unk_b0) << AR_INDEX(Surface.unk_b4);
    Ar << AR_INDEX(Surface.unk_b8) << AR_INDEX(Surface.unk_bc);
    return Ar;
}

// operator<<(FBspVertex)
//
// Older files count the texture coordinates in texels of a picture of 2048.
FArchive &operator<<(FArchive &Ar, FBspVertex &Vertex)
{
    Ar << Vertex.Position << Vertex.U << Vertex.V << Vertex.U2 << Vertex.V2;
    if (Ar.GetPackageVer() < 0x39) {
        Vertex.U *= 2048.f;
        Vertex.V *= 2048.f;
        Vertex.U2 *= 2048.f;
        Vertex.V2 *= 2048.f;
    }
    return Ar;
}

// operator<<(FBspSurf)
FArchive &operator<<(FArchive &Ar, FBspSurf &Surf)
{
    FLOAT Unused = 0.f;
    Ar << *(UObject **)&Surf.Material;
    Ar << Surf.PolyFlags;
    Ar << AR_INDEX(Surf.pBase) << AR_INDEX(Surf.unk_c);
    Ar << AR_INDEX(Surf.unk_10) << AR_INDEX(Surf.unk_14);
    Ar << AR_INDEX(Surf.unk_18);
    Ar << AR_INDEX(Surf.unk_1c);
    Ar << *(UObject **)&Surf.Actor;
    if (Ar.IsLoading())
        Surf.PolyFlags &= ~0x10000000;
    Ar << Surf.Plane;
    if (Ar.GetPackageVer() >= 0x21) {
        Ar << Surf.unk_54;
        if (Ar.GetPackageVer() < 0x29)
            Ar << Unused;
    }
    if (Ar.GetPackageVer() >= 0x28)
        Ar << Surf.unk_58;
    else
        Surf.unk_58 = 0;
    if (Ar.GetPackageVer() >= 0x42) {
        if (Ar.GetPackageVer() < 0x44) {
            INT Old;
            Ar << Old;
        }
        if (Ar.GetPackageVer() < 0x4d) {
            FName Name(NAME_None);
            for (INT i = 0; i < 4; i++)
                Ar << Name;
        }
        if (Ar.IsLoading() || Ar.IsSaving()) {
            if (Ar.GetPackageVer() >= 0x47) {
                for (INT i = 0; i < 4; i++)
                    Ar << Surf.Lights[i];
            } else {
                for (INT i = 0; i < 4; i++)
                    Surf.Lights[i] = 0;
            }
        }
    } else {
        for (INT i = 0; i < 4; i++)
            Surf.Lights[i] = 0;
    }
    if (Ar.GetPackageVer() >= 0x56) {
        Ar << Surf.unk_6c << Surf.unk_70;
    } else {
        Surf.unk_6c = 0.9f;
        Surf.unk_70 = 1000.f;
    }
    if (Ar.GetPackageVer() < 0x68)
        Surf.unk_58 &= 0x3f;
    if (Ar.GetPackageVer() >= 0x70)
        Ar << Surf.unk_74;
    else
        Surf.unk_74 = 1.f;
    if (Ar.GetPackageVer() < 0x73)
        Surf.unk_78 = 1.f;
    else
        Ar << Surf.unk_78;
    if (Ar.GetPackageVer() >= 0x79)
        Ar << Surf.unk_3c[0] << Surf.unk_3c[1] << Surf.unk_3c[2] << Surf.unk_3c[3] << Surf.unk_3c[4]
           << Surf.unk_50;
    return Ar;
}

// operator<<(FPoly)
FArchive &operator<<(FArchive &Ar, FPoly &Poly)
{
    Ar << AR_INDEX(Poly.NumVertices);
    Ar << Poly.Base << Poly.Normal << Poly.unk_18 << Poly.unk_24;
    for (INT i = 0; i < Poly.NumVertices; i++)
        Ar << Poly.Vertex[i];
    Ar << Poly.PolyFlags;
    Ar << Poly.unk_f4 << *(UObject **)&Poly.Material << Poly.unk_fc;
    Ar << AR_INDEX(Poly.unk_104) << AR_INDEX(Poly.unk_108);
    if (Ar.IsLoading())
        Poly.PolyFlags &= ~0x10000000;
    if (Ar.GetPackageVer() >= 0x28)
        Ar << Poly.unk_19c;
    else
        Poly.unk_19c = 0;
    return Ar;
}

// FZoneSet::operator=
//
// Takes over a set of 64 zones from an older file.
void FZoneSet::operator=(QWORD Old)
{
    Clear();
    for (INT i = 0; i < 64; i++)
        if (Old & ((QWORD)1 << i))
            Set(i);
}

// UModel::PostLoad
//
// Every surface learns which nodes lie on it.
void UModel::PostLoad()
{
    for (INT i = 0; i < Nodes.Num(); i++)
        Surfs(Nodes(i).iSurf).Nodes.AddItem(i);
    UObject::PostLoad();
}

// operator<<(FZoneProperties)
FArchive &operator<<(FArchive &Ar, FZoneProperties &Zone)
{
    Ar << *(UObject **)&Zone.ZoneActor << Zone.Connectivity << Zone.Visibility << Zone.LastRenderTime;
    if (Ar.GetPackageVer() >= 0x57)
        Ar << Zone.unk_74;
    if (Ar.GetPackageVer() >= 0x58)
        Ar << Zone.unk_38;
    if (Ar.GetPackageVer() >= 0x72)
        Ar << Zone.unk_28;
    if (Ar.GetPackageVer() >= 0x74)
        Ar << Zone.unk_48;
    if (Ar.GetPackageVer() >= 0x76)
        Ar << Zone.unk_58;
    return Ar;
}

// FBspSurf::FBspSurf
FBspSurf::FBspSurf()
{
    unk_18 = -1;
    Actor = 0;
    unk_58 = 0;
    PolyFlags = 0;
    unk_74 = 1.f;
    unk_78 = 1.f;
    unk_6c = 0.9f;
    unk_70 = 1000.f;
    for (INT i = 0; i < 5; i++)
        unk_3c[i] = -1;
    unk_50 = 0;
}

// operator<<(FLightMapData)
FArchive &operator<<(FArchive &Ar, FLightMapData &Data)
{
    Ar << Data.Object << Data.Data << Data.unk_c << Data.unk_10;
    Ar << Data.unk_14;
    return Ar;
}

// operator<<(FBspNode)
//
// The projectors are only visited, never saved.
FArchive &operator<<(FArchive &Ar, FBspNode &Node)
{
    Ar << Node.Plane;
    Ar << Node.ZoneMask << Node.NodeFlags << AR_INDEX(Node.iVertPool) << AR_INDEX(Node.iSurf);
    Ar << AR_INDEX(Node.iChild[0]) << AR_INDEX(Node.iChild[1]) << AR_INDEX(Node.iPlane);
    Ar << AR_INDEX(Node.iCollisionBound) << AR_INDEX(Node.iRenderBound);
    Ar << Node.unk_34 << Node.unk_44;
    Ar << Node.iZone[0] << Node.iZone[1] << Node.NumVertices;
    Ar << Node.iLeaf[0] << Node.iLeaf[1];
    Ar << Node.unk_6c << Node.unk_68;
    if (Ar.IsLoading()) {
        Node.NodeFlags &= 0x1f;
        Node.unk_7c = 0;
    }
    if (!Ar.IsLoading() && !Ar.IsSaving())
        Ar << Node.Projectors;
    return Ar;
}

// UModel::Destroy
//
// Lets go of the projectors on the nodes and frees the zones.
void UModel::Destroy()
{
    for (INT i = 0; i < Nodes.Num(); i++) {
        FBspNode &Node = Nodes(i);
        INT Num;
        while ((Num = Node.Projectors.Num()) > 0) {
            UProjectorRenderInfo *Projector = Node.Projectors(Num - 1).Projector;
            if (--Projector->RefCount == 0)
                delete Projector;
            Node.Projectors.Remove(Num - 1);
        }
    }
    if (Zones)
        delete[] Zones;
    NumZones = 0;
    UObject::Destroy();
}

// UModel::Serialize
void UModel::Serialize(FArchive &Ar)
{
    UPrimitive::Serialize(Ar);
    Ar << Vectors << Points << Nodes << Surfs << Verts << unk_114 << NumZones;
    if (Ar.IsLoading()) {
        if (Zones)
            delete[] Zones;
        if (NumZones)
            Zones = new (L"FZoneProperties") FZoneProperties[NumZones];
    }
    for (INT i = 0; i < NumZones; i++)
        Ar << Zones[i];
    Ar << Polys;
    if (Polys && !Ar.IsTrans())
        Ar.Preload(Polys);
    Ar << LightMap << LightMapData;
    Ar << Bounds << LeafHulls << Leaves << *(TArray<UObject *> *)&Lights;
    Ar << RootOutside << unk_10c;
    Ar << VertexStreams;
    if (Ar.GetPackageVer() >= 0x79)
        Ar << IndexBuffers;
}

// UModel::UModel
//
// The model of a brush.
UModel::UModel(ABrush *InOwner, UBOOL InRootOutside)
    : Nodes(this), Verts(this), Vectors(this), Points(this), Surfs(this), RootOutside(InRootOutside)
{
    SetFlags(RF_Transactional);
    if (InOwner) {
        InOwner->Brush = this;
        InOwner->InitPosRotScale();
    }
}
