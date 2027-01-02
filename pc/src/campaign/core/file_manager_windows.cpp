// file_manager_windows.cpp -- the file manager of Windows, whose functions stand in its class
#include "file_manager_windows.h"

// CompareFileTimes (0x18a0): the later time goes first. Nothing in the program calls it, the name is invented.
int __cdecl CompareFileTimes(const void *A, const void *B)
{
    return CompareFileTime((const FILETIME *)B, (const FILETIME *)A);
}

// FAKEMATCH: the functions of the launcher that stand in front of the class and use strings. The compiler leaves the
// destructor and the assignment of FString as calls in the class once it has met them outside. The name is invented.
#pragma inline_depth(0)
FString CopyFileName(const FString &Name)
{
    FString Result(Name);
    Result = Name;
    return Result;
}
#pragma inline_depth()

// The file manager that the launcher hands to the engine. The name is invented.
FFileManagerWindows GFileManagerWindows;        // 0x111b0e3c
