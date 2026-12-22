/* versus_atl_critical_section.cpp -- ATL critical section calls that turn an exception into a result */
#include "versus_atl_critical_section.h"

extern "C" {
unsigned long __cdecl _exception_code(void);
__declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION *section);
__declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION *section);
}

const unsigned long STATUS_NO_MEMORY = 0xC0000017;
const long E_OUTOFMEMORY = 0x8007000E;
const long E_FAIL = 0x80004005;

/* CComCriticalSection::Lock -- entering can raise an exception when memory runs out */
long CComCriticalSection::Lock()
{
    long result = 0;

    __try {
        EnterCriticalSection(&Section);
    } __except (1) {
        result = _exception_code() == STATUS_NO_MEMORY ? E_OUTOFMEMORY : E_FAIL;
    }
    return result;
}

/* CComCriticalSection::Init */
long CComCriticalSection::Init()
{
    long result = 0;

    __try {
        InitializeCriticalSection(&Section);
    } __except (1) {
        result = _exception_code() == STATUS_NO_MEMORY ? E_OUTOFMEMORY : E_FAIL;
    }
    return result;
}
