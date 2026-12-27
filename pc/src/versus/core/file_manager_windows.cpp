// file_manager_windows.cpp -- FFileManagerWindows: files and directories through the Windows
// functions

#include "../build.h"
#include "../lib/unicows/thunks.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "windows_file_manager.h"
#include "containers.h"
#include "array_construct.h"
#include "array_free.h"
#include "array_copy.h"
#include "array_destroy.h"
#include "array_assign.h"
#include "archive.h"
#include "file_archives.h"

// FFileManagerWindows::CreateFileReader and CreateFileWriter, UE2 FFileManagerWindows.h with the
// SCCT Versus addition of a compressed wrapper archive (fourth argument).

typedef long LONG;

#define NULL 0
#define GENERIC_READ 0x80000000
#define GENERIC_WRITE 0x40000000
#define FILE_SHARE_READ 1
#define CREATE_NEW 1
#define CREATE_ALWAYS 2
#define OPEN_EXISTING 3
#define OPEN_ALWAYS 4
#define FILE_END 2
#define FILE_ATTRIBUTE_NORMAL 0x80
#define INVALID_HANDLE_VALUE ((HANDLE)-1)

enum EFileWrite
{
    FILEWRITE_NoFail            = 0x01,
    FILEWRITE_NoReplaceExisting = 0x02,
    FILEWRITE_EvenIfReadOnly    = 0x04,
    FILEWRITE_Unbuffered        = 0x08,
    FILEWRITE_Append            = 0x10,
    FILEWRITE_AllowRead         = 0x20,
};

extern "C" {
__declspec(dllimport) DWORD __stdcall GetFileSize(HANDLE hFile, DWORD *lpFileSizeHigh);
__declspec(dllimport) DWORD __stdcall SetFilePointer(HANDLE, LONG, LONG *, DWORD);
__declspec(dllimport) HANDLE __stdcall CreateFileA(const ANSICHAR *, DWORD, DWORD, void *, DWORD, DWORD, HANDLE);
__declspec(dllimport) BOOL __stdcall SetFileAttributesA(const ANSICHAR *, DWORD);
__declspec(dllimport) void *__stdcall VirtualAlloc(void *, DWORD, DWORD, DWORD);
void *__cdecl _alloca(unsigned int);
}

// Versus is Unicode-only; the ANSI half of TCHAR_CALL_OS is dead code but its
// appAlloca still forces the frame-pointer epilogue.
#define GUnicodeOS 1
INT winGetSizeANSI(const TCHAR *Str);
ANSICHAR *winToANSI(ANSICHAR *ACh, const TCHAR *InUCh, INT Count);
#define TCHAR_TO_ANSI(str) winToANSI((ANSICHAR *)_alloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))
#define TCHAR_CALL_OS(funcW, funcA) (GUnicodeOS ? (funcW) : (funcA))

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
inline void operator delete(void *Ptr, const TCHAR *Tag) { GMalloc->Free(Ptr); }

#pragma auto_inline(off)

FArchiveFileReader::FArchiveFileReader(HANDLE InHandle, FOutputDevice *InError, INT InSize)
:   Handle(InHandle), Error(InError), Size(InSize), Pos(0), BufferBase(0), BufferCount(0)
{
    ArIsLoading = ArIsPersistent = 1;
    Buffer = Handle ? (BYTE *)VirtualAlloc(0, Size, 0x1000, 4) : 0;
}

FArchiveFileWriter::FArchiveFileWriter(HANDLE InHandle, FOutputDevice *InError, INT InPos)
:   Handle(InHandle), Error(InError), Pos(InPos), BufferCount(0)
{
    ArIsSaving = ArIsPersistent = 1;
}

FArchiveCompressedReader::FArchiveCompressedReader(FArchive *InInner)
:   Inner(InInner), Pos(0), BufferBase(0), Size(0)
{
    ArIsLoading = ArIsPersistent = 1;
    DWORD Sizes[2];
    Inner->Serialize(Sizes, sizeof(Sizes));
    Buffer = (BYTE *)GMalloc->Malloc(Sizes[0], L"new");
    CompressedBuffer = (BYTE *)GMalloc->Malloc(Sizes[1], L"new");
    Inner->Serialize(CompressedBuffer, Sizes[1]);
    Size = Total = Sizes[0];
    GMalloc->Free(CompressedBuffer);
}

FArchiveCompressedWriter::FArchiveCompressedWriter(FArchive *InInner)
:   Inner(InInner), TotalWritten(0), Count(0), Extra(0), TotalUncompressed(0), TotalCompressed(0)
{
    ArIsSaving = ArIsPersistent = 1;
}

#pragma auto_inline(on)

// FFileManagerWindows::CreateFileReader
FArchive *FFileManagerWindows::CreateFileReader(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error, UBOOL Compressed)
{
    HANDLE Handle = TCHAR_CALL_OS(
        slot_CreateFileW(Filename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL),
        CreateFileA(TCHAR_TO_ANSI(Filename), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL));
    if (Handle == INVALID_HANDLE_VALUE)
        return NULL;
    FArchive *Reader = new(L"WindowsFileReader") FArchiveFileReader(Handle, Error,
        GetFileSize(Handle, NULL));
    if (Compressed)
        return new(L"new") FArchiveCompressedReader(Reader);
    return Reader;
}

// FFileManagerWindows::CreateFileWriter
FArchive *FFileManagerWindows::CreateFileWriter(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error, UBOOL Compressed)
{
    if (GFileManager->FileSize(Filename) >= 0 && (Flags & FILEWRITE_EvenIfReadOnly))
        TCHAR_CALL_OS(slot_SetFileAttributesW(Filename, 0), SetFileAttributesA(TCHAR_TO_ANSI(Filename), 0));
    DWORD Access   = GENERIC_WRITE;
    DWORD WinFlags = (Flags & FILEWRITE_AllowRead) ? FILE_SHARE_READ : 0;
    DWORD Create   = (Flags & FILEWRITE_Append) ? OPEN_ALWAYS : (Flags & FILEWRITE_NoReplaceExisting) ? CREATE_NEW : CREATE_ALWAYS;
    HANDLE Handle = TCHAR_CALL_OS(
        slot_CreateFileW(Filename, Access, WinFlags, NULL, Create, FILE_ATTRIBUTE_NORMAL, NULL),
        CreateFileA(TCHAR_TO_ANSI(Filename), Access, WinFlags, NULL, Create, FILE_ATTRIBUTE_NORMAL, NULL));
    INT Pos = 0;
    if (Handle == INVALID_HANDLE_VALUE)
        return NULL;
    if (Flags & FILEWRITE_Append)
        Pos = SetFilePointer(Handle, 0, 0, FILE_END);
    FArchive *Writer = new(L"WindowsFileWriter") FArchiveFileWriter(Handle, Error, Pos);
    if (Compressed)
        return new(L"new") FArchiveCompressedWriter(Writer);
    return Writer;
}

// FFileManagerWindows (UnFile / FFileManagerWindows.h), Bodies follow the Unreal Engine 2
// FFileManagerWindows; the Win32 wide calls go through the unicows-style dispatch slots (see
// lib/unicows/windows_dispatch.c).

#define ERROR_FILE_NOT_FOUND 2

extern "C" {
__declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE hObject);
__declspec(dllimport) DWORD __stdcall GetLastError(void);
__declspec(dllimport) BOOL __stdcall DeleteFileA(const ANSICHAR *);
__declspec(dllimport) BOOL __stdcall MoveFileA(const ANSICHAR *, const ANSICHAR *);
__declspec(dllimport) BOOL __stdcall CopyFileA(const ANSICHAR *, const ANSICHAR *, BOOL);
}

class FCopyProgress;

// FFileManagerWindows::FileSize
INT FFileManagerWindows::FileSize(const TCHAR *Filename)
{
    HANDLE Handle = TCHAR_CALL_OS(
        slot_CreateFileW(Filename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL),
        CreateFileA(TCHAR_TO_ANSI(Filename), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL));
    if (Handle == INVALID_HANDLE_VALUE)
        return -1;
    DWORD Result = GetFileSize(Handle, NULL);
    CloseHandle(Handle);
    return Result;
}

// FFileManagerWindows::Copy
DWORD FFileManagerWindows::Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes, UBOOL Unknown, FCopyProgress *Progress)
{
    if (EvenIfReadOnly)
        TCHAR_CALL_OS(slot_SetFileAttributesW(Dest, 0), SetFileAttributesA(TCHAR_TO_ANSI(Dest), 0));
    DWORD Result;
    if (Progress || Unknown)
        Result = FFileManagerGeneric::Copy(Dest, Src, Replace, EvenIfReadOnly, Attributes, Unknown, Progress);
    else
    {
        if (TCHAR_CALL_OS(slot_CopyFileW(Src, Dest, !Replace), CopyFileA(TCHAR_TO_ANSI(Src), TCHAR_TO_ANSI(Dest), !Replace)) != 0)
            Result = 0;
        else
            Result = 1;
    }
    if (Result == 0 && !Attributes)
        TCHAR_CALL_OS(slot_SetFileAttributesW(Dest, 0), SetFileAttributesA(TCHAR_TO_ANSI(Dest), 0));
    return Result;
}

// FFileManagerWindows::Delete
UBOOL FFileManagerWindows::Delete(const TCHAR *Filename, UBOOL RequireExists, UBOOL EvenReadOnly)
{
    if (EvenReadOnly)
        TCHAR_CALL_OS(slot_SetFileAttributesW(Filename, FILE_ATTRIBUTE_NORMAL), SetFileAttributesA(TCHAR_TO_ANSI(Filename), FILE_ATTRIBUTE_NORMAL));
    INT Result = TCHAR_CALL_OS(slot_DeleteFileW(Filename), DeleteFileA(TCHAR_TO_ANSI(Filename))) != 0
              || (!RequireExists && GetLastError() == ERROR_FILE_NOT_FOUND);
    if (!Result)
    {
        DWORD Error = GetLastError();
    }
    return Result != 0;
}

// FFileManagerWindows::Move
UBOOL FFileManagerWindows::Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenReadOnly, UBOOL Attributes)
{
    Delete(Dest, 0, EvenReadOnly);
    INT Result = TCHAR_CALL_OS(slot_MoveFileW(Src, Dest), MoveFileA(TCHAR_TO_ANSI(Src), TCHAR_TO_ANSI(Dest)));
    if (!Result)
    {
        DWORD Error = GetLastError();
    }
    return Result != 0;
}

// FFileManagerWindows directory helpers (UE2 FFileManagerWindows.h): MakeDirectory,
// DeleteDirectory, FindFiles, SetDefaultDirectory, GetDefaultDirectory. Identification:
// GetLastError checks against ERROR_ALREADY_EXISTS (0xb7) and ERROR_FILE_NOT_FOUND (2), "." / ".."
// skip and FILE_ATTRIBUTE_DIRECTORY.

#define ERROR_ALREADY_EXISTS 183

extern "C" {
__declspec(dllimport) BOOL __stdcall CreateDirectoryA(const ANSICHAR *, void *);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
}

// Wide Win32 entry points held in writable data.

extern const TCHAR FString_AssignTag[];        // L"FString::="
void appMemcpy(void *Dest, const void *Src, INT Count);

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

// FFileManagerWindows directory helpers (UE2 FFileManagerWindows.h): MakeDirectory,
// DeleteDirectory, FindFiles, SetDefaultDirectory, GetDefaultDirectory. Identification:
// GetLastError checks against ERROR_ALREADY_EXISTS (0xb7) and ERROR_FILE_NOT_FOUND (2), "." / ".."
// skip and FILE_ATTRIBUTE_DIRECTORY.

#define FILE_ATTRIBUTE_DIRECTORY 0x10
#define ARRAY_COUNT(a) (sizeof(a) / sizeof((a)[0]))

struct WIN32_FIND_DATAA
{
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
    DWORD dwReserved0;
    DWORD dwReserved1;
    ANSICHAR cFileName[260];
    ANSICHAR cAlternateFileName[14];
};

extern "C" {
__declspec(dllimport) BOOL __stdcall FindClose(HANDLE hFindFile);
__declspec(dllimport) BOOL __stdcall RemoveDirectoryA(const ANSICHAR *);
__declspec(dllimport) HANDLE __stdcall FindFirstFileA(const ANSICHAR *, WIN32_FIND_DATAA *);
__declspec(dllimport) BOOL __stdcall FindNextFileA(HANDLE, WIN32_FIND_DATAA *);
__declspec(dllimport) BOOL __stdcall SetCurrentDirectoryA(const ANSICHAR *);
__declspec(dllimport) DWORD __stdcall GetCurrentDirectoryA(DWORD, ANSICHAR *);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);
}
#define appStricmp _wcsicmp

// Wide Win32 entry points held in writable data.

FString appFromAnsi(const ANSICHAR *In);

// FFileManagerWindows::DeleteDirectory
UBOOL FFileManagerWindows::DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree)
{
    if (Tree)
        return FFileManagerGeneric::DeleteDirectory(Path, RequireExists, Tree);
    return TCHAR_CALL_OS(slot_RemoveDirectoryW(Path), RemoveDirectoryA(TCHAR_TO_ANSI(Path))) != 0
        || (!RequireExists && GetLastError() == ERROR_FILE_NOT_FOUND);
}

// FFileManagerWindows::FindFiles
TArray<FString> FFileManagerWindows::FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories)
{
    TArray<FString> Result;
    HANDLE Handle = NULL;
    if (GUnicodeOS)
    {
        WIN32_FIND_DATAW Data;
        Handle = slot_FindFirstFileW(Filename, &Data);
        if (Handle != INVALID_HANDLE_VALUE)
            do
                if (appStricmp(Data.cFileName, L".")
                &&  appStricmp(Data.cFileName, L"..")
                &&  ((Data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? Directories : Files))
                    new(Result) FString(Data.cFileName);
            while (slot_FindNextFileW(Handle, &Data));
    }
    else
    {
        WIN32_FIND_DATAA Data;
        Handle = FindFirstFileA(TCHAR_TO_ANSI(Filename), &Data);
        if (Handle != INVALID_HANDLE_VALUE)
            do
                if ((Data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? Directories : Files)
                    new(Result) FString(appFromAnsi(Data.cFileName));
            while (FindNextFileA(Handle, &Data));
    }
    if (Handle)
        FindClose(Handle);
    return Result;
}

// FFileManagerWindows::SetDefaultDirectory
UBOOL FFileManagerWindows::SetDefaultDirectory(const TCHAR *Filename)
{
    return TCHAR_CALL_OS(slot_SetCurrentDirectoryW(Filename), SetCurrentDirectoryA(TCHAR_TO_ANSI(Filename))) != 0;
}

// FFileManagerWindows::GetDefaultDirectory: UE2 returns FString by value; Versus assigns the buffer
// into the caller's string with FString::operator= and returns it, with no construction of the
// result, so it is written here as an out parameter.
FString &FFileManagerWindows::GetDefaultDirectory(FString &Result)
{
    TCHAR Buffer[1024] = { 0 };
    TCHAR_CALL_OS(slot_GetCurrentDirectoryW(ARRAY_COUNT(Buffer), Buffer),
                  GetCurrentDirectoryA(ARRAY_COUNT(Buffer), TCHAR_TO_ANSI(Buffer)));
    Result = Buffer;
    return Result;
}

// Scaffolding for the link, not part of the units.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);
FFileManager *Driver_a170(void *Mem, const TCHAR *F, DWORD Flags, FOutputDevice *E, UBOOL C)
{
    Escape(&GMalloc);
    Escape(&GFileManager);
    FFileManager *M = new(Mem) FFileManagerWindows;
    Escape(M);
    M->CreateFileReader(F, Flags, E, C);
    M->CreateFileWriter(F, Flags, E, C);
    return M;
}

inline void operator delete(void *, void *) {}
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
