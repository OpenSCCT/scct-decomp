// versus_mesh_animation_merge_users.cpp -- a caller of the integer array's destructor
// Compiled without link-time code generation: other objects of the original call the destructor
// too, which holds it to the ordinary convention of a member. Not part of a unit.
#include "versus_build.h"
#include "versus_unreal_object.h"

template<class T> class TArray {
public:
    ~TArray();
};

void ReleaseArray(TArray<INT> *Array)
{
    Array->~TArray();
}
