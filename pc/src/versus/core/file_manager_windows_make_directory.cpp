// file_manager_windows_make_directory.cpp -- FFileManagerWindows::MakeDirectory

#include "../lib/unicows/thunks.h"
#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "windows_file_manager.h"
#include "containers.h"
#include "array_construct.h"
#include "array_free.h"
#include "array_copy.h"
#include "array_destroy.h"
#include "array_assign.h"

// FFileManagerWindows directory helpers (UE2 FFileManagerWindows.h):
// MakeDirectory, DeleteDirectory, FindFiles,
// SetDefaultDirectory, GetDefaultDirectory. The Win32 calls go through TCHAR_CALL_OS; Versus is
// Unicode-only, so the ANSI half is dead code, but its appAlloca still forces the EBP frame every
// function here has. Identification: GetLastError checks against ERROR_ALREADY_EXISTS (0xb7) and
// ERROR_FILE_NOT_FOUND (2), "." / ".." skip and FILE_ATTRIBUTE_DIRECTORY.

#define NULL 0
#define ERROR_ALREADY_EXISTS 183

extern "C" {
__declspec(dllimport) DWORD __stdcall GetLastError();
__declspec(dllimport) BOOL __stdcall CreateDirectoryA(const ANSICHAR *, void *);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
void *__cdecl _alloca(unsigned int);
}

// Wide Win32 entry points held in writable data.

#define GUnicodeOS 1
INT winGetSizeANSI(const TCHAR *Str);
ANSICHAR *winToANSI(ANSICHAR *ACh, const TCHAR *InUCh, INT Count);
#define TCHAR_TO_ANSI(str) winToANSI((ANSICHAR *)_alloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))
#define TCHAR_CALL_OS(funcW, funcA) (GUnicodeOS ? (funcW) : (funcA))

extern const TCHAR FString_AssignTag[];        // L"FString::="
void *appMemcpy(void *Dest, const void *Src, INT Count);

// No matching placement delete: retail sets no EH state around new(Result).
template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

// Defined here so that the link gives it the convention of the executable.
FString &FString::operator=(const TCHAR *Other)
{
    if (Other != (TCHAR *)Data) {
        if (*Other == 0) {
            if (Data) { ArrayNum = 0; ArrayMax = 0; GMalloc->Free(Data); Data = 0; }
        } else {
            if (Data == 0) {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Malloc(ArrayMax * sizeof(TCHAR), FString_AssignTag);
            } else {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
            }
            appMemcpy(Data, Other, ArrayNum * sizeof(TCHAR));
        }
    }
    return *this;
}

// FFileManagerWindows::MakeDirectory
UBOOL FFileManagerWindows::MakeDirectory(const TCHAR *Path, UBOOL Tree)
{
    if (Tree)
        return FFileManagerGeneric::MakeDirectory(Path, Tree);
    return TCHAR_CALL_OS(slot_CreateDirectoryW(Path, NULL), CreateDirectoryA(TCHAR_TO_ANSI(Path), NULL)) != 0
        || GetLastError() == ERROR_ALREADY_EXISTS;
}

// Scaffolding for the link, not part of the units.
// Driver_a4f0 is the only root. The TArray<FString> uses reproduce the retail callers that fix the
// conventions of the array helpers FindFiles calls: the copy constructor and the destructor (a
// plain thiscall, kept so by the vector destructor iterator taking its address).
inline void *operator new(unsigned int, void *Mem) { return Mem; }
inline void operator delete(void *, void *) {}
void Escape(void *);
void MayThrow(void *);
TArray<FString> MakeList();
inline TArray<FString> CopyList(TArray<FString> &Local) { return Local; }
FFileManager *Driver_a4f0(void *Mem, TArray<FString> &Dest)
{
    Escape(&GMalloc);
    FFileManager *M = new(Mem) FFileManagerWindows;
    Escape(M);
    Dest = MakeList();
    TArray<FString> Copy = CopyList(Dest);
    MayThrow(&Copy);
    TArray<TCHAR> A;
    MayThrow(&A);
    TArray<FString> Lists[2];
    MayThrow(Lists);
    return M;
}
