// array_owner_destructors.cpp -- destructors of the engine classes that own arrays
//
// Each destructor is the one its class declares in mesh/mesh_class_members.h or
// level/level_class_members.h: it runs UObject::ConditionalDestroy, then destroys the members
// and the parent class.
#include "../mesh/mesh_class_members.h"
#include "../level/level_class_members.h"
#include "../core/memory_operators.h"

// Destroys one object of each class, so that this object file holds their destructors.
void DestroyArrayOwners(UERainPrimitive *Rain, ULodMeshInstance_c0a830 *LodInstance,
                        ULodMesh_c0a6b0 *LodMesh, USkeletalMeshInstance *Skeletal,
                        ULevelBase_c09238 *Pending, ULevel *Level, ASecurity *Security,
                        APlayerController *Player, UVertexStreamVECTOR *Stream,
                        UObject_c0b7f8 *Object)
{
    Rain->UERainPrimitive::~UERainPrimitive();
    LodInstance->ULodMeshInstance_c0a830::~ULodMeshInstance_c0a830();
    LodMesh->ULodMesh_c0a6b0::~ULodMesh_c0a6b0();
    Skeletal->USkeletalMeshInstance::~USkeletalMeshInstance();
    Pending->ULevelBase_c09238::~ULevelBase_c09238();
    Level->ULevel::~ULevel();
    Security->ASecurity::~ASecurity();
    Player->APlayerController::~APlayerController();
    Stream->UVertexStreamVECTOR::~UVertexStreamVECTOR();
    Object->UObject_c0b7f8::~UObject_c0b7f8();
}
