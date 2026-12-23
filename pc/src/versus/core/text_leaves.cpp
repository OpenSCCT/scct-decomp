// text_leaves.cpp -- small members of the string and array classes that the link
// calls with the object in a register
#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "containers.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

// FString::Empty: frees the text.
__declspec(noinline) void FString::Empty()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// FString::operator==: compares without regard to case.
__declspec(noinline) UBOOL FString::operator==(const TCHAR *Other) const
{
    return appStricmp(**this, Other) == 0;
}

// Scaffolding for the link, not part of the units.
FString *MakeString();
void Escape(void *);
extern const TCHAR SomeText[];
UBOOL Driver_f720()
{
    Escape(&GMalloc);
    FString *A = MakeString();
    A->Empty();
    A[1].Empty();
    Escape(A);
    return *MakeString() == SomeText;
}
