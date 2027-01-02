// full_path.cpp -- the whole path of a file in the engine's own folder
#include "app_text.h"
#include "containers.h"
#include "file_manager.h"
#include "fstring_inline.h"

extern "C" __declspec(dllimport) DWORD __stdcall GetFullPathNameW(const TCHAR *Name, DWORD Count, TCHAR *Result,
                                                                  TCHAR **FilePart);

// GetFullPath (0x3d2da0): writes the path and returns its length. The name is invented.
INT GetFullPath(const TCHAR *Name, TCHAR *Result, INT Count)
{
    FString Directory = GFileManager->GetDefaultDirectory();
    FString Path = Directory + FString(L"\\") + Name;
    FString Unused;
    TCHAR *FilePart;
    GetFullPathNameW(&Path(0), Count, Result, &FilePart);
    return appStrlen(Result);
}
