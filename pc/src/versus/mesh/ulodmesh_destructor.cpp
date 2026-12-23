// ulodmesh_destructor.cpp -- the ULodMesh destructor
#include "../core/member_array_types.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// ULodMesh::~ULodMesh
ULodMesh::~ULodMesh()
{
    ConditionalDestroy();
}
