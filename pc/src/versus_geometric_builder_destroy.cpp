// versus_geometric_builder_destroy.cpp -- taking down the builder's working tree
#include "versus_geometric_builder.h"

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_DestroyBuilder(FGeometricIndex *Indices, FGeometricBuildNode **Nodes)
{
    FGeometricBuilder First(&Indices[0]);
    FGeometricBuilder Second(&Indices[1]);
    Escape(&First);
    Escape(&Second);
    delete Nodes[0];
    delete Nodes[1];
    Nodes[2]->FGeometricBuildNode::~FGeometricBuildNode();
    Escape((void *)&GMath_Zero);
    Escape(&GMalloc);
}
