// versus_skeletal_attachment_location.cpp -- places an attached actor on a bone of its parent
//
// The attachment bone is a tag of the skeletal mesh, which has its own bone and offset, or a bone
// of the reference skeleton. The function name is inferred from what it does.
#include "versus_coords_transform.h"
#include "versus_core_names.h"

template <class T> class TArray {
public:
    T &operator()(INT i) { return Data[i]; }
    INT Num() const { return ArrayNum; }

    T *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class AActor;
class UMeshInstance;

// FAKEMATCH: the original is one class with both methods. It is split, and RemoveActor is
// __stdcall, to give each call the convention the link gives it.
class FCollisionOctreeA {
public:
    void AddActor(AActor *Actor);                           // 0x1198a0
};

class FCollisionOctree {
public:
    // FAKEMATCH: the original is an ordinary member function; the link passes its
    // object on the stack, which __stdcall imitates here.
    void __stdcall RemoveActor(AActor *Actor);              // 0x119a20
};

class ULevel {
public:
    BYTE unk_0[0x3a48];
    FCollisionOctree *Hash;                                 // 0x3a48
};

class USkeletalMeshInstance {
public:
    BYTE unk_0[0xb4];
    TArray<FCoords> CachedCoords;                           // 0xb4
    FCoords MeshCoords;                                     // 0xc0
};

class AActor {
public:
    BYTE unk_0[0x80];
    FVector Location;                                       // 0x80
    BYTE unk_8c[0xa4 - 0x8c];
    FVector RelativeLocation;                               // 0xa4
    BYTE unk_b0[0xe0 - 0xb0];
    FRotator Rotation;                                      // 0xe0
    FRotator RelativeRotation;                              // 0xec
    BYTE unk_f8[0x1a4 - 0xf8];
    ULevel *XLevel;                                         // 0x1a4
    BYTE unk_1a8[0x1d4 - 0x1a8];
    USkeletalMeshInstance *MeshInstance;                    // 0x1d4
    BYTE unk_1d8[0x2b8 - 0x1d8];
    FName AttachmentBone;                                   // 0x2b8
    BYTE unk_2bc[0x2f0 - 0x2bc];
    DWORD unk_2f0_0 : 12;                                   // 0x2f0
    DWORD bCollideActors : 1;
};

struct FMeshBone {                                          // 0x40 bytes
    FName Name;
    BYTE unk_4[0x3c];
};

class UMesh {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);    // 0xdf4e0
};

class USkeletalMesh : public UMesh {
public:
    INT FindTag(const FName &Tag)
    {
        for (INT i = 0; i < TagAliases.Num(); i++)
            if (TagAliases(i) == Tag)
                return i;
        return -1;
    }
    INT MatchRefBone(const FName &Bone)
    {
        for (INT i = 0; i < RefSkeleton.Num(); i++)
            if (Bone == RefSkeleton(i).Name)
                return i;
        return -1;
    }
    UBOOL SetAttachmentLocation(AActor *Parent, AActor *Child);

    BYTE unk_0[0x19c];
    TArray<FMeshBone> RefSkeleton;                          // 0x19c
    BYTE unk_1a8[0x2cc - 0x1a8];
    TArray<FName> TagAliases;                               // 0x2cc
    TArray<FName> TagNames;                                 // 0x2d8
    TArray<FCoords> TagCoords;                              // 0x2e4
};

// USkeletalMesh::SetAttachmentLocation (0xc0410): moves Child to the attachment bone of Parent.
UBOOL USkeletalMesh::SetAttachmentLocation(AActor *Parent, AActor *Child)
{
    FCoords BoneCoords, TagOffset;
    INT Tag = FindTag(Child->AttachmentBone);
    if (Tag != -1) {
        FName BoneName = TagNames(Tag);
        INT Bone = MatchRefBone(BoneName);
        if (Bone > -1) {
            MeshGetInstance(Parent);
            if (Parent->MeshInstance->CachedCoords.Num() > Bone) {
                BoneCoords = Parent->MeshInstance->CachedCoords(Bone);
                TagOffset = TagCoords(Tag);
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        INT Bone = MatchRefBone(Child->AttachmentBone);
        if (Bone > -1) {
            MeshGetInstance(Parent);
            if (Parent->MeshInstance->CachedCoords.Num() > Bone) {
                BoneCoords = Parent->MeshInstance->CachedCoords(Bone);
                TagOffset = GMath.UnitCoords;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    }
    USkeletalMeshInstance *Mesh = Parent->MeshInstance;
    FCoords Coords = TagOffset.ApplyPivot(BoneCoords);
    FVector Position = Child->RelativeLocation.TransformVectorBy(Coords);
    FCoords RelativeCoords = GMath.UnitCoords / Child->RelativeRotation;
    if (Child->bCollideActors && Child->XLevel->Hash)
        Child->XLevel->Hash->RemoveActor(Child);
    // FAKEMATCH: the original is most likely one vector addition, Coords.Origin += Position. That
    // form loads the two X components in the other order (0xc0655).
    FVector &Origin = Coords.Origin;
    Origin.X = Position.X + Origin.X;
    Origin.Y = Position.Y + Origin.Y;
    Origin.Z = Position.Z + Origin.Z;
    FVector NewLocation = (Coords * Mesh->MeshCoords).Origin;
    Child->Location = NewLocation;
    Coords *= RelativeCoords;
    FCoords Turned = Coords.Transpose() * Mesh->MeshCoords;
    Child->Rotation = Turned.OrthoRotation();
    if (Child->bCollideActors && Child->XLevel->Hash)
        ((FCollisionOctreeA *)Child->XLevel->Hash)->AddActor(Child);
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_SetAttachmentLocation(USkeletalMesh *Mesh, AActor *Parent, AActor *Child)
{
    Mesh->SetAttachmentLocation(Parent, Child);
}
