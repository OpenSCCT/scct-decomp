// input_key_maps_build_key_maps.cpp -- UInput: the tables from property names to offsets, and
// recompiling

#include "input_commands.h"

// Walks the properties of a class and asks IsA of every field, where TFieldIterator<UProperty,
// CLASS_IsAUProperty> tests a class flag. Name invented.
class FPropertyWalker {
public:
    FPropertyWalker(UStruct *InStruct)
        : Struct(InStruct), Field(InStruct ? InStruct->Children : 0)
    {
        IterateToNext();
    }
    operator UBOOL() { return Field != 0; }
    void operator++()
    {
        Field = Field->Next;
        IterateToNext();
    }
    UProperty *operator*() { return static_cast<UProperty *>(Field); }
    UProperty *operator->() { return static_cast<UProperty *>(Field); }
    __declspec(noinline) void IterateToNext()
    {
        while (Struct) {
            while (Field) {
                if (Field->IsA(UProperty::StaticClass()))
                    return;
                Field = Field->Next;
            }
            Struct = Struct->GetInheritanceSuper();
            if (Struct)
                Field = Struct->Children;
        }
    }

protected:
    UStruct *Struct;
    UField *Field;
};

// UInput::BuildKeyMaps: records the offset of every input property of the player's class.
void UInput::GetButtonAndAxisOffsets()
{
    if (!GButtonOffsets)
        GButtonOffsets = new FKeyMap;
    if (!GAxisOffsets)
        GAxisOffsets = new FKeyMap;
    for (FPropertyWalker It(Viewport->Actor->GetClass()); It; ++It) {
        if (It->PropertyFlags & CPF_Input) {
            if (Cast<UByteProperty>(*It))
                GButtonOffsets->Set(It->GetFName(), It->Offset);
            else if (Cast<UFloatProperty>(*It))
                GAxisOffsets->Set(It->GetFName(), It->Offset);
        }
    }
}

// UInput::CompileKeyBindings: compiles every binding again. Name invented from its role.
void UInput::RefreshBindings()
{
    FreeOptimizedBindingCommands();
    OptimizeBindings();
    ResetInput();
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Value);
void Driver_InputKeyMaps(UInput *Input, UStruct *Struct)
{
    Escape(&GMalloc);
    Escape(&GButtonOffsets);
    Escape(&GAxisOffsets);
    FPropertyWalker It(Struct);
    Escape(&It);
    Input->GetButtonAndAxisOffsets();
    Input[1].GetButtonAndAxisOffsets();
    Input->UInput::RefreshBindings();
}

// Its callers pass arguments in the registers that link-time code generation chose. Each function
// is a unit of input/input_load_names.cpp or input/input_get_localized_key_name.cpp; noinline
// stands for the callers this link does not have.

// The link reads the functions below as context. Other sources record them.

extern const TCHAR HashTag[];

// FKeyMap's constructor
__declspec(noinline) FKeyMapBase::FKeyMapBase() : Hash(0), HashCount(8)
{
    Rehash();
}

// FKeyMapBase::Rehash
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

// FKeyMapBase::Add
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

// FKeyMapBase::Set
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

// UInput::DeleteCompiledBindings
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

// UInput::CompileBindings
__declspec(noinline) void UInput::OptimizeBindings()
{
    for (INT i = 0; i < 255; i++) {
        if (Bindings[i].Len()) {
            CompileCommand(*Bindings[i], &CompiledBindings[i], 1);
            CompiledBindings[i].Shrink();
        }
    }
}
