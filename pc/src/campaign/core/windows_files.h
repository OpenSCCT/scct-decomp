// windows_files.h -- the functions and structures of Windows for files, folders and the rights to them
#ifndef CAMPAIGN_CORE_WINDOWS_FILES_H
#define CAMPAIGN_CORE_WINDOWS_FILES_H

#include "windows_api.h"

#define GENERIC_WRITE 0x40000000
#define FILE_SHARE_WRITE 0x00000002
#define FILE_SHARE_DELETE 0x00000004
#define CREATE_NEW 1
#define CREATE_ALWAYS 2
#define OPEN_ALWAYS 4
#define FILE_BEGIN 0
#define FILE_END 2
#define FILE_ATTRIBUTE_READONLY 0x00000001
#define FILE_ATTRIBUTE_DIRECTORY 0x00000010
#define INVALID_FILE_ATTRIBUTES ((DWORD)-1)
#define ERROR_FILE_NOT_FOUND 2L
#define ERROR_ALREADY_EXISTS 183L
#define STARTF_USESHOWWINDOW 0x00000001
#define CSIDL_LOCAL_APPDATA 0x001c
#define STANDARD_RIGHTS_ALL_AND_SPECIFIC 0x001fffff

struct FILETIME {
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
};

struct WIN32_FIND_DATAA {
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
    DWORD dwReserved0;
    DWORD dwReserved1;
    CHAR cFileName[260];
    CHAR cAlternateFileName[14];
};

struct WIN32_FIND_DATAW {
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
    DWORD dwReserved0;
    DWORD dwReserved1;
    WCHAR cFileName[260];
    WCHAR cAlternateFileName[14];
};

struct SID_IDENTIFIER_AUTHORITY {
    BYTE Value[6];
};

struct TRUSTEEW {
    TRUSTEEW *pMultipleTrustee;
    DWORD MultipleTrusteeOperation;
    DWORD TrusteeForm;
    DWORD TrusteeType;
    WCHAR *ptstrName;
};

struct EXPLICIT_ACCESSW {
    DWORD grfAccessPermissions;
    DWORD grfAccessMode;
    DWORD grfInheritance;
    TRUSTEEW Trustee;
};

union ULARGE_INTEGER {
    struct {
        DWORD LowPart;
        DWORD HighPart;
    };
    unsigned __int64 QuadPart;
};

extern "C" {
__declspec(dllimport) LONG __stdcall CompareFileTime(const FILETIME *, const FILETIME *);
__declspec(dllimport) BOOL __stdcall CopyFileA(LPCSTR, LPCSTR, BOOL);
__declspec(dllimport) BOOL __stdcall CopyFileW(LPCWSTR, LPCWSTR, BOOL);
__declspec(dllimport) BOOL __stdcall CreateDirectoryA(LPCSTR, SECURITY_ATTRIBUTES *);
__declspec(dllimport) BOOL __stdcall CreateDirectoryW(LPCWSTR, SECURITY_ATTRIBUTES *);
__declspec(dllimport) BOOL __stdcall DeleteFileA(LPCSTR);
__declspec(dllimport) BOOL __stdcall DeleteFileW(LPCWSTR);
__declspec(dllimport) BOOL __stdcall FileTimeToSystemTime(const FILETIME *, SYSTEMTIME *);
__declspec(dllimport) BOOL __stdcall FindClose(HANDLE);
__declspec(dllimport) HANDLE __stdcall FindFirstFileA(LPCSTR, WIN32_FIND_DATAA *);
__declspec(dllimport) HANDLE __stdcall FindFirstFileW(LPCWSTR, WIN32_FIND_DATAW *);
__declspec(dllimport) BOOL __stdcall FindNextFileA(HANDLE, WIN32_FIND_DATAA *);
__declspec(dllimport) BOOL __stdcall FindNextFileW(HANDLE, WIN32_FIND_DATAW *);
__declspec(dllimport) DWORD __stdcall GetCurrentDirectoryA(DWORD, LPSTR);
__declspec(dllimport) DWORD __stdcall GetCurrentDirectoryW(DWORD, WCHAR *);
__declspec(dllimport) BOOL __stdcall GetDiskFreeSpaceExA(LPCSTR, ULARGE_INTEGER *, ULARGE_INTEGER *, ULARGE_INTEGER *);
__declspec(dllimport) BOOL __stdcall GetDiskFreeSpaceExW(LPCWSTR, ULARGE_INTEGER *, ULARGE_INTEGER *, ULARGE_INTEGER *);
__declspec(dllimport) DWORD __stdcall GetFileAttributesW(LPCWSTR);
__declspec(dllimport) DWORD __stdcall GetFileSize(HANDLE, LPDWORD);
__declspec(dllimport) BOOL __stdcall GetFileTime(HANDLE, FILETIME *, FILETIME *, FILETIME *);
__declspec(dllimport) HANDLE __stdcall LocalFree(HANDLE);
__declspec(dllimport) BOOL __stdcall MoveFileA(LPCSTR, LPCSTR);
__declspec(dllimport) BOOL __stdcall MoveFileW(LPCWSTR, LPCWSTR);
__declspec(dllimport) BOOL __stdcall RemoveDirectoryA(LPCSTR);
__declspec(dllimport) BOOL __stdcall RemoveDirectoryW(LPCWSTR);
__declspec(dllimport) BOOL __stdcall SetCurrentDirectoryA(LPCSTR);
__declspec(dllimport) BOOL __stdcall SetCurrentDirectoryW(LPCWSTR);
__declspec(dllimport) BOOL __stdcall SetEndOfFile(HANDLE);
__declspec(dllimport) BOOL __stdcall SetFileAttributesA(LPCSTR, DWORD);
__declspec(dllimport) BOOL __stdcall SetFileAttributesW(LPCWSTR, DWORD);
__declspec(dllimport) DWORD __stdcall SetFilePointer(HANDLE, LONG, LONG *, DWORD);
__declspec(dllimport) BOOL __stdcall SystemTimeToTzSpecificLocalTime(void *, SYSTEMTIME *, SYSTEMTIME *);
__declspec(dllimport) BOOL __stdcall WriteFile(HANDLE, LPCVOID, DWORD, LPDWORD, struct _OVERLAPPED *);
__declspec(dllimport) LONG __stdcall SHGetFolderPathW(HWND, int, HANDLE, DWORD, WCHAR *);
__declspec(dllimport) BOOL __stdcall AllocateAndInitializeSid(SID_IDENTIFIER_AUTHORITY *, BYTE, DWORD, DWORD, DWORD,
                                                              DWORD, DWORD, DWORD, DWORD, DWORD, void **);
__declspec(dllimport) void *__stdcall FreeSid(void *);
__declspec(dllimport) DWORD __stdcall SetEntriesInAclW(DWORD, EXPLICIT_ACCESSW *, void *, void **);
__declspec(dllimport) DWORD __stdcall SetNamedSecurityInfoW(WCHAR *, DWORD, DWORD, void *, void *, void *, void *);
}

#endif // CAMPAIGN_CORE_WINDOWS_FILES_H
