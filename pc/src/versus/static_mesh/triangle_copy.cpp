// triangle_copy.cpp -- copying an array of static mesh triangles
//
// TArray<FStaticMeshTriangle>'s copy constructor and the triangle's own.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../math/core_math.h"
#include "triangle.h"
#include "../core/containers.h"
#include "../core/array_construct.h"

// operator new
template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

// TArray<T>::TArray
template <class T> TArray<T>::TArray(const TArray &Other) : FArray(Other.ArrayNum, sizeof(T))
{
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new (*this) T(Other(i));
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_CopyTriangles(TArray<FStaticMeshTriangle> *Triangles)
{
    Escape(&GMalloc);
    TArray<FStaticMeshTriangle> First(*Triangles);
    Escape(&First);
}
