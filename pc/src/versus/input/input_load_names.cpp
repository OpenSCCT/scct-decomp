// input_load_names.cpp -- UInput: compiling its bindings and freeing what they were compiled into
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../object/field_hash.h"
#include "../core/name.h"
#include "../object/object.h"
#include "input.h"
#include "../core/memory_operators.h"
#include "../core/array_empty_all.h"
#include "../core/array_shrink.h"
#include "../core/array_shrink_items.h"
#include "../core/string_empty.h"


// ---- Types for 0xfd420 ----
enum { NAME_SIZE = 64 };

class UStruct;
struct FStateFrame {
    INT Reserved[6];
    UStruct *StateNode;         // +0x18
};
struct FFieldHashEntry { UObject *Field; INT Next; };
class UStruct : public UObject {
public:
    UStruct *SuperField;            // +0x28
    unsigned char unk_2c[0x80 - 0x2c];
    FFieldHash FieldHash;           // +0x80
};
class UClass : public UStruct {
public:
    DWORD ClassFlags;               // +0x88
};
UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);  // 0x158d0
UBOOL ParseToken(const TCHAR *&Str, TCHAR *Result, INT MaxLen, UBOOL UseQuotes);     // 0x126c0
INT ExtractNumberMarker_11960(TCHAR *Str);                                               // 0x11960

class UViewport : public UObject {
public:
    INT unk_28[2];
    UObject *Actor;                 // +0x30
};

void __stdcall LoadItems_fd500(UInput *Owner, const TCHAR *Key, TArray<FInputCommand *> *Out, INT Mode);

// 0xfd230
void UInput::FreeOptimizedAliasCommands()
{
    for (INT i = 0; i < 20; i++)
    {
        INT Index = CompiledAliases[i].Num() - 1;
        if (Index >= 0) {
            do {
                if (CompiledAliases[i](Index))
                    delete CompiledAliases[i](Index);
            } while (--Index >= 0);
            CompiledAliases[i].Empty();
        }
    }
}

// 0xfd290
void UInput::FreeOptimizedBindingCommands()
{
    for (INT i = 0; i < 255; i++)
    {
        INT Index = CompiledBindings[i].Num() - 1;
        if (Index >= 0) {
            do {
                if (CompiledBindings[i](Index))
                    delete CompiledBindings[i](Index);
            } while (--Index >= 0);
            CompiledBindings[i].Empty();
        }
    }
}

// 0xfd2f0
void UInput::OptimizeAliases()
{
    if (bAliasesCompiled)
        return;
    for (INT i = 0; i < 20; i++) {
        if (Aliases[i].Alias != NAME_None) {
            LoadItems_fd500(this, *Aliases[i].Command, &CompiledAliases[i], 0);
            Aliases[i].Command.Empty();
            CompiledAliases[i].Shrink();
        }
    }
    bAliasesCompiled = 1;
}

// 0xfd3b0
void UInput::OptimizeBindings()
{
    for (INT i = 0; i < 255; i++) {
        if (Bindings[i].Len()) {
            LoadItems_fd500(this, *Bindings[i], &CompiledBindings[i], 1);
            CompiledBindings[i].Shrink();
        }
    }
}

// 0xfd420 (near: retail tests Object in ECX and copies it to EDI after the
// prologue; this source loads EDI directly, 2 bytes shorter). Parses a name token and accept it when it names a field of the
// context object's current state or class whose class has flag 0x80000.
UBOOL UInput::ParseFunctionName(const TCHAR *&Str, FName &OutName)
{
    const TCHAR *Original = Str;
    UObject *Object = Viewport->Actor;
    if (Object) {
        TCHAR Token[NAME_SIZE];
        if (ParseToken(Str, Token, NAME_SIZE, 1)) {
            ExtractNumberMarker_11960(Token);
            FName Name(Token, FNAME_Add);
            OutName = Name;
            if (Name.GetIndex()) {
                UObject *Field = 0;
                if (Object->StateFrame && Object->StateFrame->StateNode)
                    Field = FindFieldInHash(Object->StateFrame->StateNode, &Object->StateFrame->StateNode->FieldHash, Name);
                if (!Field)
                    Field = FindFieldInHash(Object->Class, &Object->Class->FieldHash, Name);
                if (Field && (Field->Class->ClassFlags & 0x80000))
                    return 1;
            }
        }
    }
    Str = Original;
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_fd230(UInput *O) { Escape(&GMalloc); O->FreeOptimizedAliasCommands(); }
void Driver_fd290(UInput *O) { Escape(&GMalloc); O->FreeOptimizedBindingCommands(); }
void Driver_fd2f0(UInput *O) { Escape(&GMalloc); O->OptimizeAliases(); }
void Driver_fd3b0(UInput *O) { Escape(&GMalloc); O->OptimizeBindings(); }


// Scaffolding for the LTCG link of 0xfd420, not part of the unit.
// ParseToken (0x126c0) and FindFieldInHash (0x158d0) are separate retail
// functions; these /GL stand-ins (FindFieldInHash's from item 0091) only let the
// linker pick the retail register conventions (ParseToken: Str EAX, Result EBX;
// FindFieldInHash: Struct EAX, Hash ECX). Only 0xfd420 is compared.
extern "C" __declspec(dllimport) int __cdecl _wtoi( const TCHAR* S );
extern "C" __declspec(dllimport) int __cdecl _wcsicmp( const TCHAR* A, const TCHAR* B );
extern "C" __declspec(dllimport) TCHAR* __cdecl wcsstr( const TCHAR*, const TCHAR* );
extern "C" __declspec(dllimport) TCHAR* __cdecl wcschr( const TCHAR*, TCHAR );
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen( const TCHAR* S );
extern "C" __declspec(dllimport) TCHAR* __cdecl wcscpy( TCHAR* D, const TCHAR* S );
__declspec(noinline) UBOOL ParseToken(const TCHAR *&Str, TCHAR *Result, INT MaxLen, UBOOL UseQuotes)
{
    INT Len = 0;
    while (*Str == ' ' || *Str == 9)
        Str++;
    if (UseQuotes && *Str == '"') {
        Str++;
        while (*Str && *Str != '"' && (Len + 1) < MaxLen) {
            TCHAR c = *Str++;
            if (c == '\\') {
                c = *Str++;
                if (!c)
                    break;
            }
            if ((Len + 1) < MaxLen)
                Result[Len++] = c;
        }
        if (*Str == '"')
            Str++;
    } else {
        for (; *Str && *Str != ' ' && *Str != 9; Str++)
            if ((Len + 1) < MaxLen)
                Result[Len++] = *Str;
    }
    Result[Len] = 0;
    return Len != 0;
}
__declspec(noinline) UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName)
{
    for (;;) {
        if (Hash->HashCount) {
            FFieldHashEntry *Entry = &Hash->Entries[(Hash->HashCount - 1) & InName.GetIndex()];
            for (UObject *Field = Entry->Field; Field; Field = Entry->Field) {
                if (Field->Name == InName)
                    return Field;
                if (!Entry->Next)
                    break;
                Entry = &Hash->Entries[Entry->Next];
            }
        }
        UStruct *Super = Struct->SuperField;
        if (!Super)
            return 0;
        Struct = Super;
        Hash = &Struct->FieldHash;
    }
}
typedef UBOOL (UInput::*ParseFn)(const TCHAR *&, FName &);
void Driver_fd420(UInput *O, const TCHAR *&S, FName &N, UStruct *T, FName M, TCHAR *B, INT L, UBOOL Q)
{
    ParseFn F = &UInput::ParseFunctionName;
    Escape(&F);
    Escape(&FName::NameHash);
    Escape((void *)(O->*F)(S, N));
    Escape(FindFieldInHash(T, &T->FieldHash, M));
    Escape((void *)ParseToken(S, B, L, Q));
}
