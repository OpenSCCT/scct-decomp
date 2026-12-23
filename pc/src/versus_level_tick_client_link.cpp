// versus_level_tick_client_link.cpp -- callees of ULevel::ServerTickClient, as link context
//
// The link derives the registers a function takes its arguments in from its body.
#include "versus_level_tick_layout.h"
#include "versus_mem_stack.h"
#include "versus_app_memzero.h"
#include "versus_core_output_device.h"

// AActor::FindChannel, 0x92150 (name invented)
__declspec(noinline) UActorChannel *AActor::FindChannel(UNetConnection *Connection)
{
    if (bMustInitNetChannels)
        return 0;
    for (INT i = 0; i < 4; i++)
        if (ActorNetChannels[i].ActorConnection == Connection)
            return ActorNetChannels[i].NetChannel;
    return 0;
}

// Cast to USkeletalMesh, 0x117c60
__declspec(noinline) USkeletalMesh *CastToSkeletalMesh(UObject *Object)
{
    return Cast<USkeletalMesh>(Object);
}

// UChannel::IsNetReady, 0xe0480
__declspec(noinline) UBOOL UChannel::IsNetReady(UBOOL Saturate)
{
    // If saturation allowed, ignore queued byte count.
    if (NumOutRec >= 127)
        return 0;
    return Connection->IsNetReady(Saturate);
}

// FMemStack::FreeChunks, 0x57830
void FMemStack::FreeChunks(FTaggedMemory *NewTopChunk)
{
    while (TopChunk != NewTopChunk) {
        FTaggedMemory *RemoveChunk = TopChunk;
        TopChunk = TopChunk->Next;
        RemoveChunk->Next = UnusedChunks;
        UnusedChunks = RemoveChunk;
    }
    if (TopChunk) {
        Top = TopChunk->Data;
        End = Top + TopChunk->DataSize;
    } else {
        Top = 0;
        End = 0;
    }
}

extern UClass  *ChannelClasses[];       // by channel type
extern UObject *GObjTransientPkg;

inline UObject *StaticConstructObject(UClass *ObjectClass, UObject *Outer, FName Name = NAME_None,
                                      DWORD Flags = 0, UObject *Template = 0,
                                      FOutputDevice *Error = GError)
{
    UObject *Object = UObject::StaticAllocateObject(ObjectClass, Outer, Name, Flags, Template,
                                                    Error, 0, 0);
    if (Object)
        ObjectClass->ClassConstructor(Object);
    return Object;
}

// UNetConnection::CreateChannel, 0x10e450
__declspec(noinline) UChannel *UNetConnection::CreateChannel(EChannelType Type,
                                                             UBOOL bOpenedLocally,
                                                             INT ChannelIndex)
{
    if (Type == CHTYPE_Control) {
        ChannelIndex = 0;
    } else if (ChannelIndex == -1) {
        for (ChannelIndex = 1; ChannelIndex < MAX_CHANNELS; ChannelIndex++)
            if (!Channels[ChannelIndex])
                break;
        if (ChannelIndex == MAX_CHANNELS)
            return 0;
    }
    UChannel *Channel = (UChannel *)StaticConstructObject(ChannelClasses[Type], GObjTransientPkg);
    Channel->Init(this, ChannelIndex, bOpenedLocally);
    Channels[ChannelIndex] = Channel;
    OpenChannels.AddItem(Channel);
    return Channel;
}

// FAKEMATCH: UActorChannel::SetChannelActor, 0xe0910, which clears the properties of its shadow copy
// of the actor. As in the original, the assembly of appMemzero keeps the arguments on the stack.
__declspec(noinline) void UActorChannel::SetChannelActor(AActor *InActor)
{
    Actor = InActor;
    appMemzero(unk_88, sizeof(unk_88));
}

// FAKEMATCH: UActorChannel::ReplicateActor, 0xe1300. The original also keeps its argument on the
// stack.
__declspec(noinline) void UActorChannel::ReplicateActor()
{
    bActorDirty = 0;
    appMemzero(unk_7e, sizeof(unk_7e));
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);     // the original's list of unused chunks is used elsewhere as well

UObject *Driver_130730_callees(AActor *Actor, UNetConnection *Connection, FMemStack *Mem, INT I)
{
    Escape(&FMemStack::UnusedChunks);
    UObject *Result = Actor->FindChannel(Connection);
    Result = CastToSkeletalMesh(Result);
    Mem->FreeChunks(Mem->TopChunk->Next);
    if (((UChannel *)Result)->IsNetReady(I))
        Result = Connection->CreateChannel((EChannelType)I, I, I);
    return Result;
}
