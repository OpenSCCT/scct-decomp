// static_mesh_arrays.h -- array storage for static-mesh lighting and geometry
#ifndef VERSUS_STATIC_MESH_STATIC_MESH_ARRAYS_H
#define VERSUS_STATIC_MESH_STATIC_MESH_ARRAYS_H

#include "../core/array_storage.h"
#include "../core/containers.h"
#include "../core/array_destroy.h"

template <class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

class AActor;

struct FStaticMeshLightInfo
{
    AActor *LightActor;             // +0x00
    TArray<BYTE> VisibilityBits;    // +0x04
    UBOOL Applied;                  // +0x10
    ~FStaticMeshLightInfo();
};

#endif
