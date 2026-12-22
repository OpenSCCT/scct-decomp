// versus_actor_channel_link.cpp -- callees of the actor channel functions, as link context
//
// The link derives the registers a function takes its arguments in from its body.
#include "versus_actor_channel.h"

// AActor::SetPair, 0x92200 (name invented)
__declspec(noinline) void AActor::SetPair(UNetConnection *Connection, UActorChannel *Channel)
{
    INT i;
    if (bMustInitNetChannels) {
        for (i = 0; i < 4; i++) {
            ActorNetChannels[i].ActorConnection = 0;
            ActorNetChannels[i].NetChannel = 0;
        }
        bMustInitNetChannels = 0;
    }
    for (i = 0; i < 4; i++) {
        if (ActorNetChannels[i].ActorConnection == Connection) {
            ActorNetChannels[i].NetChannel = Channel;
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        if (!ActorNetChannels[i].ActorConnection) {
            ActorNetChannels[i].ActorConnection = Connection;
            ActorNetChannels[i].NetChannel = Channel;
            return;
        }
    }
}

// AActor::ClearPair, 0x92180 (name invented)
void AActor::ClearPair(UNetConnection *Connection)
{
    if (bMustInitNetChannels)
        return;
    for (INT i = 0; i < 4; i++) {
        if (ActorNetChannels[i].ActorConnection == Connection) {
            ActorNetChannels[i].ActorConnection = 0;
            ActorNetChannels[i].NetChannel = 0;
            return;
        }
    }
}

// APlayerController::eventReadyOnClient, 0xe1ba0
void APlayerController::eventReadyOnClient()
{
    ProcessEvent(FindFunctionChecked(NAME_ReadyOnClient), 0);
}

// FindFieldInHash, 0x158d0
UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName)
{
    for (;;) {
        if (Hash->HashCount) {
            FFieldHashEntry *Entry = &Hash->Entries[(Hash->HashCount - 1) & InName.Index];
            for (UObject *Field = Entry->Field; Field; Field = Entry->Field) {
                if (Field->Name.Index == InName.Index)
                    return Field;
                if (!Entry->Next)
                    break;
                Entry = &Hash->Entries[Entry->Next];
            }
        }
        UState *Super = (UState *)Struct->SuperField;
        if (!Super)
            break;
        Struct = Super;
        Hash = &Super->FieldHash;
    }
    return 0;
}

extern UBOOL GScriptFunctionLookupEnabled;

// UObject::FindFunctionChecked, 0x16830
__declspec(noinline) UFunction *UObject::FindFunctionChecked(FName InName, INT Global)
{
    if (!GScriptFunctionLookupEnabled)
        return 0;
    UObject *Field = 0;
    if (StateFrame && StateFrame->StateNode && !Global)
        Field = FindFieldInHash(StateFrame->StateNode, &StateFrame->StateNode->FieldHash, InName);
    if (!Field)
        Field = FindFieldInHash(Class, &Class->FieldHash, InName);
    return CastToFunction(Field);
}

// TFieldIterator<UProperty>::IterateToNext, 0x1f850
__declspec(noinline) void TPropertyIterator::IterateToNext()
{
    while (Struct) {
        while (Field) {
            if (Field->Class->ClassCastFlags & CASTCLASS_UProperty)
                return;
            Field = Field->Next;
        }
        Struct = Struct->GetInheritanceSuper();
        if (Struct)
            Field = Struct->Children;
    }
}

// Cast, 0xe1b00 and 0x1fd50
template <class T> T *Cast(UObject *Object)
{
    if (Object)
        for (UStruct *C = Object->Class; C; C = C->GetSuperStruct())
            if (C == &T::PrivateStaticClass)
                return (T *)Object;
    return 0;
}
template AActor *Cast<AActor>(UObject *Object);
template UClass *Cast<UClass>(UObject *Object);

// UStruct::IsChildOf, 0x158b0
__declspec(noinline) UBOOL UStruct::IsChildOf(const UStruct *SomeBase) const
{
    for (const UStruct *Struct = this; Struct; Struct = Struct->GetSuperStruct())
        if (Struct == SomeBase)
            return 1;
    return 0;
}

// FArray::Empty, 0x4550
__declspec(noinline) void FArray::Empty(INT ElementSize, INT Slack)
{
    ArrayNum = 0;
    if (Slack) {
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            if (!Data)
                Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
            else
                Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
        }
    } else if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_ActorChannelObjects(UObject *Object, UStruct *Struct, UClass *Class, FName Name)
{
    UBOOL (UObject::*IsAFunction)(UClass *) const = &UObject::IsA;
    Escape(&IsAFunction);
    UFunction *(UObject::*FindFunctionPointer)(FName, INT) = &UObject::FindFunctionChecked;
    Escape(&FindFunctionPointer);
    Escape(FindFieldInHash(Class, &Class->FieldHash, Name));
    Escape(FindFieldInHash((UClass *)Struct, &((UClass *)Struct)->FieldHash, Name));
    Escape(Cast<AActor>(Object));
    Escape(Cast<AActor>(Struct));
    Escape(Cast<UClass>(Object));
    Escape(Cast<UClass>(Struct));
    if (Struct->IsChildOf(Class) || Class->IsChildOf(Struct))
        Escape(Struct);
    TPropertyIterator It(Struct);
    ++It;
    Escape(*It);
}

void Driver_ActorChannelActors(APlayerController *Actor, APlayerController *Other,
                               UNetConnection *Connection)
{
    Actor->ClearPair(Connection);
    Other->ClearPair(Connection);
    Escape(Actor->GetTopPlayerOwner());
    Escape(Other->GetTopPlayerOwner());
    Actor->eventReadyOnClient();
    Other->eventReadyOnClient();
}

void Driver_ActorChannelCallees(AActor *Actor, UNetConnection *Connection, UActorChannel *Channel)
{
    void (FArray::*EmptyFunction)(INT, INT) = &FArray::Empty;
    Escape(&EmptyFunction);
    Escape(&GMalloc);
    Actor->SetPair(Connection, Channel);
}
