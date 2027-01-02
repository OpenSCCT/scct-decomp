// file_manager_windows.h -- the file manager of Windows
//
// The functions stand in the class: retail has them behind the functions that call them. The names of the slots
// that file_manager.h knows are those of Versus, the others are invented after what the functions do.
#ifndef CAMPAIGN_CORE_FILE_MANAGER_WINDOWS_H
#define CAMPAIGN_CORE_FILE_MANAGER_WINDOWS_H

#include "file_manager_views.h"
#include "windows_file_archives.h"

#undef TCHAR_CALL_OS
#define TCHAR_CALL_OS(FuncW, FuncA) (GUnicodeOS ? (FuncW) : (FuncA))

INT GetAnsiToUnicodeSize(const ANSICHAR *Str);                  // 0x3d0dc0
#define ANSI_TO_TCHAR(Str) CopyAnsiToUnicode((TCHAR *)appAlloca(GetAnsiToUnicodeSize(Str)), Str)

extern "C" void __cdecl qsort(void *Base, unsigned int Num, unsigned int Width,
                              int (__cdecl *Compare)(const void *, const void *));

// A file of a list and the time when it was written. The names are invented.
struct FFileAge {
    FILETIME Time;
    BYTE Index;
};

// CompareFileAges (0x18c0): the newest file goes to the front of the list. The name is invented.
inline int __cdecl CompareFileAges(const void *A, const void *B)
{
    return CompareFileTime((const FILETIME *)B, (const FILETIME *)A);
}

// FAKEMATCH: FString itself, whose copy constructor (0xb9a0) the sorting function calls in retail. Here the compiler
// would expand it.
class FStringCopy : public FString {
public:
    FStringCopy(const FString &Other);
};

class FFileManagerWindows : public FFileManagerGeneric {
public:
    // FFileManagerWindows::CreateFileReader (0x98f0): opens a file for reading, or gives 0.
    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error)
    {
        HANDLE Handle = TCHAR_CALL_OS(
            CreateFileW(Filename, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0),
            CreateFileA(TCHAR_TO_ANSI(Filename), GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING,
                        FILE_ATTRIBUTE_NORMAL, 0));
        if (Handle == INVALID_HANDLE_VALUE)
            return 0;
        return new(L"WindowsFileReader") FWindowsFileReader(Handle, Error, GetFileSize(Handle, 0));
    }

    // FFileManagerWindows::CreateFileWriter (0x9dc0): opens or makes a file for writing, or gives 0.
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error)
    {
        if (Flags & FILEWRITE_EvenIfReadOnly)
            TCHAR_CALL_OS(SetFileAttributesW(Filename, 0), SetFileAttributesA(TCHAR_TO_ANSI(Filename), 0));
        DWORD Access = GENERIC_WRITE;
        DWORD Share = (Flags & FILEWRITE_AllowRead) ? FILE_SHARE_READ : 0;
        DWORD Create = (Flags & FILEWRITE_Append) ? OPEN_ALWAYS
            : (Flags & FILEWRITE_NoReplaceExisting) ? CREATE_NEW : CREATE_ALWAYS;
        HANDLE Handle = TCHAR_CALL_OS(
            CreateFileW(Filename, Access, Share, 0, Create, FILE_ATTRIBUTE_NORMAL, 0),
            CreateFileA(TCHAR_TO_ANSI(Filename), Access, Share, 0, Create, FILE_ATTRIBUTE_NORMAL, 0));
        INT Pos = 0;
        if (Handle == INVALID_HANDLE_VALUE)
            return 0;
        if (Flags & FILEWRITE_Append)
            Pos = SetFilePointer(Handle, 0, 0, FILE_END);
        AllowEverybody(Filename);
        return new(L"WindowsFileWriter") FWindowsFileWriter(Handle, Error, Pos);
    }

    // FFileManagerWindows::FileSize (0xa170): the size of a file, or -1 without one.
    virtual INT FileSize(const TCHAR *Filename)
    {
        HANDLE Handle = TCHAR_CALL_OS(
            CreateFileW(Filename, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0),
            CreateFileA(TCHAR_TO_ANSI(Filename), GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING,
                        FILE_ATTRIBUTE_NORMAL, 0));
        if (Handle == INVALID_HANDLE_VALUE)
            return -1;
        DWORD Result = GetFileSize(Handle, 0);
        CloseHandle(Handle);
        return Result;
    }

    // FFileManagerWindows::Delete (0xa230): deletes a file. A file that is not there fails only if it must exist.
    virtual UBOOL Delete(const TCHAR *Filename, UBOOL RequireExists, UBOOL EvenReadOnly)
    {
        if (EvenReadOnly)
            TCHAR_CALL_OS(SetFileAttributesW(Filename, FILE_ATTRIBUTE_NORMAL),
                          SetFileAttributesA(TCHAR_TO_ANSI(Filename), FILE_ATTRIBUTE_NORMAL));
        if (!TCHAR_CALL_OS(DeleteFileW(Filename), DeleteFileA(TCHAR_TO_ANSI(Filename)))
            && (RequireExists || GetLastError() != ERROR_FILE_NOT_FOUND))
            return 0;
        return 1;
    }

    // FFileManagerWindows::Copy (0xaf00): copies a file, by itself if somebody wants to hear how far it is.
    virtual UBOOL Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes,
                       FileCopyProgress Progress, INT Unused)
    {
        if (EvenIfReadOnly)
            TCHAR_CALL_OS(SetFileAttributesW(Dest, 0), SetFileAttributesA(TCHAR_TO_ANSI(Dest), 0));
        UBOOL Success;
        if (Progress)
            Success = FFileManagerGeneric::Copy(Dest, Src, Replace, EvenIfReadOnly, Attributes, Progress, 0);
        else
            Success = TCHAR_CALL_OS(CopyFileW(Src, Dest, !Replace),
                                    CopyFileA(TCHAR_TO_ANSI(Src), TCHAR_TO_ANSI(Dest), !Replace)) != 0;
        if (Success && !Attributes)
            TCHAR_CALL_OS(SetFileAttributesW(Dest, 0), SetFileAttributesA(TCHAR_TO_ANSI(Dest), 0));
        AllowEverybody(Dest);
        return Success;
    }

    // FFileManagerWindows::Move (0xa330): deletes the target and renames the file.
    virtual UBOOL Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes)
    {
        Delete(Dest, 0, EvenIfReadOnly);
        return TCHAR_CALL_OS(MoveFileW(Src, Dest), MoveFileA(TCHAR_TO_ANSI(Src), TCHAR_TO_ANSI(Dest))) != 0;
    }

    // FFileManagerWindows::GetFileTime (0xa410): when a file was written last, or 0.
    virtual unsigned __int64 GetFileTime(const TCHAR *Filename)
    {
        HANDLE Handle = CreateFileW(Filename, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0,
                                    OPEN_EXISTING, 0, 0);
        if (Handle == INVALID_HANDLE_VALUE)
            return 0;
        unsigned __int64 Time;
        ::GetFileTime(Handle, 0, 0, (FILETIME *)&Time);
        CloseHandle(Handle);
        return Time;
    }
    virtual INT VirtualSlot9(INT) { return 0; }

    // FFileManagerWindows::FindNewestFile (0xb0e0): the number of the file that was written or read last.
    virtual INT FindNewestFile(const TArray<FString> &Files, UBOOL Written)
    {
        if (Files.Num() == 0)
            return -1;
        FILETIME Best;
        FILETIME Time;
        appMemzero(&Best, sizeof(Best));
        appMemzero(&Time, sizeof(Time));
        INT Newest = -1;
        for (INT i = 0; i < Files.Num(); i++) {
            HANDLE Handle = CreateFileW(*Files(i), GENERIC_READ,
                                        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0, OPEN_EXISTING, 0, 0);
            if (Handle != INVALID_HANDLE_VALUE) {
                ::GetFileTime(Handle, 0, Written ? 0 : &Time, Written ? &Time : 0);
                CloseHandle(Handle);
                if (CompareFileTime(&Time, &Best) > 0) {
                    Newest = i;
                    Best = Time;
                }
            }
        }
        return Newest;
    }

    // FFileManagerWindows::MakeDirectory (0xb1f0): makes a folder. One that exists already is as good.
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL Tree)
    {
        if (Tree)
            return FFileManagerGeneric::MakeDirectory(Path, Tree);
        return TCHAR_CALL_OS(CreateDirectoryW(Path, 0), CreateDirectoryA(TCHAR_TO_ANSI(Path), 0)) != 0
            || GetLastError() == ERROR_ALREADY_EXISTS;
    }

    // FFileManagerWindows::DeleteDirectory (0x1c280): deletes an empty folder, or with Tree all that is in it.
    virtual UBOOL DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree)
    {
        if (Tree)
            return FFileManagerGeneric::DeleteDirectory(Path, RequireExists, Tree);
        return TCHAR_CALL_OS(RemoveDirectoryW(Path), RemoveDirectoryA(TCHAR_TO_ANSI(Path))) != 0
            || (!RequireExists && GetLastError() == ERROR_FILE_NOT_FOUND);
    }

    // FFileManagerWindows::FindFiles (0x1c330): the names of the files and folders that fit a pattern.
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories)
    {
        TArray<FString> Result;
        HANDLE Handle;
        if (GUnicodeOS) {
            WIN32_FIND_DATAW Data;
            Handle = FindFirstFileW(Filename, &Data);
            if (Handle != INVALID_HANDLE_VALUE)
                do
                    if (appStricmp(Data.cFileName, L".") && appStricmp(Data.cFileName, L"..")
                        && ((Data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? Directories : Files))
                        new(Result) FString(Data.cFileName);
                while (FindNextFileW(Handle, &Data));
        } else {
            WIN32_FIND_DATAA Data;
            Handle = FindFirstFileA(TCHAR_TO_ANSI(Filename), &Data);
            if (Handle != INVALID_HANDLE_VALUE)
                do
                    if (appStricmp(ANSI_TO_TCHAR(Data.cFileName), L".")
                        && appStricmp(ANSI_TO_TCHAR(Data.cFileName), L"..")
                        && ((Data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? Directories : Files))
                        new(Result) FString(ANSI_TO_TCHAR(Data.cFileName));
                while (FindNextFileA(Handle, &Data));
        }
        if (Handle)
            FindClose(Handle);
        return Result;
    }

    // FFileManagerWindows::SetDefaultDirectory (0xa480): makes a folder the current one.
    virtual UBOOL SetDefaultDirectory(const TCHAR *Filename)
    {
        return TCHAR_CALL_OS(SetCurrentDirectoryW(Filename), SetCurrentDirectoryA(TCHAR_TO_ANSI(Filename))) != 0;
    }

    // FFileManagerWindows::GetDefaultDirectory (0xc270): the current folder.
    virtual FString GetDefaultDirectory()
    {
        if (GUnicodeOS) {
            TCHAR Buffer[1024] = L"";
            GetCurrentDirectoryW(ARRAY_COUNT(Buffer), Buffer);
            return FString(Buffer);
        } else {
            ANSICHAR Buffer[1024] = "";
            GetCurrentDirectoryA(ARRAY_COUNT(Buffer), Buffer);
            return appFromAnsi(Buffer);
        }
    }

    // FFileManagerWindows::RunProgram (0xa510): runs a program without a window and waits for its end.
    virtual void RunProgram(TCHAR *CommandLine)
    {
        STARTUPINFOW Startup;
        PROCESS_INFORMATION Process;
        DWORD Code;
        appMemzero(&Startup, sizeof(Startup));
        Startup.cb = sizeof(Startup);
        Startup.dwFlags = STARTF_USESHOWWINDOW;
        Startup.wShowWindow = SW_HIDE;
        CreateProcessW(0, CommandLine, 0, 0, 1, CREATE_NEW_CONSOLE, 0, 0, &Startup, &Process);
        do
            GetExitCodeProcess(Process.hProcess, &Code);
        while (Code == STILL_ACTIVE);
    }

    // FFileManagerWindows::IsReadOnly (0xa580): whether a file exists and nobody may write it.
    virtual UBOOL IsReadOnly(const TCHAR *Filename)
    {
        DWORD Attributes = GetFileAttributesW(Filename);
        if (Attributes != INVALID_FILE_ATTRIBUTES && (Attributes & FILE_ATTRIBUTE_READONLY))
            return 1;
        return 0;
    }

    // FFileManagerWindows::FileExists (0xc320): whether there is a file or a folder of that name, and which of them.
    virtual UBOOL FileExists(const TCHAR *Filename, UBOOL *IsDirectory)
    {
        *IsDirectory = 0;
        HANDLE Handle;
        if (GUnicodeOS) {
            WIN32_FIND_DATAW Data;
            appMemzero(&Data, sizeof(Data));
            Handle = FindFirstFileW(*ConvertFilename(Filename, 0, 0), &Data);
            if (Handle != INVALID_HANDLE_VALUE)
                *IsDirectory = Data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY;
        } else {
            WIN32_FIND_DATAA Data;
            appMemzero(&Data, sizeof(Data));
            Handle = FindFirstFileA(TCHAR_TO_ANSI(Filename), &Data);
            if (Handle != INVALID_HANDLE_VALUE)
                *IsDirectory = Data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY;
        }
        if (Handle == INVALID_HANDLE_VALUE)
            return 0;
        FindClose(Handle);
        return 1;
    }
    virtual INT VirtualSlot20(INT, INT) { return 1; }

    // FFileManagerWindows::FindFileOwner (0xa5c0): on this system every file that exists has the owner 0.
    virtual UBOOL FindFileOwner(const TCHAR *Filename, INT *Owner, INT)
    {
        UBOOL IsDirectory = 0;
        if (!FileExists(Filename, &IsDirectory))
            return 0;
        *Owner = 0;
        return 1;
    }

    // FFileManagerWindows::GetSaveFolder (0xa6f0): the folder of the saved games, which is made if it is missing.
    UBOOL GetSaveFolder(TCHAR *Result)
    {
        TCHAR Path[260] = L"";
        UBOOL Exists = 0;
        OSVERSIONINFOW Info;
        appMemzero(&Info, sizeof(Info));
        Info.dwOSVersionInfoSize = sizeof(Info);
        if (GetVersionExW(&Info) && Info.dwPlatformId == VER_PLATFORM_WIN32_NT && Info.dwMajorVersion >= 5) {
            TCHAR Folder[260] = L"";
            if (SHGetFolderPathW(0, CSIDL_LOCAL_APPDATA, 0, 0, Folder)) {
                appStrcpy(Path, Folder);
                appStrcat(Path, L"\\Ubisoft\\SplinterCell3\\Save\\");
                if (!FileExists(Path, &Exists) && !Exists)
                    Exists = MakeDirectory(Path, 1);
            }
        }
        if (!Exists) {
            // Only the first half of the text is cleared.
            appMemzero(Path, ARRAY_COUNT(Path));
            appStrcpy(Path, L"..\\Save\\");
            if (!FileExists(Path, &Exists) && !Exists)
                Exists = MakeDirectory(Path, 1);
        }
        if (Exists)
            appStrcpy(Result, Path);
        return Exists;
    }

    // FFileManagerWindows::FindSave (0xa600): the folder of one saved game or profile, if there is one.
    virtual UBOOL FindSave(const TCHAR *Name, TCHAR *Result)
    {
        TCHAR Short[128] = L"";
        TCHAR Path[260] = L"";
        appStrncpy(Short, Name, ARRAY_COUNT(Short));
        UBOOL Found = GetSaveFolder(Path);
        if (Found) {
            appStrcat(Path, Name);
            if (FileExists(Path, &Found) && Found) {
                appStrcpy(Result, Path);
                appStrcat(Result, L"\\");
            }
        }
        return Found;
    }

    // FFileManagerWindows::FindSaves (0x1c6e0): the names of all saved games or profiles.
    virtual UBOOL FindSaves(TArray<FString> &Names)
    {
        TCHAR Path[260] = L"";
        if (GetSaveFolder(Path)) {
            appStrcat(Path, L"*.*");
            Names = FindFiles(Path, 0, 1);
        }
        bool Found = Names.Num() > 0;
        return Found;
    }
    // FFileManagerWindows::FindSavesOf (0xa890): the same for one owner, which this system does not know.
    virtual UBOOL FindSavesOf(TArray<FString> &Names, INT) { return FindSaves(Names); }

    // FFileManagerWindows::MakeSave (0xa8a0): the folder of one saved game or profile, which is made if it is missing.
    virtual UBOOL MakeSave(const TCHAR *Name, TCHAR *Result)
    {
        TCHAR Short[128] = L"";
        TCHAR Path[260] = L"";
        appStrncpy(Short, Name, ARRAY_COUNT(Short));
        UBOOL Exists = GetSaveFolder(Path);
        if (!Exists)
            return 0;
        appStrcat(Path, Short);
        if (!FileExists(Path, &Exists) && !Exists)
            Exists = MakeDirectory(Path, 1);
        if (!Exists)
            return 0;
        appStrcpy(Result, Path);
        appStrcat(Result, L"\\");
        return 1;
    }

    // FFileManagerWindows::DeleteSave (0xaa50): deletes one saved game or profile with all its files.
    virtual UBOOL DeleteSave(const TCHAR *Name)
    {
        TCHAR Path[260] = L"";
        UBOOL Result = FindSave(Name, Path);
        if (Result)
            Result = DeleteDirectory(Path, 0, 1);
        return Result;
    }

    // FFileManagerWindows::HasRoomForSave (0xaac0): whether the disk of the saved games has so many bytes left.
    virtual UBOOL HasRoomForSave(unsigned __int64 Needed, unsigned __int64 *Free)
    {
        TCHAR Path[260] = L"";
        ULARGE_INTEGER Available;
        ULARGE_INTEGER Total;
        ULARGE_INTEGER TotalFree;
        if (!GetSaveFolder(Path))
            return 0;
        UBOOL Result = TCHAR_CALL_OS(GetDiskFreeSpaceExW(Path, &Available, &Total, &TotalFree),
                                     GetDiskFreeSpaceExA(TCHAR_TO_ANSI(Path), &Available, &Total, &TotalFree));
        if (!Result)
            return 0;
        *Free = Available.QuadPart;
        if (Available.QuadPart < Needed)
            return 0;
        return Result;
    }

    // FFileManagerWindows::EnsureDirectory (0xa9c0): makes a folder if it is missing.
    virtual UBOOL EnsureDirectory(const TCHAR *Path)
    {
        TCHAR Short[260] = L"";
        UBOOL IsDirectory = 0;
        appStrncpy(Short, Path, ARRAY_COUNT(Short));
        UBOOL Exists = FileExists(Short, &IsDirectory);
        if (!Exists || !IsDirectory)
            Exists = MakeDirectory(Short, 1);
        return Exists;
    }

    // FFileManagerWindows::SortFilesByTime (0xd320): the same files, the newest first.
    virtual UBOOL SortFilesByTime(const TArray<FString> &Files, TArray<FString> &Sorted)
    {
        TArray<FFileAge> Ages;
        for (INT i = 0; i < Files.Num(); i++) {
            HANDLE Handle = CreateFileW(*Files(i), GENERIC_READ,
                                        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0, OPEN_EXISTING, 0, 0);
            if (Handle != INVALID_HANDLE_VALUE) {
                FFileAge Age;
                Age.Index = i;
                ::GetFileTime(Handle, 0, 0, &Age.Time);
                CloseHandle(Handle);
                Ages.AddItem(Age);
            }
        }
        qsort(&Ages(0), Ages.Num(), sizeof(FFileAge), CompareFileAges);
        Sorted.Empty();
        for (INT j = 0; j < Ages.Num(); j++) {
            const BYTE &Index = Ages(j).Index;
            if (Index < Files.Num())
                new(Sorted) FStringCopy(Files(Index));
        }
        return 1;
    }

    // FFileManagerWindows::GetFileDate (0xc450): the local time when a file was written, in two digits each.
    virtual UBOOL GetFileDate(const TCHAR *Filename, FString &Year, FString &Month, FString &Day, FString &Hour,
                              FString &Minute)
    {
        TCHAR Path[260] = L"";
        appStrncpy(Path, Filename, ARRAY_COUNT(Path));
        HANDLE Handle = CreateFileW(Path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0,
                                    OPEN_EXISTING, 0, 0);
        if (Handle == INVALID_HANDLE_VALUE)
            return 0;
        FILETIME Time;
        ::GetFileTime(Handle, 0, 0, &Time);
        CloseHandle(Handle);
        SYSTEMTIME Written;
        SYSTEMTIME Local;
        if (!FileTimeToSystemTime(&Time, &Written))
            return 0;
        if (!SystemTimeToTzSpecificLocalTime(0, &Written, &Local))
            return 0;
        Year = FString::Printf(L"%02hu", Local.wYear);
        Month = FString::Printf(L"%02hu", Local.wMonth);
        Day = FString::Printf(L"%02hu", Local.wDay);
        Hour = FString::Printf(L"%02hu", Local.wHour);
        Minute = FString::Printf(L"%02hu", Local.wMinute);
        return 1;
    }

    // FFileManagerWindows::AllowEverybody (0x9cd0): gives everybody all rights to a file.
    virtual void AllowEverybody(const TCHAR *Filename)
    {
        SID_IDENTIFIER_AUTHORITY World = {0, 0, 0, 0, 0, 1};
        void *Everybody = 0;
        void *Rights = 0;
        AllocateAndInitializeSid(&World, 1, 0, 0, 0, 0, 0, 0, 0, 0, &Everybody);
        EXPLICIT_ACCESSW Access;
        appMemzero(&Access, sizeof(Access));
        Access.grfAccessPermissions = STANDARD_RIGHTS_ALL_AND_SPECIFIC;
        Access.grfAccessMode = 2;
        Access.grfInheritance = 3;
        Access.Trustee.TrusteeForm = 0;
        Access.Trustee.TrusteeType = 5;
        Access.Trustee.ptstrName = (WCHAR *)Everybody;
        SetEntriesInAclW(1, &Access, 0, &Rights);
        SetNamedSecurityInfoW((WCHAR *)Filename, 1, 4, 0, 0, Rights, 0);
        LocalFree(Rights);
        FreeSid(Everybody);
    }
};

#endif // CAMPAIGN_CORE_FILE_MANAGER_WINDOWS_H
