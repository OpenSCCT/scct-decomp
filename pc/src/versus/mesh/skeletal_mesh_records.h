// skeletal_mesh_records.h -- the bones, points and sections of a skinned mesh
#ifndef VERSUS_MESH_SKELETAL_MESH_RECORDS_H
#define VERSUS_MESH_SKELETAL_MESH_RECORDS_H

#include "../math/core_math.h"
#include "../core/name.h"

// 0xc bytes
struct FNamedBone {
    FName Name;                             // +0x00
    DWORD Flags;                            // +0x04
    INT   ParentIndex;                      // +0x08

    friend FArchive &operator<<(FArchive &Ar, FNamedBone &Bone);
};

// Where a bone lies in the reference pose: 0x2c bytes
struct FReferenceBonePose {
    FQuat   Orientation;                    // +0x00
    FVector Position;                       // +0x10
    FLOAT   Length;                         // +0x1c
    FLOAT   XSize;                          // +0x20
    FLOAT   YSize;                          // +0x24
    FLOAT   ZSize;                          // +0x28
};

// 0x40 bytes
struct FMeshBone {
    FName              Name;                // +0x00
    DWORD              Flags;               // +0x04
    FReferenceBonePose BonePos;             // +0x08
    INT                ParentIndex;         // +0x34
    INT                NumChildren;         // +0x38
    INT                Depth;               // +0x3c
};

// A face of the raw mesh: 0xc bytes
struct FMeshTriangle {
    _WORD iWedge[3];                        // +0x00
    BYTE  MaterialIndex;                    // +0x06
    BYTE  unk_7;
    DWORD unk_8;

    FMeshTriangle &operator=(const FMeshTriangle &Other)
    {
        MaterialIndex = Other.MaterialIndex;
        unk_7 = Other.unk_7;
        unk_8 = Other.unk_8;
        iWedge[0] = Other.iWedge[0];
        iWedge[1] = Other.iWedge[1];
        iWedge[2] = Other.iWedge[2];
        return *this;
    }
};

// 4 bytes
struct FBoneWeight {
    _WORD Weight;                           // +0x00
    _WORD Bone;                             // +0x02
};

// 0x10 bytes
struct FCollisionPoint {
    INT     Bone;                           // +0x00
    FVector Offset;                         // +0x04
};

// 0x14 bytes. The points are indices into CollisionPoints.
struct FCollisionCapsule {
    INT   StartPoint;                       // +0x00
    INT   EndPoint;                         // +0x04
    INT   Bone;                             // +0x08
    INT   Priority;                         // +0x0c
    FLOAT Radius;                           // +0x10
};

// 0x10 bytes
struct FCollisionSphere {
    INT   Point;                            // +0x00
    INT   Bone;                             // +0x04
    INT   Priority;                         // +0x08
    FLOAT Radius;                           // +0x0c
};

// Three components of ten bits: 4 bytes
struct FPackedNormal {
    DWORD X : 10;
    DWORD Y : 10;
    DWORD Z : 10;

    FPackedNormal() {}
    FPackedNormal(INT InX, INT InY, INT InZ)
    {
        X = InX;
        Y = InY;
        Z = InZ;
    }
};

// A point of the skinning input: 0x10 bytes
struct FSkinPoint {
    FVector       Point;                    // +0x00
    FPackedNormal Normal;                   // +0x0c
};

// 0x14 bytes
struct FSkinSection {
    _WORD MaterialIndex;                    // +0x00
    _WORD unk_2;
    _WORD MinIndex;                         // +0x04
    _WORD MaxIndex;                         // +0x06
    _WORD NumVertices;                      // +0x08
    _WORD unk_a;
    _WORD unk_c;
    _WORD unk_e;
    _WORD FirstFace;                        // +0x10
    _WORD NumFaces;                         // +0x12
};

// A section that hangs on one bone: 0x14 bytes
struct FSkelMeshSection {
    _WORD MaterialIndex;                    // +0x00
    _WORD MinStreamIndex;                   // +0x02
    _WORD MinIndex;                         // +0x04
    _WORD MaxIndex;                         // +0x06
    _WORD unk_8;
    _WORD unk_a;
    _WORD BoneIndex;                        // +0x0c
    _WORD unk_e;
    _WORD unk_10;
    _WORD TotalFaces;                       // +0x12
};

#endif // VERSUS_MESH_SKELETAL_MESH_RECORDS_H
