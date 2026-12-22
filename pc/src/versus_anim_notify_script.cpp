// versus_anim_notify_script.cpp -- the animation notify that calls a script function or delegate
//
// UAnimNotify_Script::Notify looks up the function its NotifyName names on the actor. A delegate is
// called through the property that the script compiler names "__<name>__Delegate".
#include "versus_core_natives.h"

class UMeshInstance;
class AActor;

enum { FUNC_Delegate = 0x100000 };      // FunctionFlags bit

// A function is a struct too, but the shared UStruct also holds what only states have.
class UFunction : public UField {
public:
    BYTE unk_30[0x38];
    DWORD FunctionFlags;                // +0x68
};

inline UClass *GetClass(const UObject *Object) { return Object->Class; }

// Finds a function in the actor's state, then in its class.
inline UFunction *FindActorFunction(UObject *Actor, FName InName)
{
    UObject *Found = 0;
    if (Actor->StateFrame && Actor->StateFrame->StateNode)
        Found = FindFieldInHash(Actor->StateFrame->StateNode,
                                &Actor->StateFrame->StateNode->FieldHash, InName);
    if (!Found)
        Found = FindFieldInHash(Actor->Class, &Actor->Class->FieldHash, InName);
    return Found && (GetClass(Found)->ClassFlags & CLASS_IsAUFunction) ? (UFunction *)Found : 0;
}

class UDelegateProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

inline UBOOL IsA(const UObject *Object, const UStruct *Base)
{
    for (const UField *Type = Object->Class; Type; Type = Type->SuperField)
        if (Type == Base)
            return 1;
    return 0;
}

// Walks the fields of class T in a structure and the structures it inherits from.
template <class T> class TFieldIterator {
public:
    TFieldIterator(UStruct *InStruct)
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
    T *operator*() { return static_cast<T *>(Field); }
    T *operator->() { return static_cast<T *>(Field); }
    void IterateToNext();

protected:
    UStruct *Struct;
    UField *Field;
};

// 0xc2380
template <class T> __declspec(noinline) void TFieldIterator<T>::IterateToNext()
{
    while (Struct) {
        while (Field) {
            if (IsA(Field, T::StaticClass()))
                return;
            Field = Field->Next;
        }
        Struct = Struct->GetInheritanceSuper();
        if (Struct)
            Field = Struct->Children;
    }
}

// 0xc2150: the property of class T that has the given name.
template <class T> __declspec(noinline) T *FindField(UStruct *Owner, const TCHAR *FieldName)
{
    for (TFieldIterator<T> It(Owner); It; ++It)
        if (appStricmp(*It->Name, FieldName) == 0)
            return *It;
    return 0;
}

class UAnimNotify : public UObject {
public:
    virtual void Notify(UMeshInstance *Instance, AActor *Owner);

    INT unk_28;
};

class UAnimNotify_Script : public UAnimNotify {
public:
    virtual void Notify(UMeshInstance *Instance, AActor *Owner);

    FName NotifyName;                   // +0x2c
};

// 0xc0b90
void UAnimNotify_Script::Notify(UMeshInstance *Instance, AActor *OwnerActor)
{
    UObject *Owner = (UObject *)OwnerActor;
    if (NotifyName != NAME_None) {
        UFunction *Function = FindActorFunction(Owner, NotifyName);
        if (Function) {
            if (Function->FunctionFlags & FUNC_Delegate) {
                UDelegateProperty *Property = FindField<UDelegateProperty>(GetClass(Owner),
                    *FString::Printf(L"__%s__Delegate", *NotifyName));
                Owner->ProcessDelegate(NotifyName,
                    (FScriptDelegate *)((BYTE *)Owner + Property->Offset), 0, 0);
            } else {
                Owner->ProcessEvent(Function, 0, 0);
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Notify(UAnimNotify_Script *Script, UMeshInstance *Instance, AActor *Owner)
{
    Script->UAnimNotify_Script::Notify(Instance, Owner);
}
