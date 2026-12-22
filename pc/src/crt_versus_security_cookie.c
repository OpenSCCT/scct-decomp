/* crt_versus_security_cookie.c -- buffer overrun check of the static C runtime: the cookie and
   what happens when it was overwritten */

typedef struct {
    unsigned long LowPart;
    long HighPart;
} LargeInteger;

typedef struct {
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
} FileTime;

__declspec(dllimport) void __stdcall GetSystemTimeAsFileTime(FileTime *time);
__declspec(dllimport) unsigned long __stdcall GetCurrentProcessId(void);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
__declspec(dllimport) unsigned long __stdcall GetTickCount(void);
__declspec(dllimport) int __stdcall QueryPerformanceCounter(LargeInteger *count);
__declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned int code);

void __cdecl __security_error_handler(int code, void *data);

extern unsigned long __security_cookie;

/* report_failure: tells the security error handler of the overrun and ends the process. */
void __cdecl report_failure(void) {
    __try {
        __security_error_handler(1, 0);
    } __except (1) {
    }
    ExitProcess(3);
}

/* __security_init_cookie: makes a cookie of the time, the process, the thread and the counters. */
void __cdecl __security_init_cookie(void) {
    FileTime time;
    LargeInteger count;
    unsigned long cookie;

    GetSystemTimeAsFileTime(&time);
    cookie = time.dwLowDateTime ^ time.dwHighDateTime;
    cookie ^= GetCurrentProcessId();
    cookie ^= GetCurrentThreadId();
    cookie ^= GetTickCount();
    QueryPerformanceCounter(&count);
    cookie ^= count.LowPart ^ count.HighPart;
    if (cookie != 0) {
        __security_cookie = cookie;
    } else {
        __security_cookie = 0xbb40e64e;
    }
}
