// versus_call_function_link.cpp -- callees of UObject::CallFunctionByName, linked in as context
//
// Its caller passes their arguments in the registers that link-time code generation chose. Each is
// a unit of another file; noinline stands for the callers this link does not have.
#include "versus_core_function.h"

// ParseNext
__declspec(noinline) void ParseNext(const TCHAR **Stream)
{
    while (**Stream == ' ' || **Stream == '\t' || **Stream == '\r' || **Stream == '\n')
        ++*Stream;
}

// FindFieldInHash
__declspec(noinline) UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash,
    FName InName)
{
    for (;;) {
        if (Hash->HashCount) {
            FFieldHashEntry *Entry = &Hash->Entries[(Hash->HashCount - 1) & InName.Index];
            for (UField *Field = Entry->Field; Field; Field = Entry->Field) {
                if (Field->GetFName() == InName)
                    return Field;
                if (!Entry->Next)
                    break;
                Entry = &Hash->Entries[Entry->Next];
            }
        }
        UStruct *Super = static_cast<UStruct *>(Struct->SuperField);
        if (!Super)
            return 0;
        Struct = Super;
        Hash = &static_cast<UState *>(Struct)->FieldHash;
    }
}
