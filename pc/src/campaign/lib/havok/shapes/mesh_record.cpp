// mesh_record.cpp -- the construction record of a mesh of triangles
#include "../cinfo_functions.h"
#include "simple_mesh_shape.h"

// The function that makes a record at a place given. Keeping its address makes the compiler give it out. This function
// is not part of the image.
void (*hkKeepMeshInit())(void*)
{
    return &hkCinfoFunctionsOf<hkSimpleMeshShape>::initCinfoFunc;
}

#pragma inline_depth(0)
// Makes the compiler give out the constructor. This function is not part of the image.
void hkKeepMeshRecord(hkSimpleMeshShape::Cinfo* cinfo)
{
    new (cinfo) hkSimpleMeshShape::Cinfo;
}
#pragma inline_depth()
