// multi_gpu.cpp -- several graphics cards that take turns with the frames
#include "../core/memory_allocator.h"
#include "multi_gpu.h"

// FD3DMultiGpuAti::GetCount: asks the driver's library how many cards there are. The name is invented.
INT FD3DMultiGpuAti::GetCount()
{
    HMODULE Module = LoadLibraryW(L"ATIMVPD.DLL");
    if (!Module)
        return 1;
    INT (__cdecl *QueryCount)() = (INT (__cdecl *)())GetProcAddress(Module, "AtiQueryMvpuCount");
    if (!QueryCount)
        return 1;
    INT Count = QueryCount();
    FreeLibrary(Module);
    return Count;
}

// FD3DMultiGpuAti::Enable: the cards always take turns. The name is invented.
bool FD3DMultiGpuAti::Enable()
{
    return true;
}

// FD3DMultiGpuNvidia::FD3DMultiGpuNvidia: finds the functions of the driver's control panel.
FD3DMultiGpuNvidia::FD3DMultiGpuNvidia() : Failed(false), Mode(0)
{
    Module = LoadLibraryW(L"NVCPL.DLL");
    if (Module) {
        GetData = (INT (__cdecl *)(INT, INT *))GetProcAddress(Module, "NvCplGetDataInt");
        SetData = (INT (__cdecl *)(INT, INT))GetProcAddress(Module, "NvCplSetDataInt");
        if (!GetData || !SetData)
            Fail();
    } else {
        Fail();
    }
}

// FD3DMultiGpuNvidia::~FD3DMultiGpuNvidia: gives the driver its old setting back.
FD3DMultiGpuNvidia::~FD3DMultiGpuNvidia()
{
    if (!Failed && Mode && !(Mode & 1))
        SetData(9, Mode & ~0x10000000);
    if (Module)
        FreeLibrary(Module);
}

// FD3DMultiGpuNvidia::GetCount: asks the driver how many cards there are. The name is invented.
INT FD3DMultiGpuNvidia::GetCount()
{
    if (Failed)
        return 1;
    INT Count;
    if (!GetData(8, &Count) || !Count) {
        Fail();
        return 1;
    }
    if (!GetData(9, &Mode) || !(Mode & 0x10000000)) {
        Fail();
        return 1;
    }
    return Count;
}

// FD3DMultiGpuNvidia::Enable: makes the cards take turns with whole frames. The name is invented.
bool FD3DMultiGpuNvidia::Enable()
{
    if (Failed)
        return false;
    if (!(Mode & 1) && !SetData(9, 1)) {
        Fail();
        return false;
    }
    return true;
}
