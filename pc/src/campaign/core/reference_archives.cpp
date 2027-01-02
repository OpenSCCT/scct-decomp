// reference_archives.cpp -- listing and counting what an object refers to
#include "../object/object.h"
#include "containers.h"
#include "output_device.h"

// Prints what an object refers to outside of its package. The name is taken over from Versus, where it is invented.
class FDependencyArchive : public FArchive {
public:
    FDependencyArchive(FOutputDevice &InOutput, UObject *InPackage, UObject *InSource, TArray<UObject *> &InExcluded);
    virtual FArchive &operator<<(UObject *&Object);

    UBOOL              bListed;
    FOutputDevice     &Output;
    UObject           *Package;
    UObject           *Source;
    TArray<UObject *> &Excluded;
};

// Counts how often an object refers to another. The name is taken over from Versus, where it is invented.
class FReferenceCountArchive : public FArchive {
public:
    FReferenceCountArchive(UObject *InTarget, UObject *Source);
    virtual FArchive &operator<<(UObject *&Object);

    UObject *Target;
    INT      Count;
};

// FDependencyArchive::FDependencyArchive (0x3ccf00): starts with a walk over the references of the object
FDependencyArchive::FDependencyArchive(FOutputDevice &InOutput, UObject *InPackage, UObject *InSource,
                                       TArray<UObject *> &InExcluded)
    : bListed(0), Output(InOutput), Package(InPackage), Source(InSource), Excluded(InExcluded)
{
    Source->Serialize(*this);
}

// FDependencyArchive::operator<< (0x3ce310): prints an object that lies in none of the packages left out
FArchive &FDependencyArchive::operator<<(UObject *&Object)
{
    if (Object && Object->GetOuter() != Package) {
        INT i;
        for (i = 0; i < Excluded.Num(); i++)
            if (Excluded(i) == Object->GetOuter())
                break;
        if (i == Excluded.Num()) {
            if (!bListed)
                Output.Logf(L"   %s references:", Object->GetFullName());
            Output.Logf(L"      %s", Object->GetFullName());
            bListed = 1;
        }
    }
    return *this;
}

// FReferenceCountArchive::FReferenceCountArchive (0x3ccf40): counts the references of Source to InTarget
FReferenceCountArchive::FReferenceCountArchive(UObject *InTarget, UObject *Source) : Target(InTarget), Count(0)
{
    Source->Serialize(*this);
}

// FReferenceCountArchive::operator<< (0x3ccf80): counts one reference
FArchive &FReferenceCountArchive::operator<<(UObject *&Object)
{
    if (Object == Target)
        Count++;
    return *this;
}
