// skeletal_shutdown.cpp -- what a skeletal mesh and its instances give back when they end
#include "skeletal_views.h"

// The shapes of the face of a mesh. The names of the structure and its functions are invented.
struct FMorpher {
    ~FMorpher();                                         // 0x1cd3a0
    INT Find(INT Index, FLOAT Time);                        // 0x1ccef0
    INT GetSize();                                          // 0x1cd140
    void operator delete(void *Object) { GMalloc->Free(Object); }
};

// The pose that the library HumanIK works on. The name is invented.
struct FSkeletonPose {
    ~FSkeletonPose();                                       // 0x1cd470
    void operator delete(void *Object) { GMalloc->Free(Object); }
};

// Holds the characters of the library HumanIK. The names are invented.
struct FHumanIKManager {
    void ReleaseState(FHumanIKScene *State);                // 0x1ce020
    void ReleaseCharacter(FHumanIKCharacter *Character);    // 0x1cdfd0
};
FHumanIKManager *GetHumanIKManager();                       // 0x1cde60

// USkeletalMeshInstance::Destroy
void USkeletalMeshInstance::Destroy()
{
    UObject::Destroy();
    if (Pose) {
        delete Pose;
        Pose = 0;
    }
    if (CharacterState) {
        GetHumanIKManager()->ReleaseState(CharacterState);
        CharacterState = 0;
    }
    if (Character) {
        GetHumanIKManager()->ReleaseCharacter(Character);
        Character = 0;
    }
}

// USkeletalMesh::Destroy
void USkeletalMesh::Destroy()
{
    UObject::Destroy();
    if (Morpher) {
        delete Morpher;
        Morpher = 0;
    }
}

// USkeletalMesh::FindMorph: asks the shapes of the face of the mesh, if it has any. The name is invented.
INT USkeletalMesh::FindMorph(INT Index, FLOAT Time)
{
    if (!Morpher)
        return 0;
    return Morpher->Find(Index, Time);
}

// USkeletalMesh::GetMorphSize: what the shapes of the face of the mesh take, 0 without any. The name is invented.
INT USkeletalMesh::GetMorphSize()
{
    if (!Morpher)
        return 0;
    return Morpher->GetSize();
}
