// call_function_link.cpp -- callees of UObject::CallFunctionByName, linked in as context
//
// Each is a unit of another file; noinline stands for the callers this link does not have.
#include "../object/function_core.h"

// ParseNext
__declspec(noinline) void ParseNext(const TCHAR **Stream)
{
    while (**Stream == ' ' || **Stream == '\t' || **Stream == '\r' || **Stream == '\n')
        ++*Stream;
}

// FindFieldInHash
__declspec(noinline) UObject *__stdcall FindFieldInHash(UState *Struct, FFieldHash *Hash,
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
        UState *Super = Struct->GetSuperState();
        if (!Super)
            return 0;
        Struct = Super;
        Hash = &Struct->FieldHash;
    }
}
