// skeletal_instance_lifetime.cpp -- making and destroying a skeletal mesh instance
#include "skeletal_mesh.h"
#include "../core/array_destroy.h"
#include "../core/array_free.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

template <class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

USkeletalMeshInstance::USkeletalMeshInstance()
{
    unk_164 = 0;
    AimDeltaTime = 0.f;
    CollisionFrame = 0;
    AimMode = 0;
    TrackRate = 8.f;
    RestRate = 8.f;
}

USkeletalMeshInstance::~USkeletalMeshInstance()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the units.
void Escape(void *);

inline void *operator new(unsigned int, void *Mem) { return Mem; }

void Driver_SkeletalInstanceLifetime(USkeletalMeshInstance *Instance, INT Index)
{
    Escape(&GMalloc);
    Escape((void *)&GMath_UnitX);
    Escape((void *)&GMath_Zero);
    new (Instance) USkeletalMeshInstance;
    Instance[0].USkeletalMeshInstance::~USkeletalMeshInstance();
    Instance[1].USkeletalMeshInstance::~USkeletalMeshInstance();
    for (INT i = 0; i < 2; i++) {
        Instance[i].AnimLinkups.Remove(Index, 1);
        Instance[i].AnimLinkups.~TArray();
        Instance[i].Channels.~TArray();
        Instance[i].Scalers.~TArray();
        Instance[i].CachedCoords.~TArray();
    }
}
