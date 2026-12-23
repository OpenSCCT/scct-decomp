// versus_ulodmesh_destructor.cpp -- the ULodMesh destructor
#include "versus_member_array_types.h"
#include "versus_memory_operators.h"

// ULodMesh::~ULodMesh
ULodMesh::~ULodMesh()
{
    ConditionalDestroy();
}
