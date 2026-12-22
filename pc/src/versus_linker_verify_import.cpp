// versus_linker_verify_import.cpp -- finding the linker and the export one import refers to
#include "versus_linker_tables.h"

UBOOL IsSameOrDerivedClassName(FName ChildName, FName ParentName);

// Cast<UPackage>, 0x1fd20: VerifyImport calls it, where Verify expands it.
// FAKEMATCH: the original is the plain Cast template, which the link left out of line by itself.
template<> __declspec(noinline) inline UPackage *Cast<UPackage>(UObject *Src)
{
    if (Src)
        for (UClass *TempClass = Src->GetClass(); TempClass; TempClass = TempClass->GetSuperClass())
            if (TempClass == UPackage::StaticClass())
                return (UPackage *)Src;
    return 0;
}

// ULinkerLoad::VerifyImport: finds the linker and the export that an import refers to.
void ULinkerLoad::VerifyImport(INT Index)
{
    FObjectImport &Import = ImportMap(Index);
    if ((Import.SourceLinker && Import.SourceIndex != -1) || Import.ClassPackage == NAME_None
        || Import.ClassName == NAME_None || Import.ObjectName == NAME_None)
        return;
    UObject *Package = 0;
    if (Import.PackageIndex == 0) {
        UObject *TopPackage = CreatePackage(0, NAME_None, NAME_None, Import.ObjectName);
        try {
            Import.SourceLinker = GetPackageLinker(TopPackage, 0, LOAD_Throw, 0, 0, 0,
                                                   LinkerRoot ? LinkerRoot->GetName() : 0);
        } catch (const TCHAR *Error) {
            appThrowf(Error);
        }
    } else {
        VerifyImport(-Import.PackageIndex - 1);
        Import.SourceLinker = ImportMap(-Import.PackageIndex - 1).SourceLinker;
        if (Import.SourceLinker) {
            FObjectImport *Top;
            for (Top = &Import; Top->PackageIndex < 0; Top = &ImportMap(-Top->PackageIndex - 1))
                ;
            Package = CreatePackage(0, NAME_None, NAME_None, Top->ObjectName);
        }
    }

    UBOOL SafeReplace = 0;
    INT iHash;
Rehash:
    iHash = (Import.ClassName.GetIndex() * 7 + Import.ClassPackage.GetIndex() * 31
                 + Import.ObjectName.GetIndex()) & 255;
    if (Import.SourceLinker) {
        for (INT j = Import.SourceLinker->ExportHash[iHash]; j != -1;
             j = Import.SourceLinker->ExportMap(j).HashNext) {
            FObjectExport &Source = Import.SourceLinker->ExportMap(j);
            if (Source.ObjectName == Import.ObjectName
                && IsSameOrDerivedClassName(Import.SourceLinker->ExportClassName(j),
                                            Import.ClassName)
                && Import.SourceLinker->ExportClassPackage(j) == Import.ClassPackage) {
                if (Import.PackageIndex < 0) {
                    FObjectImport &Parent = ImportMap(-Import.PackageIndex - 1);
                    if (Parent.SourceLinker) {
                        if (Parent.SourceIndex == -1) {
                            if (Source.PackageIndex != 0)
                                continue;
                        } else if (Parent.SourceIndex + 1 != Source.PackageIndex) {
                            if (Source.PackageIndex != 0)
                                continue;
                        }
                    }
                }
                if (!(Source.ObjectFlags & RF_Public)) {
                    if (LoadFlags & LOAD_Forgiving) {
                        if (UPackage *Root = Cast<UPackage>(LinkerRoot))
                            Root->PackageFlags |= PKG_BrokenLinks;
                        return;
                    }
                    appThrowf(L"Can't import private object %s %s", *Import.ClassName,
                              *GetImportFullName(Index));
                }
                Import.SourceIndex = j;
                break;
            }
        }
    }

    if (appStricmp(*Import.ClassName, L"Mesh") == 0) {
        Import.ClassName = NAME_MeshAlias;
        goto Rehash;
    }

    if (Import.SourceIndex == -1 && Package) {
        UObject *ClassPackage = FindObject<UPackage>(0, NAME_None, NAME_None, Import.ClassPackage);
        if (ClassPackage) {
            UClass *FindClass = FindObject<UClass>(ClassPackage, NAME_None, NAME_None,
                                                   Import.ClassName);
            if (FindClass) {
                UObject *Object = StaticFindObject(FindClass, Package, NAME_None, NAME_None,
                                                   Import.ObjectName, 0);
                if (Object && (Object->GetFlags() & RF_Public) && (Object->GetFlags() & RF_Native)
                    && (Object->GetFlags() & RF_Transient)) {
                    Import.XObject = Object;
                    ++GImportCount;
                } else {
                    SafeReplace = 1;
                }
            }
        }
        if (!Import.XObject && !SafeReplace) {
            if (LoadFlags & LOAD_Forgiving) {
                if (UPackage *Root = Cast<UPackage>(LinkerRoot))
                    Root->PackageFlags |= PKG_BrokenLinks;
                return;
            }
            appThrowf(L"Can't find %s in file '%s'", *Import.ClassName, *GetImportFullName(Index));
        }
    }
}
