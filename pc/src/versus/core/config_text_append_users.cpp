// config_text_append_users.cpp -- ordinary callers of the string and array members of
// core/config_text_append.h, linked in as context
//
// Compiled without /GL. Retail calls these members from ordinary code too, which holds them to
// the member convention. Never a unit of its own.
#include "containers.h"

typedef int INT;
typedef unsigned short TCHAR;

void UseText(FString *Text, const TCHAR *Str)
{
    Text->FArray::Add(1, sizeof(TCHAR));
    *Text += Str;
    Text->~FString();
}

void DestroyArray(TArray<TCHAR> *Array)
{
    Array->~TArray();
}

void DestroyStorage(FArray *Array)
{
    Array->~FArray();
}
