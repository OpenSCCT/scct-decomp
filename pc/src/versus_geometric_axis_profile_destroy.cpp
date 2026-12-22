// versus_geometric_axis_profile_destroy.cpp -- frees the places a split could go
#include "versus_geometric_builder.h"

// FAxisProfile::~FAxisProfile
FAxisProfile::~FAxisProfile()
{
    Points.DeleteAll();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_DestroyProfiles(FAxisProfile **Profiles, FGeometricBuildNode **Nodes)
{
    delete Profiles[0];
    delete Profiles[1];
    Profiles[2]->FAxisProfile::~FAxisProfile();
    Profiles[3]->FAxisProfile::~FAxisProfile();
    delete Nodes[0]->Elements;
    delete Nodes[1]->Elements;
    Nodes[2]->Elements->~TArray<FGeometricElement *>();
    Escape(&GMalloc);
}
