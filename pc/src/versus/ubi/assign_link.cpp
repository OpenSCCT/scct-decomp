// assign_link.cpp -- the assignment of a text, linked in as context
//
// The body follows core/fstring_link.cpp. noinline stands for the callers this link does not
// have. Never a unit of its own.
#include "../build.h"
#include "ubi_arrays.h"
#include "../service/ubi_client.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);

// FString::operator=
__declspec(noinline) FString &FString::operator=(const TCHAR *Other)
{
    if ((const void *)Other != (const TCHAR *)Data) {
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
