// string_destructor_users.cpp -- ordinary callers of a string's three destructors
#include "containers.h"

typedef unsigned short TCHAR;

void DestroyStorage(FArray *Array) { Array->~FArray(); }
void DestroyCharacters(TArray<TCHAR> *Array) { Array->~TArray(); }
void DestroyText(FString *Text) { Text->~FString(); }
