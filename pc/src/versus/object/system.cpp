// system.cpp -- the USystem destructor
#include "system_object.h"
#include "object_unmerged.h"
#include "../core/memory_operators.h"
#include "object_destroy.h"
#include "../core/app_memzero.h"
#include "../core/debug_log.h"
#include "../core/memory_allocator.h"
#include "../core/config_cache.h"
#include "../core/core_globals.h"
#include "../core/windows_system_types.h"
#include "../core/file_manager.h"
#include "subsystem_construct.h"

typedef struct HINSTANCE__ *HINSTANCE;
typedef struct HWND__ *HWND;

extern "C" {
void *__cdecl _alloca(unsigned int Size);
__declspec(dllimport) void __stdcall GlobalMemoryStatus(MEMORYSTATUS *Status);
__declspec(dllimport) void __stdcall PostQuitMessage(int ExitCode);
__declspec(dllimport) void __cdecl qsort(void *Base, unsigned int Count, unsigned int Size,
    int (__cdecl *Compare)(const void *, const void *));
__declspec(dllimport) HINSTANCE __stdcall ShellExecuteA(HWND Window, const ANSICHAR *Operation,
    const ANSICHAR *File, const ANSICHAR *Parameters, const ANSICHAR *Directory, INT ShowCmd);
}
// Entry points of the system that the Unicode layer fills in.
extern DWORD (__stdcall *GetModuleFileNamePtr)(HINSTANCE Module, TCHAR *Filename, DWORD Size);
extern HINSTANCE (__stdcall *ShellExecutePtr)(HWND Window, const TCHAR *Operation,
    const TCHAR *File, const TCHAR *Parameters, const TCHAR *Directory, INT ShowCmd);

// The program runs on Unicode systems only: the ANSI half of a call leaves no code, but its _alloca
// still gives the function a frame pointer.
#define GUnicodeOS 1
INT winGetSizeANSI(const TCHAR *Str);
ANSICHAR *winToANSI(ANSICHAR *ACh, const TCHAR *InUCh, INT Count);
#define TCHAR_TO_ANSI(str) winToANSI((ANSICHAR *)_alloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))
#define TCHAR_CALL_OS(funcW, funcA) (GUnicodeOS ? (funcW) : (funcA))

inline void *appMalloc(DWORD Count, const TCHAR *Tag) { return GMalloc->Malloc(Count, Tag); }

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
const TCHAR *appBaseDir();
// 0xd560: the order of two strings, for qsort.
int __cdecl CompareStrings(const void *A, const void *B);

enum { SW_SHOWNORMAL = 1 };

inline void *operator new(unsigned int, void *Storage) { return Storage; }

inline USystem::USystem() {}

// USystem::~USystem
USystem::~USystem()
{
    ConditionalDestroy();
}

// USystem::Exec: the commands the core itself understands.
UBOOL USystem::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if (ParseCommand(&Cmd, L"MEMSTAT")) {
        MEMORYSTATUS Status;
        Status.dwLength = sizeof(Status);
        GlobalMemoryStatus(&Status);
        Ar.Logf(L"Memory available: Phys=%iK/%iK Pagef=%iK/%iK Virt=%iK/%iK",
                Status.dwAvailPhys / 1024, Status.dwTotalPhys / 1024,
                Status.dwAvailPageFile / 1024, Status.dwTotalPageFile / 1024,
                Status.dwAvailVirtual / 1024, Status.dwTotalVirtual / 1024);
        Ar.Logf(L"Memory load = %i%%", Status.dwMemoryLoad);
        return 1;
    } else if (ParseCommand(&Cmd, L"CONFIGHASH")) {
        GConfig->Dump(Ar);
        return 1;
    } else if (ParseCommand(&Cmd, L"EXIT") || ParseCommand(&Cmd, L"QUIT")) {
        Ar.Log(L"Closing by request");
        PostQuitMessage(0);
        GIsRequestingExit = 1;
        return 1;
    } else if (ParseCommand(&Cmd, L"RELAUNCH")) {
        TCHAR Filename[256];
        GConfig->Flush(0);
        GetModuleFileNamePtr(0, Filename, 256);
        DebugLogf(L"GetModuleFileName returned %s", Filename);
        TCHAR_CALL_OS(ShellExecutePtr(0, L"open", L"unrealtournament.exe", Cmd, appBaseDir(), SW_SHOWNORMAL),
                      ShellExecuteA(0, "open", "unrealtournament.exe", TCHAR_TO_ANSI(Cmd),
                                    TCHAR_TO_ANSI(appBaseDir()), SW_SHOWNORMAL));
        PostQuitMessage(0);
        GIsRequestingExit = 1;
        return 1;
    } else if (ParseCommand(&Cmd, L"DEBUG")) {
        if (ParseCommand(&Cmd, L"CRASH")) {
            return 1;
        } else if (ParseCommand(&Cmd, L"GPF")) {
            Ar.Log(L"Unreal crashing with voluntary GPF");
            *(INT *)0 = 123;
            return 1;
        } else if (ParseCommand(&Cmd, L"RECURSE")) {
            Ar.Logf(L"Recursing");
            return 1;
        } else if (ParseCommand(&Cmd, L"EATMEM")) {
            Ar.Log(L"Eating up all available memory");
            for (;;) {
                void *Eaten = appMalloc(65536, L"EatMem");
                appMemzero(Eaten, 65536);
            }
        } else {
            return 0;
        }
    } else if (ParseCommand(&Cmd, L"DIR")) {
        TArray<FString> Files = GFileManager->FindFiles(Cmd, 1, 0);
        TArray<FString> Directories = GFileManager->FindFiles(Cmd, 0, 1);
        FString *List[512];
        INT i;
        INT Num = Directories.ArrayNum;
        for (i = 0; i < Directories.ArrayNum; i++)
            List[i] = &Directories(i);
        qsort(List, Num, sizeof(List[0]), CompareStrings);
        for (i = 0; i < Num; i++)
            Ar.Logf(L"[%s]", *List[i]);
        Num = Files.ArrayNum;
        for (i = 0; i < Files.ArrayNum; i++)
            List[i] = &Files(i);
        qsort(List, Num, sizeof(List[0]), CompareStrings);
        for (i = 0; i < Num; i++)
            Ar.Logf(L"%s", *List[i]);
        return 1;
    } else {
        return 0;
    }
}

// 0x3e430: PlaceSystem
void PlaceSystem(void *Storage)
{
    ::new(Storage) USystem;
}
