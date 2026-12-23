// skeletal_animation_linkup_build.cpp -- which bone of one skeletal mesh is which bone of another
// The names of the class and its members are invented.

#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_empty_all.h"
#include "../core/array_clear.h"

// 64-byte bone entry; first field is the bone name.
struct FMeshBone_b6240 {
    INT Name;
    INT unk_4[15];
};

// guess: USkeletalMesh, with its bones at 0x19c.
class UnnamedMesh_b6240 {
public:
    char unk_0[0x19c];
    TArray<FMeshBone_b6240> Bones;
};

// guess: MeshAnimLinkup, with the table at 0xc.
class UnnamedRemap_b6240 {
public:
    char unk_0[0xc];
    TArray<INT> Map;
    INT __cdecl Build(UnnamedMesh_b6240 *Src, UnnamedMesh_b6240 *Dst);
};

INT __cdecl UnnamedRemap_b6240::Build(UnnamedMesh_b6240 *Src, UnnamedMesh_b6240 *Dst)
{
    INT Matched = 0;
    Map.Empty();
    Map.FArray::Add(Src->Bones.Num(), sizeof(INT));
    for (INT i = 0; i < Src->Bones.Num(); i++) {
        Map(i) = -1;
        for (INT j = 0; j < Dst->Bones.Num(); j++) {
            if (Dst->Bones(j).Name == Src->Bones(i).Name) {
                Map(i) = j;
                Matched++;
                break;
            }
        }
    }
    return Matched;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
INT Driver_b6240(UnnamedRemap_b6240 *R, UnnamedMesh_b6240 *A, UnnamedMesh_b6240 *B)
{
    Escape(&GMalloc);
    return R->Build(A, B);
}
