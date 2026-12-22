// versus_unnamed_worker_397bf0.cpp -- a static object with two handles, a lock and three arrays
//
// Nothing in the executable names the class of the static object at RVA 0x397bf0. It sits between
// the UNIAudio subsystem and its voice code. The names are placeholders.
#include "versus_member_array_types.h"

struct CRITICAL_SECTION {
    BYTE unk_0[0x18];
};

extern "C" {
__declspec(dllimport) int __stdcall CloseHandle(void *Object);
__declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION *Section);
}

#define INVALID_HANDLE_VALUE ((void *)-1)

struct FElement_4c { BYTE unk_0[0x4c]; };


class FUnnamedWorker_397bf0 {
public:
    FUnnamedWorker_397bf0();
    ~FUnnamedWorker_397bf0();

    FString             unk_0;
    void               *unk_c;
    void               *unk_10;
    TArray<FString>     unk_14;
    TArray<FElement_14> unk_20;
    TArray<FElement_4c> unk_2c;
    BYTE                unk_38[0x13c - 0x38];
    CRITICAL_SECTION    unk_13c;
};

// FUnnamedWorker_397bf0::~FUnnamedWorker_397bf0
FUnnamedWorker_397bf0::~FUnnamedWorker_397bf0()
{
    if (unk_10 != INVALID_HANDLE_VALUE)
        CloseHandle(unk_10);
    unk_10 = INVALID_HANDLE_VALUE;
    if (unk_c != INVALID_HANDLE_VALUE)
        CloseHandle(unk_c);
    unk_c = INVALID_HANDLE_VALUE;
    DeleteCriticalSection(&unk_13c);
}

// Scaffolding for the link, not part of the unit.
void Driver_Worker(FUnnamedWorker_397bf0 *First, FUnnamedWorker_397bf0 *Second)
{
    First->~FUnnamedWorker_397bf0();
    Second->~FUnnamedWorker_397bf0();
}
