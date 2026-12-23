// level_received_text_string_link.cpp -- FString's assignment from text, linked as context
//
// The body follows the retail function. Never a unit of its own.
#include "level_received_text.h"
#include "../core/memory_allocator.h"

extern "C" __declspec(dllimport) UINT __cdecl wcslen(const TCHAR *Text);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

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
