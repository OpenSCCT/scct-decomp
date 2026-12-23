/* critical_section.h -- ATL critical section wrapper */
#ifndef VERSUS_LIB_ATL_CRITICAL_SECTION_H
#define VERSUS_LIB_ATL_CRITICAL_SECTION_H

#include "../../core/windows_critical_section.h"
#include "../../../campaign_import_GUID.h"

extern "C" {
__declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION *section);
__declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION *section);
}

class CComCriticalSection {
public:
    CComCriticalSection();
    long Init();
    long Lock();
    long Unlock() {
        LeaveCriticalSection(&Section);
        return 0;
    }
    long Term() {
        DeleteCriticalSection(&Section);
        return 0;
    }

    CRITICAL_SECTION Section;
};

/* The start of the program image, which the linker defines. */
extern "C" int __ImageBase;

/* Identifies the version of the library in the module structure. */
extern const GUID GUID_ATLVer70;

#endif
