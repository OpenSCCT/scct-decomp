// skeletal_mesh_members.cpp -- how a skeletal mesh and the sections of its skin are made and destroyed
#include "skeletal_views.h"
#include "../core/app_memory.h"
#include "../math/app_math.h"

// ULodMesh::ULodMesh
ULodMesh::ULodMesh() {}

// USkeletalMesh::USkeletalMesh
USkeletalMesh::USkeletalMesh()
{
    appMemset(&PelvisBone, INDEX_NONE, (BYTE *)&unk_2f8 - (BYTE *)&PelvisBone);
    Morpher = 0;
    Animation = 0;
    unk_1e8 = 0;
    unk_3d4 = appRand();
    unk_3d8 = appRand();
    unk_3dc = 1;
}

// USkeletalMesh::~USkeletalMesh
USkeletalMesh::~USkeletalMesh()
{
    ConditionalDestroy();
}

// FSkinSection::FSkinSection
FSkinSection::FSkinSection()
    : LodMaterial(0), unk_2(0), unk_4(0), unk_6(0), unk_8(0), unk_a(0), unk_c(0), unk_e(0), unk_10(0), unk_12(0), unk_14(0)
{
}

// FSkinLevel::FSkinLevel
FSkinLevel::FSkinLevel() {}
