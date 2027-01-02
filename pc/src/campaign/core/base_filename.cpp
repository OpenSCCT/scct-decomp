// base_filename.cpp -- the name of a file without its folders
#include "app_text.h"
#include "containers.h"
#include "fstring_inline.h"

// appGetBaseFilename (0x3d3070): returns 0 when the name does not fit. The name is the one that its callers give it,
// invented.
UBOOL appGetBaseFilename(const TCHAR *Path, TCHAR *Result, DWORD Count)
{
    if (!Path || !Result || !Count)
        return 0;
    FString Text = FString(Path).Replace(L"\\", L"/");
    INT Slash = Text.InStr(L"/", 1);
    FString Base = Text.Right(Slash > -1 ? Text.Len() - Slash - 1 : Text.Len());
    appStrncpy(Result, *Base, Count);
    return (DWORD)Base.Len() < Count;
}
