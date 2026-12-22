// versus_system_exec.cpp -- USystem's console commands
#define SYSTEM_OBJECT_COPIES
#include "versus_system_object.h"
#include "versus_app_memzero.h"

typedef void *HINSTANCE;
typedef void *HWND;

struct MEMORYSTATUS {
    DWORD dwLength;
    DWORD dwMemoryLoad;
    DWORD dwTotalPhys;
    DWORD dwAvailPhys;
    DWORD dwTotalPageFile;
    DWORD dwAvailPageFile;
    DWORD dwTotalVirtual;
    DWORD dwAvailVirtual;
};

extern "C" {
void *__cdecl _alloca(unsigned int Size);
__declspec(dllimport) void __stdcall GlobalMemoryStatus(MEMORYSTATUS *Status);
__declspec(dllimport) void __stdcall PostQuitMessage(int ExitCode);
__declspec(dllimport) void __cdecl qsort(void *Base, unsigned int Count, unsigned int Size,
    int (__cdecl *Compare)(const void *, const void *));
}
// Entry points of the system that the Unicode layer fills in.
extern DWORD (__stdcall *GetModuleFileNamePtr)(HINSTANCE Module, TCHAR *Filename, DWORD Size);
extern HINSTANCE (__stdcall *ShellExecutePtr)(HWND Window, const TCHAR *Operation,
    const TCHAR *File, const TCHAR *Parameters, const TCHAR *Directory, INT ShowCmd);

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;
inline void *appMalloc(DWORD Count, const TCHAR *Tag) { return GMalloc->Malloc(Count, Tag); }

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event) = 0;
    virtual void Flush() = 0;

    void Log(const TCHAR *Text);
    void Logf(const TCHAR *Format, ...);
};

class FFileManager {
public:
    virtual void VirtualSlot0() = 0;
    virtual void VirtualSlot1() = 0;
    virtual void VirtualSlot2() = 0;
    virtual void VirtualSlot3() = 0;
    virtual void VirtualSlot4() = 0;
    virtual void VirtualSlot5() = 0;
    virtual void VirtualSlot6() = 0;
    virtual void VirtualSlot7() = 0;
    virtual void VirtualSlot8() = 0;
    virtual void VirtualSlot9() = 0;
    virtual void VirtualSlot10() = 0;
    virtual void VirtualSlot11() = 0;
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories) = 0;
};
extern FFileManager *GFileManager;

class FConfigCache {
public:
    virtual void VirtualSlot0() = 0;
    virtual void VirtualSlot1() = 0;
    virtual void VirtualSlot2() = 0;
    virtual void VirtualSlot3() = 0;
    virtual void VirtualSlot4() = 0;
    virtual void VirtualSlot5() = 0;
    virtual void VirtualSlot6() = 0;
    virtual void VirtualSlot7() = 0;
    virtual void VirtualSlot8() = 0;
    virtual void VirtualSlot9() = 0;
    virtual void VirtualSlot10() = 0;
    virtual void Flush(UBOOL Read, const TCHAR *Filename = 0) = 0;
    virtual void VirtualSlot12() = 0;
    virtual void VirtualSlot13() = 0;
    virtual void VirtualSlot14() = 0;
    virtual void VirtualSlot15() = 0;
    virtual void Dump(FOutputDevice &Ar) = 0;
};
extern FConfigCache *GConfig;

extern UBOOL GIsRequestingExit;

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
const TCHAR *appBaseDir();
// 0xd560: the order of two strings, for qsort.
int __cdecl CompareStrings(const void *A, const void *B);

enum { SW_SHOWNORMAL = 1 };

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
        // FAKEMATCH: the original reserves stack in a branch the compiler removes (the frame shows
        // it, the code does not); most likely the conversion of a text for the ANSI entry point.
        if (0)
            _alloca(sizeof(Filename));
        ShellExecutePtr(0, L"open", L"unrealtournament.exe", Cmd, appBaseDir(), SW_SHOWNORMAL);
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
            List[i] = &Directories.Data[i];
        qsort(List, Num, sizeof(List[0]), CompareStrings);
        for (i = 0; i < Num; i++)
            Ar.Logf(L"[%s]", *List[i]);
        Num = Files.ArrayNum;
        for (i = 0; i < Files.ArrayNum; i++)
            List[i] = &Files.Data[i];
        qsort(List, Num, sizeof(List[0]), CompareStrings);
        for (i = 0; i < Num; i++)
            Ar.Logf(L"%s", *List[i]);
        return 1;
    } else {
        return 0;
    }
}
