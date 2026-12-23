// versus_mesh_striper_lists_only.cpp -- chooses whether the mesh striper gives strips or one list

#include "versus_mesh_primitive_group.h"
#include "versus_mesh_striper_settings.h"

// SetMeshListsOnly: read by GenerateMeshStrips. The name is invented.
void SetMeshListsOnly(bool bListsOnly)
{
    GbMeshListsOnly = bListsOnly;
}
