// Work item 0140: Versus RVA 0x3e170, TFieldIterator<T>::IterateToNext for a
// field class whose static class object sits at 0x10cc97d0 (neutral name: no
// symbol survives for it). LTCG function: the iterator (this) arrives in ESI.
// Same template as 0x1fe20 (item 0124) with a different T.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "field_iterator.h"
#include "field.h"


class UClass;
class UStruct;
class UStruct : public UField
{
public:
    virtual UStruct *GetInheritanceSuper();
UField *Children;       // +0x30
};
class UClass : public UStruct
{
public:
    virtual UStruct *GetInheritanceSuper();
UClass *GetSuperClass() const { return (UClass *)SuperField; }
};
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->GetSuperClass())
        if (TempClass == SomeBase)
            return 1;
    return 0;
}
class UnnamedClass_10cc97d0 : public UField
{
public:
    virtual UStruct *GetInheritanceSuper();
static UClass PrivateStaticClass;   // 0x10cc97d0
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

template <class T, DWORD ClassFlag>
void TFieldIterator<T, ClassFlag>::IterateToNext()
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

// RVA 0x3e170
template class TFieldIterator<UnnamedClass_10cc97d0>;

// ---- Scaffolding for the link, not part of the unit ----
void Escape(void *);
void Driver_3e170(TFieldIterator<UnnamedClass_10cc97d0> *It) { It->IterateToNext(); Escape(It); }
