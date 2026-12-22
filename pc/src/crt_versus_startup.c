/* crt_versus_startup.c -- program entry point: prepares the C runtime and calls WinMain */

typedef struct {
    unsigned short e_magic;
    unsigned short unk_2[29];
    long e_lfanew;
} DosHeader;

typedef struct {
    unsigned long VirtualAddress;
    unsigned long Size;
} DataDirectory;

typedef struct {
    unsigned short Magic;
    unsigned char unk_2[0x5a];
    unsigned long NumberOfRvaAndSizes;
    DataDirectory DataDirectory[16];
} OptionalHeader32;

typedef struct {
    unsigned short Magic;
    unsigned char unk_2[0x6a];
    unsigned long NumberOfRvaAndSizes;
    DataDirectory DataDirectory[16];
} OptionalHeader64;

typedef struct {
    unsigned long Signature;
    unsigned char unk_4[0x14];
    union {
        OptionalHeader32 Header32;
        OptionalHeader64 Header64;
    } Optional;
} NtHeaders;

typedef struct {
    unsigned long cb;
    char *lpReserved;
    char *lpDesktop;
    char *lpTitle;
    unsigned long dwX;
    unsigned long dwY;
    unsigned long dwXSize;
    unsigned long dwYSize;
    unsigned long dwXCountChars;
    unsigned long dwYCountChars;
    unsigned long dwFillAttribute;
    unsigned long dwFlags;
    unsigned short wShowWindow;
    unsigned short cbReserved2;
    unsigned char *lpReserved2;
    void *hStdInput;
    void *hStdOutput;
    void *hStdError;
} StartupInfo;

typedef struct {
    int newmode;
} StartupSettings;

typedef struct {
    void *Exception;
    void *Context;
} ExceptionPointers;

typedef void (__cdecl *Initializer)(void);
typedef void (__cdecl *ExitCallback)(void);

extern unsigned long __cdecl _exception_code(void);
extern void *__cdecl _exception_info(void);

__declspec(dllimport) void *__stdcall GetModuleHandleA(const char *name);
__declspec(dllimport) void __stdcall GetStartupInfoA(StartupInfo *info);
__declspec(dllimport) void __cdecl __set_app_type(int type);
__declspec(dllimport) int *__cdecl __p__fmode(void);
__declspec(dllimport) int *__cdecl __p__commode(void);
__declspec(dllimport) void __cdecl __setusermatherr(int (__cdecl *handler)(void *exception));
__declspec(dllimport) int __cdecl __getmainargs(int *argc, char ***argv, char ***envp,
                                                int expandWildcards, StartupSettings *settings);
__declspec(dllimport) __declspec(noreturn) void __cdecl exit(int code);
__declspec(dllimport) __declspec(noreturn) void __cdecl _exit(int code);
__declspec(dllimport) void __cdecl _cexit(void);
__declspec(dllimport) void __cdecl _c_exit(void);
__declspec(dllimport) extern int _adjust_fdiv;
__declspec(dllimport) extern unsigned char *_acmdln;

extern int __cdecl _XcptFilter(unsigned long code, ExceptionPointers *pointers);
extern void __cdecl _amsg_exit(int message);
extern void __cdecl _initterm(Initializer *begin, Initializer *end);
extern int __cdecl atexit(ExitCallback callback);
extern void __cdecl _RTC_Initialize(void);
extern void __cdecl _RTC_Terminate(void);
extern int __cdecl _matherr(void *exception);
extern int __cdecl _setargv(void);
extern void __cdecl _setdefaultprecision(void);
extern int __stdcall WinMain(void *instance, void *previous, char *commandLine, int show);

extern int _fmode;
extern int _commode;
extern int _dowildcard;
extern int _newmode;
extern int __defaultmatherr;
extern int _adjust_fdiv_copy;
extern ExitCallback *__onexitbegin;
extern ExitCallback *__onexitend;
extern Initializer __xi_a[];
extern Initializer __xi_z[];
extern Initializer __xc_a[];
extern Initializer __xc_z[];

/* check_managed_app: tells whether the program carries a common language runtime header. */
static __forceinline int check_managed_app(void) {
    DosHeader *dos = (DosHeader *)GetModuleHandleA(0);
    NtHeaders *nt;

    if (dos->e_magic != 0x5a4d) {
        return 0;
    }
    nt = (NtHeaders *)((char *)dos + dos->e_lfanew);
    if (nt->Signature != 0x4550) {
        return 0;
    }
    switch (nt->Optional.Header32.Magic) {
    case 0x10b:
        if (nt->Optional.Header32.NumberOfRvaAndSizes <= 14) {
            return 0;
        }
        return nt->Optional.Header32.DataDirectory[14].VirtualAddress != 0;
    case 0x20b:
        if (nt->Optional.Header64.NumberOfRvaAndSizes <= 14) {
            return 0;
        }
        return nt->Optional.Header64.DataDirectory[14].VirtualAddress != 0;
    }
    return 0;
}

/* WinMainCRTStartup */
int __cdecl WinMainCRTStartup(void) {
    int argc;
    char **argv;
    char **envp;
    StartupSettings settings;
    int status;
    int managed;
    unsigned char *commandLine;
    StartupInfo info;
    int exitCode;

    managed = check_managed_app();
    __try {
        __set_app_type(2);
        __onexitbegin = __onexitend = (ExitCallback *)-1;
        *__p__fmode() = _fmode;
        *__p__commode() = _commode;
        _adjust_fdiv_copy = _adjust_fdiv;
        _RTC_Initialize();
        _setargv();
        if (!__defaultmatherr) {
            __setusermatherr(_matherr);
        }
        _setdefaultprecision();
        _initterm(__xi_a, __xi_z);
        atexit(_RTC_Terminate);
        settings.newmode = _newmode;
        status = __getmainargs(&argc, &argv, &envp, _dowildcard, &settings);
        if (status < 0) {
            _amsg_exit(8);
        }
        _initterm(__xc_a, __xc_z);
        commandLine = _acmdln;
        if (*commandLine == '"') {
            while (*++commandLine != '\0' && *commandLine != '"') {
            }
            if (*commandLine == '"') {
                commandLine++;
            }
        } else {
            while (*commandLine > ' ') {
                commandLine++;
            }
        }
        while (*commandLine != '\0' && *commandLine <= ' ') {
            commandLine++;
        }
        info.dwFlags = 0;
        GetStartupInfoA(&info);
        exitCode = WinMain(GetModuleHandleA(0), 0, (char *)commandLine,
                           info.dwFlags & 1 ? info.wShowWindow : 10);
        if (!managed) {
            exit(exitCode);
        }
        _cexit();
    } __except (_XcptFilter(_exception_code(), (ExceptionPointers *)_exception_info())) {
        exitCode = _exception_code();
        if (!managed) {
            _exit(exitCode);
        }
        _c_exit();
    }
    return exitCode;
}
