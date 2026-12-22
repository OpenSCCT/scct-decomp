// versus_static_mesh_serialize.cpp -- a static mesh's package data, in every format it has had
#include "versus_static_mesh_archive_types.h"

// UStaticMesh::Serialize (0xcb390)
void UStaticMesh::Serialize(FArchive &Ar)
{
    if (Ar.Ver() < 0x55)
        UObject::Serialize(Ar);
    else
        UPrimitive::Serialize(Ar);

    if (Ar.Ver() < 0x5c)
        Ar << LegacyVertexBuffer << LegacyIndexBuffer;
    Ar << Sections;
    if (Ar.Ver() < 0xac)
        Ar << BoundingBox;
    if (Ar.Ver() < 0x4a) {
        UObject *Unused = 0;
        Ar << Unused;
    }
    if (Ar.Ver() < 0x5c) {
        TArray<FStaticMeshLightInfo> OldLights;
        FCoords OldCoords;
        Ar << OldLights << OldCoords;
    }
    if (Ar.Ver() >= 0x4a && Ar.Ver() < 0x5c) {
        INT Unused;
        Ar << Unused;
    }

    if (Ar.Ver() >= 0x70) {
        if ((Ar.Ver() < 0x9d || Ar.Ver() == 0x9e) && Ar.IsLoading())
            GLegacyNodeBoxes.ArrayNum = 0;
        Ar << VertexStream;
        Ar << ColorStream << AlphaStream;
        Ar << UVStreams << IndexBuffer;
        // FAKEMATCH: the original is an unidentified form of this block that lowers its weight for
        // the inliner. Retail calls this constructor and expands the one in the second block below.
        if (1) {
            FRawIndexBuffer OldWireframeBuffer;
            Ar << OldWireframeBuffer;
        }
        if (Ar.Ver() < 0xa9) {
            UObject *Unused = 0;
            Ar << Unused;
        }
        if (Ar.Ver() < 0xa6) {
            TArray<FLegacyCollisionTriangle> OldTriangles;
            Ar << OldTriangles;
            if (OldTriangles.Num()) {
                CollisionPlanes.Empty();
                CollisionPlanes.Add(OldTriangles.Num());
                CollisionTriangles.Empty();
                CollisionTriangles.Add(OldTriangles.Num());
                for (INT i = 0; i < OldTriangles.Num(); i++) {
                    CollisionPlanes(i) = FPlane(OldTriangles(i).Plane);
                    CollisionTriangles(i) =
                            FStaticMeshCollisionTriangle(OldTriangles(i));
                }
            }
        } else {
            Ar << CollisionPlanes;
            Ar << CollisionTriangles;
        }
        Ar << CollisionNodes;
        if ((Ar.Ver() < 0x9d || Ar.Ver() == 0x9e) && Ar.IsLoading()) {
            if (CollisionNodes.Num())
                QuantizeCollisionTree(this, 0, 0, GLegacyNodeBoxes, BoundingBox);
            GLegacyNodeBoxes.ArrayNum = 0;
        }

        if (Ar.Ver() >= 0x77) {
            Ar << SimpleVertexStream;
            if (Ar.Ver() < 0xa6) {
                TArray<FLegacyCollisionTriangle> OldTriangles;
                Ar << OldTriangles;
                if (OldTriangles.Num()) {
                    SimpleCollisionPlanes.Empty();
                    SimpleCollisionPlanes.Add(OldTriangles.Num());
                    SimpleCollisionTriangles.Empty();
                    SimpleCollisionTriangles.Add(OldTriangles.Num());
                    for (INT i = 0; i < OldTriangles.Num(); i++) {
                        SimpleCollisionPlanes(i) = FPlane(OldTriangles(i).Plane);
                        SimpleCollisionTriangles(i) =
                            FStaticMeshCollisionTriangle(OldTriangles(i));
                    }
                }
            } else {
                Ar << SimpleCollisionPlanes;
                Ar << SimpleCollisionTriangles;
            }
            Ar << SimpleCollisionNodes;
            Ar << SimpleRawTriangles;
            {
                FRawIndexBuffer OldWireframeBuffer;
                Ar << OldWireframeBuffer;
            }
            if ((Ar.Ver() < 0x9d || Ar.Ver() == 0x9e) && Ar.IsLoading()) {
                if (SimpleCollisionNodes.Num())
                    QuantizeCollisionTree(this, 0, 1, GLegacyNodeBoxes, BoundingBox);
                GLegacyNodeBoxes.ArrayNum = 0;
            }

            // A mesh with a simple collision hull does not need the tree of its own triangles.
            if (SimpleCollisionTriangles.Num() > 0) {
                CollisionPlanes.Empty();
                CollisionTriangles.Empty();
                CollisionNodes.Empty();

                INT MaterialIndex;
                for (MaterialIndex = 0; MaterialIndex < Materials.Num(); MaterialIndex++)
                    if (Materials(MaterialIndex).EnableCollision)
                        break;
                if (MaterialIndex < Materials.Num())
                    for (INT i = 0; i < SimpleCollisionTriangles.Num(); i++)
                        SimpleCollisionTriangles(i).MaterialIndex = MaterialIndex;
            }
        }
        if (Ar.Ver() < 0x72) {
            Ar << UseSimpleLineCollision;
            Ar << UseSimpleBoxCollision;
            Ar << UseVertexColor;
        }
    }

    if (Ar.Ver() >= 0x4d && Ar.Ver() < 0x5c)
        Ar << unk_188;
    if (Ar.Ver() >= 0x4f) {
        if (Ar.Ver() < 0x61) {
            TArray<FStaticMeshTriangle> OldTriangles = RawTriangles;
            Ar << OldTriangles;
            if (Ar.IsLoading())
                RawTriangles.TArray<FStaticMeshTriangle>::operator=(OldTriangles);
        } else {
            UBOOL bSavedLazyLoad = GLazyLoad;
            GLazyLoad = 1;
            Ar << RawTriangles;
            GLazyLoad = bSavedLazyLoad;
        }
    }

    if (Ar.Ver() < 0x51) {
        InternalVersion = -1;
    } else if (Ar.IsLoading()) {
        Ar << InternalVersion;
    } else if (Ar.IsSaving()) {
        InternalVersion = 8;
        Ar << InternalVersion;
    }
    if (Ar.Ver() >= 0x64 && Ar.Ver() < 0x9a) {
        UObject *Unused;
        Ar << Unused;
    }
    if (Ar.Ver() >= 0x78) {
        INT Unused;
        Ar << Unused;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_StaticMeshSerialize(UStaticMesh *Mesh, FArchive &Ar)
{
    Escape(&GMalloc);
    Escape(&GLazyLoad);
    Escape(&GUglyHackFlags);
    Escape(&GLegacyNodeBoxes);
    Mesh->UStaticMesh::Serialize(Ar);
    Mesh->UStaticMesh::Serialize(Ar);
}
