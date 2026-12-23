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
