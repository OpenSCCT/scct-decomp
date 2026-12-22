// versus_unnamed_worker_397bf0_constructor.cpp -- construction of the static object at 0x397bf0
//
// Nothing in the executable names its class; see versus_unnamed_worker_397bf0.cpp for the
// destructor. The names are placeholders.
#include "versus_static_mesh_arrays.h"

class FString : public TArray<TCHAR> {
public:
    FString() {}
    ~FString();                                 // RVA 0x48b0
    FString &operator=(const TCHAR *Other);     // RVA 0x4750
};

struct CRITICAL_SECTION {
    BYTE unk_0[0x18];
};

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION *);

#define INVALID_HANDLE_VALUE ((void *)-1)

struct FElement_14 { BYTE unk_0[0x14]; };
struct FElement_4c { BYTE unk_0[0x4c]; };

class FUnnamedWorker_397bf0 {
public:
    FUnnamedWorker_397bf0();

    FString             unk_0;
    void               *unk_c;
    void               *unk_10;
    TArray<FString>     unk_14;
    TArray<FElement_14> unk_20;
    TArray<FElement_4c> unk_2c;
    BYTE                unk_38[0x13c - 0x38];
    CRITICAL_SECTION    unk_13c;
};

// FUnnamedWorker_397bf0::FUnnamedWorker_397bf0
FUnnamedWorker_397bf0::FUnnamedWorker_397bf0()
{
    unk_0 = L"";
    unk_c = unk_10 = INVALID_HANDLE_VALUE;
    unk_14.Empty(0);
    InitializeCriticalSection(&unk_13c);
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Place) { return Place; }
void Driver_Construct(void *First, void *Second)
{
    new (First) FUnnamedWorker_397bf0;
    new (Second) FUnnamedWorker_397bf0;
}
