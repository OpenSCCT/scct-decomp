// directory_tree.cpp -- the deletion of a folder with all that is in it
#include "directory_tree_views.h"

// FFileManagerGeneric::DeleteDirectory: deletes the files of a folder, then its folders in the same way and at last the
// folder itself. Slot 12 of the table, the class name is that of the Versus records.
UBOOL FFileManagerGeneric::DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree)
{
    if (!appStrlen(Path))
        return 0;
    FString Pattern = FString(Path) * L"*";
    TArray<FString> Names = FindFiles(*Pattern, 1, 0);
    for (INT i = 0; i < Names.Num(); i++)
        if (!Delete(*(FPathText(Path) * Names(i)), 1, 1))
            return 0;
    Names = FindFiles(*Pattern, 0, 1);
    INT j = 0;
    while (j < Names.Num()) {
        if (!DeleteDirectory(*(FString(Path) * Names(j)), 1, 1))
            return 0;
        j++;
    }
    // FAKEMATCH: nothing. Behind a counted loop the compiler expands the destructor of Pattern, as retail does.
    for (INT k = 0; k < 0; k++)
        ;
    return DeleteDirectory(Path, RequireExists, 0);
}
