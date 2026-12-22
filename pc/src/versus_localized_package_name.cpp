// versus_localized_package_name.cpp -- the file name a package goes by

#include "versus_core_objects.h"

// The renamed packages: pairs of package name and file name, ended by NAME_None.
struct FPackageFileName {
    INT Package;
    const TCHAR *Filename;
};
extern FPackageFileName GPackageFileNames[];

// GetLocalizedPackageName
const TCHAR *GetLocalizedPackageName(FName Package)
{
    FPackageFileName *Entry = GPackageFileNames;
    for (INT i = 0; Entry->Package; Entry = &GPackageFileNames[++i])
        if (Entry->Package == Package.GetIndex())
            return Entry->Filename;
    return *Package;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *);
void Driver_GetLocalizedPackageName(FName A, UObject *B)
{
    const TCHAR *(*Get)(FName) = &GetLocalizedPackageName;
    Escape((const void *)Get);
    Escape(GetLocalizedPackageName(A));
    Escape(GetLocalizedPackageName(B->GetFName()));
}
