// versus_linker_verify.cpp -- resolving the imports of a package against the packages it names
#include "versus_linker_tables.h"

extern TCHAR LinkerEmptyText[];

// ULinker::GetImportFullName: the class of an import, and its path through the package's own
// table.
FString ULinker::GetImportFullName(INT Index)
{
    FString Result;
    for (INT Linker = -Index - 1; Linker != 0; Linker = ImportMap(-Linker - 1).PackageIndex) {
        if (Linker != -Index - 1)
            Result = FString(LinkerEmptyText) + L"." + Result;
        Result = FString(*ImportMap(-Linker - 1).ObjectName) + Result;
    }
    return FString(*ImportMap(Index).ClassName) + L" " + Result;
}

// ULinkerLoad::Verify: resolves every import, and gives the package up when one fails.
void ULinkerLoad::Verify()
{
    if (!Verified) {
        if (UPackage *Package = Cast<UPackage>(LinkerRoot))
            Package->PackageFlags &= ~PKG_BrokenLinks;
        try {
            for (INT i = 0; i < Summary.ImportCount; i++)
                VerifyImport(i);
        } catch (TCHAR *Error) {
            GObjLoaders.RemoveItem(this);
            throw Error;
        }
    }
    Verified = 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Verify(ULinkerLoad *Linker)
{
    Linker->Verify();
    FString Name = Linker->GetImportFullName(0);
    Escape(&Name);
}
