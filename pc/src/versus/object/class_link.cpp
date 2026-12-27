// class_link.cpp -- lists a class's replicated properties and functions

#include "struct_linking.h"
#include "../core/array_shrink.h"

extern "C" __declspec(dllimport) void __cdecl qsort(void *Base, unsigned int Count,
    unsigned int Size, int(__cdecl *Compare)(const void *A, const void *B));

// The records are copied as one block.
template <> inline TArray<FRepRecord> &TArray<FRepRecord>::operator=(const TArray<FRepRecord> &Other)
{
    if (this != &Other) {
        FArray::Empty(sizeof(FRepRecord), Other.Num());
        appMemcpy(Data, Other.Data, Other.Num() * sizeof(FRepRecord));
        ArrayNum = Other.ArrayNum;
    }
    return *this;
}

int __cdecl CompareNetFields(const void *A, const void *B);     // name invented; at 0x3cfe0

// UClass::Link
void UClass::Link(FArchive &Ar, UBOOL bLinkProperties)
{
    UState::Link(Ar, bLinkProperties);

    NetFields.Empty();
    ClassReps = SuperField ? GetSuperClass()->ClassReps : TArray<FRepRecord>();
    for (TFieldIterator<UField> It(this); It && It->GetOwnerClass() == this; ++It) {
        if (UProperty *Property = Cast<UProperty>(*It)) {
            if (Property->PropertyFlags & CPF_Net) {
                NetFields(NetFields.Add()) = Property;
                if (Property->GetOuter() == this) {
                    Property->RepIndex = ClassReps.Num();
                    for (INT i = 0; i < Property->ArrayDim; i++)
                        new(ClassReps) FRepRecord(Property, i);
                }
            }
        } else if (UFunction *Function = Cast<UFunction>(*It)) {
            if ((Function->FunctionFlags & FUNC_Net) && !Function->GetSuperFunction())
                NetFields(NetFields.Add()) = Function;
        }
    }
    if (NetFields.Num() > 0) {
        NetFields.Shrink();
        qsort(&NetFields(0), NetFields.Num(), sizeof(UField *), CompareNetFields);
    }
}

// Scaffolding for the link, not part of the unit.
void *operator new(unsigned int);
void Escape(void *);
void Driver_ClassLink()
{
    Escape(&GMalloc);
    Escape(::new UClass);
}
