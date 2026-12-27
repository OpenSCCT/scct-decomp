// function_core.h -- script functions, the fields that find them, and their parameters
#ifndef VERSUS_OBJECT_FUNCTION_CORE_H
#define VERSUS_OBJECT_FUNCTION_CORE_H

#include "class_core.h"
#include "field_hash.h"
#include "../core/core_globals.h"
#include "ufunction.h"
#include "state.h"

enum {
    FUNC_Exec = 0x200
};

UObject *__stdcall FindFieldInHash(UState *Struct, FFieldHash *Hash, FName InName);

inline UFunction *CastFunction(UObject *Found)
{
    return Found && (Found->GetClass()->ClassFlags & CLASS_IsAUFunction)
        ? static_cast<UFunction *>(Found) : 0;
}

// Retail emits this cast on its own and calls it.
template <> UObjectProperty *Cast<UObjectProperty>(UObject *Object);

UBOOL ParseToken(const TCHAR *&Stream, TCHAR *Result, INT MaxLen, UBOOL UseEscape);
void ParseNext(const TCHAR **Stream);

#endif
