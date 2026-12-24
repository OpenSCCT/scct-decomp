// object_methods.cpp -- UObject: the life of one object, its script state and the search for its functions
#include "class.h"
#include "function.h"
#include "linker.h"
#include "property.h"
#include "../engine/editor_globals.h"
#include "../script/script_frame.h"

// UObject::ExitProperties: frees what the script variables of an instance own, given its memory and class.
void UObject::ExitProperties(BYTE *Data, UClass *InClass)
{
    for (UProperty *Property = InClass->ConstructorLink; Property; Property = Property->ConstructorLinkNext)
        Property->DestroyValue(Data + Property->Offset);
}

// FStateFrame::FStateFrame: the frame starts in the class itself, outside its states, where every
// probe function is on.
FStateFrame::FStateFrame(UObject *InObject)
    : FFrame(InObject), unk_18(0), StateNode(InObject->GetClass()), ProbeMask(~(unsigned __int64)0)
{
}

// UObject::IsInState: whether the script state of the object has this name.
UBOOL UObject::IsInState(const FName &StateName) const
{
    return StateFrame && StateFrame->StateNode ? StateFrame->StateNode->GetFName() == StateName : 0;
}

// UObject::ConditionalRegister: registers the object if it has no index yet. The search among the
// registrants has no effect in this build. It probably served a check that was left out.
void UObject::ConditionalRegister()
{
    if (Index == -1) {
        for (INT i = 0; i < GObjRegistrants.Num(); i++)
            if (GObjRegistrants(i) == this)
                break;
        Register();
    }
}

// UObject::ConditionalPostLoad: calls PostLoad once after loading.
void UObject::ConditionalPostLoad()
{
    if (GetFlags() & RF_NeedPostLoad) {
        ClearFlags(RF_NeedPostLoad | RF_DebugPostLoad);
        PostLoad();
    }
}

// UObject::InitExecution: gives the object a fresh state frame.
void UObject::InitExecution()
{
    if (StateFrame)
        delete StateFrame;
    StateFrame = new(L"ObjectStateFrame") FStateFrame(this);
    SetFlags(RF_HasStack);
}

// UObject::ConditionalShutdownAfterError: calls ShutdownAfterError once.
void UObject::ConditionalShutdownAfterError()
{
    if (!(GetFlags() & RF_ErrorShutdown)) {
        SetFlags(RF_ErrorShutdown);
        ShutdownAfterError();
    }
}

// UObject::GetStateName: the name of the script state of the object, None outside the states.
FName UObject::GetStateName() const
{
    return StateFrame && StateFrame->StateNode ? StateFrame->StateNode->GetFName() : FName(NAME_None);
}

// UObject::FindFunctionChecked: the script function of this name. While the program ends there are none.
UFunction *UObject::FindFunctionChecked(FName InName, UBOOL Global)
{
    if (!GIsScriptable)
        return 0;
    return Cast<UFunction>(FindObjectField(InName, Global));
}

// UObject::Destroy: frees what the script variables own. The package file it came from forgets it too.
void UObject::Destroy()
{
    SetFlags(RF_DebugDestroy);
    ExitProperties((BYTE *)this, GetClass());
    if (Linker)
        Linker->ExportMap(LinkerIndex).Object = 0;
    Linker = 0;
    LinkerIndex = -1;
    LinkerIndex = Outer ? Outer->GetIndex() : 0;
}

// UObject::StaticConstructObject: allocates an object and runs the constructor of its class.
UObject *UObject::StaticConstructObject(UClass *ObjectClass, UObject *InOuter, FName InName, DWORD SetFlags,
                                        UObject *Template, FOutputDevice *Error, UObject *SuperObject)
{
    UObject *Result = StaticAllocateObject(ObjectClass, InOuter, InName, SetFlags, Template, Error, 0, SuperObject);
    if (Result)
        (*ObjectClass->ClassConstructor)(Result);
    return Result;
}
