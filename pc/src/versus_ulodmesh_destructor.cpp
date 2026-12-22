// versus_ulodmesh_destructor.cpp -- the ULodMesh destructor
#include "versus_member_array_types.h"

// ULodMesh::~ULodMesh
ULodMesh::~ULodMesh()
{
    ConditionalDestroy();
}
