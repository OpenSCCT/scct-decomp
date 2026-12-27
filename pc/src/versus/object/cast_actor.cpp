// cast_actor.cpp -- Cast<AActor> as a function of its own (0xe1b00)
#include "../build.h"
#include "../../unreal_types.h"
#include "object.h"
#include "../actor/actor.h"
#include "uclass.h"


inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->GetSuperClass())
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

// Cast<T>
template <class T> __declspec(noinline) T *Cast(UObject *Src)
{
    return Src && Src->IsA(T::StaticClass()) ? (T *)Src : 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_CastActor(UObject *First, UObject *Second)
{
    Escape(Cast<AActor>(First));
    Escape(Cast<AActor>(Second));
}
