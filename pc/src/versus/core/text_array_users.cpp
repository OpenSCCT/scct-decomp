// text_array_users.cpp -- ordinary callers for the destructors a string runs
#include "containers.h"

typedef unsigned short TCHAR;

// Scaffolding for the link, not part of the units.
void DestroyText(FArray *Array, TArray<TCHAR> *Characters, FString *Text)
{
    Array->~FArray();
    Characters->~TArray();
    Text->~FString();
}
void (*GTextArraysDestroyText)(FArray *, TArray<TCHAR> *, FString *) = &DestroyText;
