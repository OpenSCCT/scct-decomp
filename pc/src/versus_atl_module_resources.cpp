/* versus_atl_module_resources.cpp -- ATL base module: the resource modules of the program and the
 * critical section that guards them */

#include "versus_atl_critical_section.h"

struct OSVERSIONINFO {
    unsigned long dwOSVersionInfoSize;
    unsigned long dwMajorVersion;
    unsigned long dwMinorVersion;
    unsigned long dwBuildNumber;
    unsigned long dwPlatformId;
    char szCSDVersion[128];
};

extern "C" {
void *__cdecl memset(void *destination, int value, unsigned int size);
void __cdecl free(void *block);
__declspec(dllimport) int __stdcall GetVersionExA(OSVERSIONINFO *version);
extern int __ImageBase;
}

/* Growing array of module handles. */
class CModuleArray {
public:
    CModuleArray() : Data(0), Size(0), AllocSize(0) {}
    ~CModuleArray() { RemoveAll(); }
    void RemoveAll();

    void **Data;
    int Size;
    int AllocSize;
};

/* Holds a critical section for the life of a scope. */
class CComCritSecLock {
public:
    CComCritSecLock(CComCriticalSection &section) : Section(section), bLocked(false) {}
    ~CComCritSecLock();
    long Lock();

private:
    CComCriticalSection &Section;
    bool bLocked;
};

struct ATL_BASE_MODULE {
    ATL_BASE_MODULE();
    ~ATL_BASE_MODULE();

    unsigned int cbSize;
    void *hInst;
    void *hInstResource;
    bool bNT5orWin98;
    unsigned long dwAtlBuildVer;
    const GUID *pguidVer;
    CComCriticalSection ResourceSection;
    CModuleArray ResourceInstances;
};

class CAtlBaseModule : public ATL_BASE_MODULE {
public:
    CAtlBaseModule();
    void *GetHInstanceAt(int index);

    static bool bInitFailed;
};

/* CModuleArray::RemoveAll */
void CModuleArray::RemoveAll()
{
    if (Data) {
        free(Data);
        Data = 0;
    }
    Size = 0;
    AllocSize = 0;
}

/* CComCriticalSection::CComCriticalSection */
CComCriticalSection::CComCriticalSection()
{
    memset(&Section, 0, sizeof(CRITICAL_SECTION));
}

/* CComCritSecLock::Lock */
long CComCritSecLock::Lock()
{
    long result = Section.Lock();

    if (result < 0) {
        return result;
    }
    bLocked = true;
    return 0;
}

/* CComCritSecLock::~CComCritSecLock */
CComCritSecLock::~CComCritSecLock()
{
    if (bLocked) {
        Section.Unlock();
        bLocked = false;
    }
}

/* ATL_BASE_MODULE::ATL_BASE_MODULE */
ATL_BASE_MODULE::ATL_BASE_MODULE()
{
}

/* ATL_BASE_MODULE::~ATL_BASE_MODULE */
ATL_BASE_MODULE::~ATL_BASE_MODULE()
{
    ResourceSection.Term();
}

/* CAtlBaseModule::GetHInstanceAt -- a resource module by index; the last one is the main module */
void *CAtlBaseModule::GetHInstanceAt(int index)
{
    CComCritSecLock lock(ResourceSection);

    if (lock.Lock() < 0) {
        return 0;
    }
    if (index > ResourceInstances.Size || index < 0) {
        return 0;
    }
    if (index == ResourceInstances.Size) {
        return hInstResource;
    }
    return ResourceInstances.Data[index];
}

/* CAtlBaseModule::CAtlBaseModule */
CAtlBaseModule::CAtlBaseModule()
{
    OSVERSIONINFO version;

    cbSize = sizeof(ATL_BASE_MODULE);
    bNT5orWin98 = false;
    hInst = hInstResource = &__ImageBase;
    memset(&version, 0, sizeof(version));
    version.dwOSVersionInfoSize = sizeof(version);
    GetVersionExA(&version);
    if (version.dwPlatformId == 2) {
        if (version.dwMajorVersion >= 5) {
            bNT5orWin98 = true;
        }
    } else if (version.dwPlatformId == 1) {
        if (version.dwMajorVersion > 4 ||
            (version.dwMajorVersion == 4 && version.dwMinorVersion > 0)) {
            bNT5orWin98 = true;
        }
    }
    dwAtlBuildVer = 0x700;
    pguidVer = &GUID_ATLVer70;
    if (ResourceSection.Init() < 0) {
        bInitFailed = true;
    }
}
