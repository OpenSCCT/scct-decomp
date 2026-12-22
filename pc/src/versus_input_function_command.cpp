// versus_input_function_command.cpp -- a key binding that calls a script function
#include "versus_input_bindings.h"
#include "versus_app_memzero.h"

extern "C" void *__cdecl _alloca(unsigned int Size);

#define appAlloca(Size) ((Size) == 0 ? 0 : _alloca(((Size) + 7) & ~7))

// An empty text that retail keeps in zeroed data, apart from the pooled literals.
extern const TCHAR EmptyText[];

// FAKEMATCH: UObject::IsA. This call goes to a copy of it that retail compiled on its own, which
// the inline member in versus_core_class.h cannot stand for.
class FClassMember : public UObject {
public:
    UBOOL IsA(const UClass *Base) const;
};

// FindFieldByName: in the object's state, else in its class. Name invented from its role.
__forceinline UObject *FindFieldByName(UObject *Object, FName Name)
{
    FStateFrame *Frame = static_cast<FStateFrame *>(Object->StateFrame);
    if (Frame && Frame->StateNode) {
        UObject *Found = FindFieldInHash(Frame->StateNode, &Frame->StateNode->FieldHash, Name);
        if (Found)
            return Found;
    }
    UState *Class = reinterpret_cast<UState *>(Object->GetClass());
    return FindFieldInHash(Class, &Class->FieldHash, Name);
}

// The "Function" binding: a script function's name and the text of its arguments.
class FFunctionCommand : public FInputCommand {
public:
    virtual void Execute(UInput *Input);
    virtual void Virtual3();

    FName FunctionName;
    FString Arguments;
};

// FFunctionCommand::Execute: on a key press, reads the arguments and calls the function.
void FFunctionCommand::Execute(UInput *Input)
{
    if (Input->InputAction != IST_Press)
        return;
    AActor *Actor = Input->Viewport->Actor;
    UFunction *Function = CastFunction(FindFieldByName(Actor, FunctionName));
    if (!(Function->FunctionFlags & FUNC_Exec))
        return;

    UObject *Executor = Actor->Pawn;
    BYTE *Parms = static_cast<BYTE *>(appAlloca(Function->ParmsSize));
    appMemzero(Parms, Function->ParmsSize);

    UBOOL bFailed = 0;
    INT ParmCount = 0;
    const TCHAR *Text = static_cast<const TCHAR *>(Arguments.Data);
    for (TFieldIterator<UProperty> It(Function);
         It && (It->PropertyFlags & (CPF_Param | CPF_ReturnParam)) == CPF_Param;
         ++It, ParmCount++) {
        if (ParmCount == 0 && Executor) {
            UObjectProperty *Property = Cast<UObjectProperty>(*It);
            if (Property
                && static_cast<FClassMember *>(Executor)->IsA(Property->PropertyClass)) {
                *reinterpret_cast<UObject **>(Parms + It->Offset) = Executor;
                continue;
            }
        }
        const TCHAR *Argument;
        if (Text) {
            ParseNext(&Text);
            Argument = Text;
        } else {
            Argument = EmptyText;
        }
        Text = It->ImportText(Argument, Parms + It->Offset, 1);
        if (!Text) {
            if (!(It->PropertyFlags & CPF_OptionalParam))
                bFailed = 1;
            break;
        }
    }
    if (!bFailed)
        Input->Viewport->Actor->ProcessEvent(Function, Parms, 0);

    for (TFieldIterator<UProperty> ItParm(Function);
         ItParm && (ItParm->PropertyFlags & (CPF_Param | CPF_ReturnParam)) == CPF_Param;
         ++ItParm)
        ItParm->DestroyValue(Parms + ItParm->Offset);
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Value);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_FunctionCommand(void *Mem, UStruct *Struct, const TCHAR *Text, UObject *Object)
{
    Escape(::new(Mem) FFunctionCommand);
    TFieldIterator<UProperty> It(Struct);
    TFieldIterator<UProperty> ItNext(Struct + 1);
    Escape(&It);
    Escape(&ItNext);
    ParseNext(&Text);
    Escape(Text);
    Escape(Cast<UObjectProperty>(Object));
    Escape(Cast<UObjectProperty>(Object + 1));
}
