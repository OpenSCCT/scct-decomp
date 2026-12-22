// versus_core_function.h -- script functions, the fields that find them, and their parameters
#ifndef VERSUS_CORE_FUNCTION_H
#define VERSUS_CORE_FUNCTION_H

#include "versus_core_class.h"

struct FFieldHashEntry {
    UField *Field;
    INT Next;
};

// The fields of one structure by name. Name invented where the retail links left none.
struct FFieldHash {
    INT HashCount;
    FFieldHashEntry *Entries;
};

enum {
    FUNC_Exec = 0x200
};

class UFunction : public UStruct {
public:
    DWORD FunctionFlags;
    INT unk_6c[2];
    _WORD ParmsSize;
};

// The part of a class that a state has too.
class UState : public UStruct {
public:
    INT unk_68[6];
    FFieldHash FieldHash;
};

// The state code an object is running.
struct FStateFrame {
    INT unk_0[6];
    UState *StateNode;
};

extern UBOOL GScriptFunctionLookupEnabled;

UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);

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
