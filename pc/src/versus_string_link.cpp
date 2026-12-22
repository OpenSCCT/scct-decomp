// versus_string_link.cpp -- the engine's string class, linked in as context
//
// The companion of versus_core_link.cpp for FString: never a unit of its own, only ltcg_context.
// The bodies follow the units in versus_vd1_item_0005.cpp, versus_ltcg1_item_9001.cpp and
// versus_fstring_printf.cpp, without the TArray base those spell out. versus_string_users.cpp holds
// all but operator=(const TCHAR *) to the ordinary convention, as retail does.

#include <stdarg.h>

typedef int INT;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *, unsigned int, const TCHAR *, va_list);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

class FArray {
public:
    INT Add(INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class FString : public FArray {
public:
    __declspec(noinline) FString(const FString &Other);
    __declspec(noinline) FString(const TCHAR *In);
    __declspec(noinline) ~FString();
    __declspec(noinline) FString &operator=(const FString &Other);
    __declspec(noinline) FString &operator=(const TCHAR *Other);
    __declspec(noinline) FString &operator+=(const TCHAR *Str);
    static FString __cdecl Printf(const TCHAR *Format, ...);

    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

FString::FString(const FString &Other)
{
    ArrayMax = ArrayNum = Other.ArrayNum;
    if (!ArrayMax)
        Data = 0;
    else
        Data = GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"Farray::protectedcstor");
    if (ArrayNum)
        appMemcpy(Data, Other.Data, ArrayNum * sizeof(TCHAR));
}

FString::FString(const TCHAR *In)
{
    ArrayMax = ArrayNum = *In ? (INT)wcslen(In) + 1 : 0;
    if (!ArrayMax)
        Data = 0;
    else
        Data = GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"Farray::protectedcstor");
    if (ArrayNum)
        appMemcpy(Data, In, ArrayNum * sizeof(TCHAR));
}

FString::~FString()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

FString &FString::operator=(const FString &Other)
{
    if ((Other.Data || Data) && this != &Other) {
        ArrayMax = ArrayNum = Other.ArrayNum;
        if (!ArrayNum) {
            if (Data) {
                ArrayMax = ArrayNum;
                GMalloc->Free(Data);
                Data = 0;
                return *this;
            }
        }
        if (ArrayNum && !Data)
            Data = GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
        appMemcpy(Data, *Other, ArrayNum * sizeof(TCHAR));
    }
    return *this;
}

FString &FString::operator=(const TCHAR *Other)
{
    if ((const void *)Other != Data) {
        if (*Other == 0) {
            if (Data) {
                ArrayNum = 0;
                ArrayMax = 0;
                GMalloc->Free(Data);
                Data = 0;
            }
        } else {
            if (Data == 0) {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
            } else {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
            }
            appMemcpy(Data, Other, ArrayNum * sizeof(TCHAR));
        }
    }
    return *this;
}

FString &FString::operator+=(const TCHAR *Str)
{
    if (*Str) {
        INT Num = ArrayNum;
        INT Len = (INT)wcslen(Str);
        if (Num) {
            Add(Len, sizeof(TCHAR));
            wcscpy((TCHAR *)Data + Num - 1, Str);
        } else {
            Add(Len + 1, sizeof(TCHAR));
            wcscpy((TCHAR *)Data, Str);
        }
    }
    return *this;
}

FString __cdecl FString::Printf(const TCHAR *Format, ...)
{
    TCHAR Buffer[4096];
    va_list Args;
    va_start(Args, Format);
    _vsnwprintf(Buffer, sizeof(Buffer) / sizeof(Buffer[0]), Format, Args);
    va_end(Args);
    return FString(Buffer);
}
