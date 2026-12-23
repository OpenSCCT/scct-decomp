// versus_geometric_index_build.cpp -- rebuilds the search tree of a level's geometric index
#include "versus_geometric_builder.h"

// FGeometricIndex::Build
void FGeometricIndex::Build()
{
    DeleteTree();
    List.Empty();
    RemoveDuplicates();
    INT Bytes = 0;
    INT i;
    for (i = 0; i < Elements.Num(); i++)
        Bytes += sizeof(FGeometricElement);
    FGeometricBuilder Builder(this);
    Builder.Build((INT)(Bytes * 3.0), 100, 2, 0, 0, 0, 100.f, 1.f, 1.f, 1.f);
    if (Root)
        Root->Sort();
    NumberElements();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_GeometricIndexBuild(FGeometricIndex *Indices)
{
    Indices[0].Build();
    Indices[1].Build();
    Escape((void *)&GMath_Zero);
    Escape(&GMalloc);
}
