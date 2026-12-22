// versus_lod_model_influence_order.cpp -- the sort order of a detail level's bone influences (Versus)
#include "versus_lod_model_streams.h"

// CompareInfluences (invented name): orders influences by point, the heaviest first, then by bone.
int __cdecl CompareInfluences(const FVertexInfluence *A, const FVertexInfluence *B)
{
    if (A->PointIndex > B->PointIndex)
        return 1;
    else if (A->PointIndex < B->PointIndex)
        return -1;
    else if (A->Weight < B->Weight)
        return 1;
    else if (A->Weight > B->Weight)
        return -1;
    else if (A->BoneIndex > B->BoneIndex)
        return 1;
    else if (A->BoneIndex < B->BoneIndex)
        return -1;
    else
        return 0;
}
