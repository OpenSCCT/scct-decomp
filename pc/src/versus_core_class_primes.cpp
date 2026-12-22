// versus_core_class_primes.cpp -- the class numbers that let one division answer "is a"
//
// Every class below a root class gets a number from a table, and the product of the numbers on its
// super-class chain. The names in this file are invented.
#include "versus_class_primes.h"

extern "C" __declspec(dllimport) void __cdecl qsort(
    void *Base, unsigned int Count, unsigned int Size,
    int(__cdecl *Compare)(const void *, const void *));

int __cdecl CompareClassUse(const void *A, const void *B);  // RVA 0x3b8b0

extern const short ClassPrimeTable[];

// FClassObjectIterator::operator++, as the constructor calls it
__declspec(noinline) FClassObjectIterator &FClassObjectIterator::First()
{
    while (++Index < Array->Num()
           && (!(*Array)(Index) || !(*Array)(Index)->IsA(&UClass::PrivateStaticClass)))
        ;
    return *this;
}

// UClass::AssignPrime
__declspec(noinline) void UClass::AssignPrime()
{
    if (!GClassPrimeCursor)
        return;
    if (!IsChildOf(GClassPrimeRoot)) {
        PrimeProduct = 0;
        Prime = 0;
        return;
    }
    if (!Prime)
        Prime = *GClassPrimeCursor++;
    PrimeProduct = 1;
    for (UClass *Super = GetSuperClass(); Super != GClassPrimeRoot->GetSuperClass();
         Super = Super->GetSuperClass())
        PrimeProduct *= Super->Prime;
}

// UClass::AssignAllPrimes: the classes with the most subclasses get the smallest numbers
void UClass::AssignAllPrimes()
{
    TArray<UClass *> Classes;
    for (FClassObjectIterator It; It; ++It) {
        UClass *Class = *It;
        if (Class->IsChildOf(GClassPrimeRoot))
            Classes.AddItem(Class);
        Class->Prime = 0;
        Class->PrimeProduct = 0;
    }

    INT i;
    UClass *RootSuper = GClassPrimeRoot->GetSuperClass();
    for (i = 0; i < Classes.Num(); i++)
        for (UClass *Super = Classes(i)->GetSuperClass();
             Super != RootSuper; Super = Super->GetSuperClass())
            Super->PrimeProduct++;
    qsort(&Classes(0), Classes.Num(), sizeof(UClass *), CompareClassUse);

    GClassPrimeCursor = ClassPrimeTable;
    for (i = 0; i < Classes.Num(); i++) {
        UClass *Class = Classes(i);
        Class->Prime = *GClassPrimeCursor++;
    }
    for (i = 0; i < Classes.Num(); i++)
        Classes(i)->AssignPrime();
}

// Scaffolding for the link, not part of the unit.
void Driver_AssignAllPrimes() { UClass::AssignAllPrimes(); }
