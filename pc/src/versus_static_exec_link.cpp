// versus_static_exec_link.cpp -- the helpers of the console commands, linked in as context
//
// Link-time code generation chose register conventions for them that show only when it sees their
// bodies. noinline stands for the callers this link does not have. A body that does not rebuild
// retail's own bytes in this link is marked.
#include "versus_static_exec.h"

// StripNumberSuffix: removes a trailing number from a name. Name invented.
INT StripNumberSuffix_11960(TCHAR *Text);

// FAKEMATCH: the original is Parse for an FName, 0x12310. The number helper gets its argument in a
// register there.
// Parse
__declspec(noinline) UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FName &Name)
{
    TCHAR Text[64];
    if (!Parse(Stream, Match, Text, 64))
        return 0;
    StripNumberSuffix_11960(Text);
    Name = FName(Text, FNAME_Add);
    return 1;
}

// UObject::IsA, 0x4bc0
__declspec(noinline) UBOOL UObject::IsA(UClass *Base) const
{
    if (!Base)
        return 1;
    for (UClass *Type = Class; Type; Type = static_cast<UClass *>(Type->SuperField))
        if (Type == Base)
            return 1;
    return 0;
}

// FAKEMATCH: the original is UObject::IsWithin, 0x159d0. This body has its meaning, not its bytes:
// it uses EDX, as retail's callers assume.
// UObject::IsWithin
__declspec(noinline) UBOOL UObject::IsWithin(UObject *Container) const
{
    UObject *It = Outer;
    while (It && It != Container)
        It = It->Outer;
    return It == Container;
}

// FAKEMATCH: the original is UObject::CreatePackage, 0x1a940, with the construction inlined
// UObject::CreatePackage
__declspec(noinline) UObject *UObject::CreatePackage(UObject *InOuter, const TCHAR *PackageName)
{
    TCHAR Name[256];
    ResolveName(InOuter, PackageName, Name, 1, 0);
    UObject *Result = FindObject<UPackage>(InOuter, Name);
    if (!Result) {
        FName NewName(Name, FNAME_Add);
        Result = StaticConstructObject(UPackage::StaticClass(), InOuter, NewName, 1);
    }
    return Result;
}

// FAKEMATCH: the original is UObject::GlobalSetProperty, 0x179d0
// UObject::GlobalSetProperty
__declspec(noinline) void UObject::GlobalSetProperty(const TCHAR *Value, UClass *Type,
    UProperty *Property, INT Offset, UBOOL bImmediate)
{
    if (bImmediate) {
        for (FObjectIterator It; It; ++It) {
            if (!Type || It->GetClass()->IsChildOf(Type)) {
                Property->ImportText(Value, (BYTE *)*It + Offset, 1);
                It->PostEditChange();
            }
        }
    }
    Property->ImportText(Value, &Type->Defaults(Offset), 1);
    ((UObject *)&Type->Defaults(0))->SaveConfig();
}

// FObjectIterator::operator++
__declspec(noinline) FObjectIterator &FObjectIterator::operator++()
{
    while (++Index < Objects->Num() && !(*Objects)(Index))
        ;
    return *this;
}

// appStricmp
inline INT appStricmp(const TCHAR *A, const TCHAR *B)
{
    return _wcsicmp(A, B);
}

// Walks the fields of one kind through a structure and the structures it extends.
template <class T> class TFieldIterator {
public:
    TFieldIterator(UStruct *InStruct)
        : Struct(InStruct), Field(InStruct ? InStruct->Children : 0)
    {
        IterateToNext();
    }
    operator UBOOL() { return Field != 0; }
    void operator++()
    {
        Field = Field->Next;
        IterateToNext();
    }
    T *operator*() { return static_cast<T *>(Field); }
    T *operator->() { return static_cast<T *>(Field); }

protected:
    __declspec(noinline) void IterateToNext()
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

    UStruct *Struct;
    UField *Field;
};

// FindObjectProperty, 0x1fc60
__declspec(noinline) UProperty *FindObjectProperty(UStruct *Struct, const TCHAR *Name)
{
    for (TFieldIterator<UProperty> It(Struct); It; ++It)
        if (appStricmp(It->GetName(), Name) == 0)
            return *It;
    return 0;
}

// FObjectSizeArchive::FObjectSizeArchive
__declspec(noinline) FObjectSizeArchive::FObjectSizeArchive(UObject *Object) : Num(0), Max(0)
{
    Object->Serialize(*this);
}

// FReferenceCountArchive::FReferenceCountArchive
__declspec(noinline) FReferenceCountArchive::FReferenceCountArchive(UObject *InTarget,
    UObject *Source)
    : Target(InTarget), Count(0)
{
    Source->Serialize(*this);
}

// FDependencyArchive::FDependencyArchive
__declspec(noinline) FDependencyArchive::FDependencyArchive(FOutputDevice &InOutput,
    UObject *InPackage, UObject *InSource, TArray<UObject *> &InExcluded)
    : unk_40(0), Output(InOutput), Package(InPackage), Source(InSource), Excluded(InExcluded)
{
    Source->Serialize(*this);
}

template <class T> __declspec(noinline) INT TArray<T>::AddItem(const T &Item)
{
    INT Index = FArray::Add(1, sizeof(T));
    (*this)(Index) = Item;
    return Index;
}

template <class T> __declspec(noinline) TArray<T>::~TArray()
{
    Remove(0, ArrayNum, sizeof(T));
}

template class TArray<UObject *>;
template class TArray<FObjectUsage>;
template class TArray<FClassUsage>;
