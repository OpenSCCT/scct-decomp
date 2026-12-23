// string_no_init.h -- the string member of classes whose members the class defaults fill
#ifndef VERSUS_CORE_STRING_NO_INIT_H
#define VERSUS_CORE_STRING_NO_INIT_H

#include "containers.h"

// A string member that the class defaults have already filled when the constructor runs.
class FStringNoInit : public FString {
public:
    FStringNoInit() : FString(E_NoInit) {}
    FStringNoInit &operator=(const TCHAR *Other) { FString::operator=(Other); return *this; }
    FStringNoInit &operator=(const FString &Other) { FString::operator=(Other); return *this; }
};

#endif // VERSUS_CORE_STRING_NO_INIT_H
