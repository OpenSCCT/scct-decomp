// skeletal_mesh_clearing.cpp -- emptying the shapes of a skeletal mesh before they are loaded again
#include "skeletal_views.h"

// USkeletalMesh::EmptyHitShapes: forgets the numbered points, spots and number groups. The name is invented.
void USkeletalMesh::EmptyHitShapes()
{
    unk_2f8.Empty();
    unk_304.Empty();
    unk_310.Empty();
}

// USkeletalMesh::EmptyRagdoll: forgets the boxes, hinges and joints of the ragdoll. The name is invented.
void USkeletalMesh::EmptyRagdoll()
{
    RagdollBoxes.Empty();
    RagdollHinges.Empty();
    RagdollJoints.Empty();
    unk_340.Empty();
    unk_34c.Empty();
}
