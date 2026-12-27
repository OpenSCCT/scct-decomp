// remote_function_send.cpp -- AActor::ProcessRemoteFunction sends the calls of script functions to
// the other machines

#include "remote_function.h"

// SendFunctionCall (name invented): writes the number of Function and its parameters into a
// bunch for the actor's channel on Connection. With a Stack the parameters are still code to run.
static void SendFunctionCall(AActor *Actor, UNetConnection *Connection, UFunction *Function,
                             BYTE *Parms, FFrame *Stack, UBOOL bServer)
{
    FClassNetCache *ClassCache = Connection->PackageMap->GetClassNetCache(Actor->GetClass());
    if (!ClassCache)
        return;
    FFieldNetCache *FieldCache = ClassCache->GetFromField(Function);
    if (!FieldCache)
        return;

    UActorChannel *Channel = Actor->FindChannel(Connection);
    if (!Channel) {
        if (!bServer)
            return;
        Channel = (UActorChannel *)Connection->CreateChannel(CHTYPE_Actor, 1, INDEX_NONE);
        if (!Channel)
            return;
        Channel->SetChannelActor(Actor);
    }
    if (Channel->OpenPacketId == INDEX_NONE) {
        if (!bServer)
            return;
        Channel->ReplicateActor();
    }

    static FOutBunch Bunch;
    Bunch.Init(Channel, 0, 0);
    Bunch.WriteInt(FieldCache->FieldNetIndex, ClassCache->GetMaxIndex());

    if (Stack) {
        appMemzero(Parms, Function->ParmsSize);
        for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(Function);
             It && (It->PropertyFlags & (CPF_Param | CPF_ReturnParam)) == CPF_Param; ++It)
            Stack->Step(Stack->Object, Parms + It->Offset);
    }

    for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(Function);
         It && (It->PropertyFlags & (CPF_Param | CPF_ReturnParam)) == CPF_Param; ++It) {
        if (Connection->PackageMap->ObjectToIndex(*It) != INDEX_NONE) {
            UBOOL bSend = 1;
            if (!(It->GetClass()->ClassFlags & CLASS_IsAUBoolProperty)) {
                bSend = !It->Identical(Parms + It->Offset, 0);
                Bunch.WriteBit(bSend);
            }
            if (bSend)
                It->NetSerializeItem(Bunch, Connection->PackageMap, Parms + It->Offset);
        }
    }

    if (Function->FunctionFlags & FUNC_Reliable)
        Bunch.bReliable = 1;
    if (!Bunch.IsError())
        Channel->SendBunch(&Bunch, 1);
}

// AActor::ProcessRemoteFunction: sends the call of a replicated function to the machines that run
// it. Returns whether the function does not run here.
UBOOL AActor::ProcessRemoteFunction(UFunction *Function, void *Parms, FFrame *Stack)
{
    if ((Function->FunctionFlags & FUNC_NoObject) || bDeleteMe
        || Level->NetMode == NM_Standalone)
        return 0;
    UBOOL bAbsorb = Role <= ROLE_SimulatedProxy && !(Function->FunctionFlags & FUNC_LocalCopy);
    if (!(Function->FunctionFlags & FUNC_Net))
        return bAbsorb;

    APlayerController *Top = GetTopOwner();
    UNetConnection *OwnerConnection = 0;
    if (Role == ROLE_Authority && !(Function->FunctionFlags & FUNC_AllClients)) {
        if (!Top)
            return bAbsorb;
        OwnerConnection = Cast<UNetConnection>(Top->Player);
        if (!OwnerConnection)
            return bAbsorb;
    }

    while (Function->GetSuperFunction())
        Function = Function->GetSuperFunction();
    UBOOL bReplicate = 0;
    FFrame(this, Function->GetOwnerClass(), Function->RepOffset, 0).Step(this, &bReplicate);
    if (!bReplicate)
        return bAbsorb;

    UBOOL bServer = Level->NetMode == NM_DedicatedServer || Level->NetMode == NM_ListenServer;
    UNetConnection *Connection = bServer ? OwnerConnection
                                         : GetLevel()->NetDriver->ServerConnection;

    TArray<UNetConnection *> Connections;
    if (Function->FunctionFlags & FUNC_AllClients)
        Connections = XLevel->NetDriver->ClientConnections;
    else
        Connections.AddItem(Connection);
    for (INT i = 0; i < Connections.Num(); i++) {
        UNetConnection *Target = Connections(i);
        if (Target && ((Function->FunctionFlags & FUNC_Reliable) || Target->IsNetReady(0))
            && (!(Function->FunctionFlags & FUNC_AllClients) || FindChannel(Target)))
            SendFunctionCall(this, Target, Function, (BYTE *)Parms, Stack, bServer);
    }
    if ((Function->FunctionFlags & FUNC_AllClients) && Level->NetMode == NM_ListenServer)
        return 0;
    return 1;
}

// Scaffolding for the link, not part of the units.
UBOOL Driver_129830(AActor *Actor, UFunction *Function, void *Parms, FFrame *Stack)
{
    return Actor->AActor::ProcessRemoteFunction(Function, Parms, Stack);
}

// The link derives the registers a function takes its arguments in from its body.

// The link reads the functions below as context. Other sources record them.

// FClassNetCache::GetFromField, 0xe1b50. The object's index is its hash.
__declspec(noinline) FFieldNetCache *FClassNetCache::GetFromField(UObject *Field)
{
    FFieldNetCache *Result = 0;
    for (FClassNetCache *Cache = this; Cache; Cache = Cache->Super) {
        Result = Cache->FieldMap.FindRef(Field);
        if (Result)
            break;
    }
    return Result;
}

// The copy of an array of pointers, 0x1100b0
__declspec(noinline) TArray<UNetConnection *> &TArray<UNetConnection *>::operator=(
    const TArray<UNetConnection *> &Other)
{
    if (this != &Other) {
        FArray::Empty(sizeof(UNetConnection *), Other.ArrayNum);
        appMemcpy(Data, Other.Data, sizeof(UNetConnection *) * Other.ArrayNum);
        ArrayNum = Other.ArrayNum;
    }
    return *this;
}

// TArray::~TArray for pointers, 0x17bf30
__declspec(noinline) TArray<UNetConnection *>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(UNetConnection *));
}

// TArray::AddItem for pointers, 0x1efa0
__declspec(noinline) INT TArray<UNetConnection *>::AddItem(UNetConnection *const &Item)
{
    INT Index = FArray::Add(1, sizeof(UNetConnection *));
    (*this)(Index) = Item;
    return Index;
}

// Scaffolding for the link, not part of the unit.
void *Driver_remote_function_callees(FClassNetCache *Cache, UObject *Field)
{
    return Cache->GetFromField(Field);
}
