// versus_string_assign_link.cpp -- the assignment of text to a string, linked in as context
//
// The function of the unit at 0x4750. It alone of the string class takes registers of its own
// choosing. The class's other functions stay with the ordinary convention here, as they do in
// retail, where their object was compiled without /GL. Never a unit of its own.
#include "versus_core_objects.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

FString &FString::operator=(const TCHAR *Other)
{
    if (Other != (const TCHAR *)Data) {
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
                Data = (TCHAR *)GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
            } else {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
            }
            appMemcpy(Data, Other, ArrayNum * sizeof(TCHAR));
        }
    }
    return *this;
}
