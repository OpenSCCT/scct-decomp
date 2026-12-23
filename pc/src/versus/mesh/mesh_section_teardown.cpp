// mesh_section_teardown.cpp -- the destructor of a section of a mesh
// The section destroys its list of records and its list of word indices. The index list has a
// destructor of its own, so it is a member object. The names of the structures are invented.

#include "../core/member_array_types.h"

// A record of a mesh's sections. It has a destructor; its members are not needed here.
struct FMeshRecord_5c {
    ~FMeshRecord_5c();
    BYTE unk_0[0x5c];
};

// A list of word indices.
struct FMeshIndexList {
    BYTE unk_0[0x4];
    TArray<_WORD> Indices;
    BYTE unk_10[0x4];
};

struct FMeshSection_2c {
    BYTE unk_0[0x4];
    FMeshIndexList unk_4;
    BYTE unk_18[0x8];
    TArray<FMeshRecord_5c> unk_20;
};

// Scaffolding for the link, not part of the unit.
void Driver_MeshSections(FMeshSection_2c *Sections)
{
    delete[] Sections;
}
