// text_users.cpp -- ordinary callers of the string's destructors
#include "containers.h"

void DestroyString(FString *Text) { Text->~FString(); }
void DestroyText(TArray<unsigned short> *Text) { Text->~TArray(); }
