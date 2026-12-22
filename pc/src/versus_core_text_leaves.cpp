// versus_core_text_leaves.cpp -- small members of the string and array classes that the link
// calls with the object in a register
#include "versus_build.h"
#include "unreal_types.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FString {
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    const TCHAR *operator*() const { return Num() ? Data : L""; }
    __declspec(noinline) void Empty();
    __declspec(noinline) UBOOL operator==(const TCHAR *Other) const;
};

// FString::Empty: frees the text.
void FString::Empty()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// FString::operator==: compares without regard to case.
UBOOL FString::operator==(const TCHAR *Other) const
{
    return appStricmp(**this, Other) == 0;
}

// Scaffolding for the link, not part of the unit.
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
