// windows_types.h -- the Win32 types and constants that the program's calls to Windows need
#ifndef CAMPAIGN_CORE_WINDOWS_TYPES_H
#define CAMPAIGN_CORE_WINDOWS_TYPES_H

typedef int BOOL;
typedef unsigned int UINT;
typedef long LONG;
typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef unsigned char BYTE;
typedef char CHAR;
typedef unsigned short WCHAR;
typedef void *LPVOID;
typedef const void *LPCVOID;
typedef CHAR *LPSTR;
typedef const CHAR *LPCSTR;
typedef const WCHAR *LPCWSTR;
typedef BYTE *LPBYTE;
typedef DWORD *LPDWORD;
typedef void *HANDLE;
typedef struct HKEY__ *HKEY, **PHKEY;
typedef struct HWND__ *HWND;
typedef struct HINSTANCE__ *HINSTANCE, *HMODULE;

struct SYSTEM_INFO {
    union {
        DWORD dwOemId;
        struct {
            WORD wProcessorArchitecture;
            WORD wReserved;
        };
    };
    DWORD dwPageSize;
    LPVOID lpMinimumApplicationAddress;
    LPVOID lpMaximumApplicationAddress;
    DWORD dwActiveProcessorMask;
    DWORD dwNumberOfProcessors;
    DWORD dwProcessorType;
    DWORD dwAllocationGranularity;
    WORD wProcessorLevel;
    WORD wProcessorRevision;
};

#define HKEY_LOCAL_MACHINE ((HKEY)(LONG)0x80000002)
#define ERROR_SUCCESS 0L
#define REG_DWORD 4
#define PROCESSOR_ARCHITECTURE_INTEL 0

#endif // CAMPAIGN_CORE_WINDOWS_TYPES_H
