// skeletal_instance_destructor.cpp -- the skeletal mesh instance's destructor
//
// Offsets are those of mesh/mesh_class_members.h. Here the array at 0x9c is the last member of
// the vertex stream at 0x7c, as the unwind code destroys it.
#include "../core/member_array_types.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// Hands the skinned vertices of an instance to the renderer (mesh/skeletal_render_types.h). The
// compiler writes its destructor.
class FSkinVertexStream {
public:
    BYTE unk_0[0x20];
    TArray<FElement_20> unk_20;
};

// An element with a destructor of its own at RVA 0xa52a0.
struct FElement_a52a0 {
    ~FElement_a52a0();
    BYTE unk_0[0x18];
};

class USkeletalMeshInstance : public ULodMeshInstance {
public:
    virtual ~USkeletalMeshInstance();

    BYTE unk_78[0x7c - 0x78];
    FSkinVertexStream SmoothVertexStream;
    TArray<FElement_a52a0> AnimLinkups;
    TArray<FElement_30> CachedCoords;
    BYTE unk_c0[0x100 - 0xc0];
    TArray<FElement_90> Channels;
    TArray<FElement_3c> Scalers;
    TArray<FElement_44> BoneAdjustments;
    TArray<FElement_44> BoneDirections;
    BYTE unk_130[0x8];
    TArray<FElement_10> CachedOrientations;
    TArray<FVector> CachedPositions;
    TArray<FName> unk_150;
    BYTE unk_15c[0x178 - 0x15c];
    TArray<FElement_30> unk_178;
    BYTE unk_184[0x360 - 0x184];
    TArray<FVector> unk_360;
};

// USkeletalMeshInstance::~USkeletalMeshInstance
USkeletalMeshInstance::~USkeletalMeshInstance()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Driver_SkeletalMeshInstance(USkeletalMeshInstance *Instance)
{
    Instance[0].USkeletalMeshInstance::~USkeletalMeshInstance();
    Instance[1].USkeletalMeshInstance::~USkeletalMeshInstance();
}
