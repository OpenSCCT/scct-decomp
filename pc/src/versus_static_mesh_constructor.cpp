// versus_static_mesh_constructor.cpp -- the constructor of the static mesh class
#include "versus_static_mesh_construction.h"

// UStaticMesh::UStaticMesh
UStaticMesh::UStaticMesh()
    : unk_bc(0), unk_18c(0), unk_190(0)
{
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *);
void Driver_StaticMesh(void **Storage)
{
    Escape((void *)&GMath_UnitX);
    Escape((void *)&GMath_Zero);
    new ((EInternal *)Storage[0]) UStaticMesh;
    new ((EInternal *)Storage[1]) UStaticMesh;
}
