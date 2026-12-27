/* base_module.h -- the ATL base module: the program image and the modules it takes resources from */
#ifndef VERSUS_LIB_ATL_BASE_MODULE_H
#define VERSUS_LIB_ATL_BASE_MODULE_H

#include "critical_section.h"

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

#endif
