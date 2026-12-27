// struct_linking.h -- structures, states and classes, as their linking lays them out
//
// Offsets and vtable slots come from the retail code at 0x3bf80-0x3d390. Virtual functions are
// numbered where the retail code does not show what they do.
#ifndef VERSUS_OBJECT_STRUCT_LINKING_H
#define VERSUS_OBJECT_STRUCT_LINKING_H

#include "../core/base.h"
#include "field_hash.h"
#include "../core/archive.h"
#include "field_iterator.h"
#include "rep_record.h"
#include "field.h"
#include "../core/containers.h"
#include "../core/array_empty_all.h"
#include "../core/array_shrink_items.h"
#include "../core/array_assign.h"
#include "../core/qword.h"
#include "property_base.h"
#include "ufunction.h"
#include "uclass.h"
#include "uclass_defaults.h"

enum { CPF_Net = 0x20, CPF_Config = 0x4000 };
enum { FUNC_Net = 0x40 };
enum {
    CLASS_Inherit = 0x4f86ec    // the flags a class takes from the one it extends
};

void appMemcpy(void *Dest, const void *Src, INT Count);

// A structure's code; the engine's array without a capacity.
class TScript {
public:
    BYTE &operator()(INT Index) { return Data[Index]; }

protected:
    BYTE *Data;
    INT ArrayNum;
};

inline void *operator new(unsigned int, TArray<FRepRecord> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(FRepRecord));
    return &Array(Index);
}

inline UBOOL UObject::IsA(UClass *Base) const
{
    for (const UClass *Type = Class; Type; Type = Type->GetSuperClass())
        if (Type == Base)
            return 1;
    return 0;
}

template <class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(T::StaticClass()) ? static_cast<T *>(Object) : 0;
}

template <class T, DWORD ClassFlag>
__declspec(noinline) void TFieldIterator<T, ClassFlag>::IterateToNext()
{
    while (Struct) {
        while (Field) {
            if (Field->IsA(T::StaticClass()))
                return;
            Field = Field->Next;
        }
        Struct = Struct->GetInheritanceSuper();
        if (Struct)
            Field = Struct->Children;
    }
}

#endif
