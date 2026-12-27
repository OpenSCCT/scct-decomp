// static_lod_model.cpp -- FStaticLODModel, one level of detail of a skinned mesh, and its lists
#include "skeletal_mesh.h"
#include "../core/array_clear.h"
#include "../core/array_destroy.h"
#include "../core/array_free.h"
#include "../core/array_remove.h"

FStaticLODModel::FStaticLODModel() {}

FStaticLODModel::~FStaticLODModel() {}

template class TArray<FStaticLODModel>;

// Scaffolding for the link, not part of the units.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }

void Driver_StaticLODModel(FStaticLODModel *Models, TArray<FStaticLODModel> *Array, INT Index)
{
    Escape(&GMalloc);
    new (Models) FStaticLODModel;
    new (Models + 1) FStaticLODModel;
    Models[0].~FStaticLODModel();
    Models[1].~FStaticLODModel();
    Array->Remove(Index, 1);
    Array->Remove(0, Index);
    Array->~TArray();
    Array[1].~TArray();
}
