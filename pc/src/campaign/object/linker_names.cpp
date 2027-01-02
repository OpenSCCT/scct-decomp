// linker_names.cpp -- ULinker: the full names of imports and exports
#include "../menus/string_cleanup.h"
#include "linker_views.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../core/compiled_out_check.h"

// ULinker::GetImportText: the class of an import and its path
FString ULinkerNames::GetImportText(INT Index)
{
    FString Path;
    for (INT i = -Index - 1; i != 0; i = ImportMap(-i - 1).PackageIndex) {
        if (i != -Index - 1) {
            check(i);
            Path = FString(L"") + L"." + Path;
        }
        Path = FString(*ImportMap(-i - 1).ObjectName) + Path;
    }
    return FString(*ImportMap(Index).ClassName) + L" " + Path;
}

// ULinker::GetExportText: the class of an export and its path, behind the name of the package
FString ULinkerNames::GetExportText(INT Index, const TCHAR *RootName)
{
    FString Path;
    for (INT i = Index + 1; i != 0; i = ExportMap(i - 1).PackageIndex) {
        if (i != Index + 1) {
            check(i);
            Path = FString(L"") + L"." + Path;
        }
        Path = FString(*ExportMap(i - 1).ObjectName) + Path;
    }
    INT ClassIndex = ExportMap(Index).ClassIndex;
    FName ClassName = ClassIndex > 0   ? ExportMap(ClassIndex - 1).ObjectName
                      : ClassIndex < 0 ? ImportMap(-ClassIndex - 1).ObjectName
                                       : FName(NAME_Class);
    return FString(*ClassName) + L" " + (RootName ? RootName : LinkerRoot->GetPathName()) + L"." + Path;
}
