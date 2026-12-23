// input_key_maps_link.cpp -- what UInput's key map code calls, linked in as context
//
// Its callers pass arguments in the registers that link-time code generation chose. Each function
// is a unit of input/input_load_names.cpp or input/input_get_localized_key_name.cpp; noinline
// stands for the callers this link does not have.
#include "input_commands.h"

extern const TCHAR HashTag[];

// FKeyMap's constructor (0xfee90)
__declspec(noinline) FKeyMapBase::FKeyMapBase() : Hash(0), HashCount(8)
{
    Rehash();
}

// FKeyMapBase::Rehash (0xfef60)
__declspec(noinline) void FKeyMapBase::Rehash()
{
    INT *NewHash = static_cast<INT *>(GMalloc->Malloc(HashCount * sizeof(INT), HashTag));
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++) {
        TPair &Pair = Pairs(i);
        INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

// FKeyMapBase::Add (0xfefe0)
__declspec(noinline) INT &FKeyMapBase::Add(const FName &Key, const INT &Value)
{
    TPair &Pair = *::new(&Pairs(Pairs.Add())) TPair(Key, Value);
    INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
    Pair.HashNext = Hash[iHash];
    Hash[iHash] = Pairs.Num() - 1;
    if (HashCount * 2 + 8 < Pairs.Num()) {
        HashCount *= 2;
        Rehash();
    }
    return Pair.Value;
}

// FKeyMapBase::Set (0xfeee0)
__declspec(noinline) INT &FKeyMapBase::Set(const FName &Key, const INT &Value)
{
    for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1;) {
        TPair &Pair = Pairs(i);
        if (Pair.Key == Key) {
            Pair.Value = Value;
            return Pair.Value;
        }
        i = Pair.HashNext;
    }
    return Add(Key, Value);
}

// UInput::DeleteCompiledBindings (0xfd290)
__declspec(noinline) void UInput::FreeOptimizedBindingCommands()
{
    for (INT i = 0; i < 255; i++) {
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

// UInput::CompileBindings (0xfd3b0)
__declspec(noinline) void UInput::OptimizeBindings()
{
    for (INT i = 0; i < 255; i++) {
        if (Bindings[i].Len()) {
            CompileCommand(*Bindings[i], &CompiledBindings[i], 1);
            CompiledBindings[i].Shrink();
        }
    }
}
