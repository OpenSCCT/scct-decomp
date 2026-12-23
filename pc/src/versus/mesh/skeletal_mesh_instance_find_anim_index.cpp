// skeletal_mesh_instance_find_anim_index.cpp -- the first animation that has a sequence, and the
// extent of the mesh

#include "../math/core_math.h"
#include "../core/containers.h"
#include "skeletal_mesh_records.h"

inline FLOAT Abs(FLOAT A) { return (A >= 0.f) ? A : -A; }
inline FLOAT Max(FLOAT A, FLOAT B) { return (A >= B) ? A : B; }

// Skeletal mesh fields seen through the instance's GetMesh() (vtable slot 0x80).
struct USkeletalMesh_Partial {
    char unk_0[0x4c]; FLOAT Scale4c;
    char unk_50[0x74 - 0x50]; FVector Extent74;
    char unk_80[0xd4 - 0x80]; FLOAT Radius;
    char unk_d8[0x19c - 0xd8]; TArray<FMeshBone> RefSkeleton;
    char unk_1a8[0x2cc - 0x1a8]; TArray<INT> AliasFrom; TArray<INT> AliasTo;
};

class USkeletalMeshInstance {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual USkeletalMesh_Partial *GetMesh();
    INT FindAnimIndex(INT SeqName);
    __forceinline INT MatchAnim(INT SeqName)
    {
        for (INT j = 0; j < GetMesh()->RefSkeleton.Num(); j++)
            if (GetMesh()->RefSkeleton(j).Name == SeqName)
                return j;
        return -1;
    }
    void SetMeshExtent(FVector Extent);
};

// FINDBEGIN
__forceinline INT ResolveAlias(USkeletalMesh_Partial *Mesh, INT SeqName)
{
    for (INT i = 0; i < Mesh->AliasFrom.Num(); i++)
        if (SeqName == Mesh->AliasFrom(i))
            return Mesh->AliasTo(i);
    return SeqName;
}

INT USkeletalMeshInstance::FindAnimIndex(INT SeqName)
{
    USkeletalMesh_Partial *Mesh = GetMesh();
    INT Result = -1;
    if (SeqName) {
        SeqName = ResolveAlias(Mesh, SeqName);
        Result = MatchAnim(SeqName);
    }
    return Result;
}
// FINDEND
void USkeletalMeshInstance::SetMeshExtent(FVector Extent)
{
    USkeletalMesh_Partial *Mesh = GetMesh();
    Mesh->Extent74 = Extent;
    Mesh->Radius = Max(Abs(Mesh->Extent74.X), Max(Abs(Mesh->Extent74.Y), Abs(Mesh->Extent74.Z))) * Mesh->Scale4c * 0.0390625f;
}
