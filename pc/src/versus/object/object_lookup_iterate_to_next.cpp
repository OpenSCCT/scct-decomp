// Work item 0233: Versus RVA 0x57660-0x576e1. Both are LTCG functions with
// link-time register conventions. Built with try_ltcg.py --flags "/O2 /Ob1 /Gy".
//   0x57660 TArray<UObject*>::FindItem (this in EDX, Item in ESI, Index in EAX).
//   0x57690 TFieldIterator<T>::IterateToNext (this in ESI), where T's static
//           class object is at 0x10cc9c30. The class is not identified, so the
//           neutral name UUnnamedField_9c30 is used.
#include "../build.h"
#include "../../unreal_types.h"
#include "field_iterator.h"
#include "field.h"


class FArray
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template<class T> class TArray : public FArray
{
public:
    const T &operator()(INT i) const { return ((T *)Data)[i]; }
    UBOOL FindItem(const T &Item, INT &Index) const;
};

template<class T> UBOOL TArray<T>::FindItem(const T &Item, INT &Index) const
{
    for (Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            return 1;
    return 0;
}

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

// Neutral name: field class whose PrivateStaticClass is at 0x10cc9c30.
class UUnnamedField_9c30 : public UField
{
public:
    virtual UStruct *GetInheritanceSuper();
static UClass PrivateStaticClass;   // 0x10cc9c30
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

// RVA 0x57660
template UBOOL TArray<UObject *>::FindItem(UObject *const &, INT &) const;
// RVA 0x57690
template void TFieldIterator<UUnnamedField_9c30>::IterateToNext();

// Scaffolding for the link, not part of the unit.
UBOOL Driver_57660(const TArray<UObject *> *A, UObject *const *O, INT *I, UObject *const *P, INT *J)
{
    // Retail calls FindItem from several places, which keeps it out of line.
    return A->FindItem(*O, *I) + A->FindItem(*P, *J) + A->FindItem(*O, *J);
}
void Driver_57690(TFieldIterator<UUnnamedField_9c30> *It) { It->IterateToNext(); }
