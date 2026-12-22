// versus_actor_channel_received_bunch.cpp -- applying a bunch of data to a replicated actor
#include "versus_actor_channel.h"
#include "versus_app_memzero.h"

template <class T> inline void Exchange(T &A, T &B)
{
    const T Temp = A;
    A = B;
    B = Temp;
}

// UStruct::IsChildOf, 0x158b0. An inline member that the link keeps out of line: its callers then
// expect eax, ecx and edx to be lost.
inline UBOOL UStruct::IsChildOf(const UStruct *SomeBase) const
{
    for (const UStruct *Struct = this; Struct; Struct = Struct->GetSuperStruct())
        if (Struct == SomeBase)
            return 1;
    return 0;
}

// UActorChannel::ReceivedBunch
void UActorChannel::ReceivedBunch(FInBunch &Bunch)
{
    if (Broken || bTornOff)
        return;

    // The first bunch names the actor, or the class to spawn and where.
    UBOOL bSpawnedNewActor = 0;
    if (!Actor) {
        if (!Bunch.bOpen) {
            GWarn->Logf(L"New actor channel received non-open packet: %i/%i/%i", Bunch.bOpen,
                        Bunch.bClose, Bunch.bReliable);
            Broken = 1;
            return;
        }
        UObject *Object;
        Bunch << Object;
        AActor *InActor = Cast<AActor>(Object);
        if (!InActor) {
            UClass *ActorClass = Cast<UClass>(Object);
            if (!ActorClass || !ActorClass->IsChildOf(&AActor::PrivateStaticClass)) {
                GWarn->Logf(L"Received invalid actor class");
                Broken = 1;
                return;
            }
            FVector Location;
            FRotator Rotation(0, 0, 0);
            SerializeInitialMovement(Bunch, 0, Location, Rotation,
                                     ((AActor *)&ActorClass->Defaults(0))->bNetInitialRotation);
            InActor = Level->SpawnActor(ActorClass, NAME_None, Location, Rotation, 0, 1, 1, 0, 0);
            bSpawnedNewActor = 1;
        }
        SetChannelActor(InActor);
    }

    // The actor has its owner here if the owner's player is on this end or on the other.
    Actor->bNetOwner = 0;
    APlayerController *Top = Actor->GetTopPlayerOwner();
    UPlayer *Player = Top ? Top->Player : 0;
    if (Connection->Driver->ServerConnection) {
        if (Player && Player->IsA(UViewport::StaticClass()))
            Actor->bNetOwner = 1;
    } else if (Player == Connection) {
        Actor->bNetOwner = 1;
    }

    INT FieldIndex = Bunch.ReadInt(ActorClassCache->GetMaxIndex());
    FFieldNetCache *FieldCache =
        Bunch.IsError() ? 0 : ActorClassCache->GetFromIndex(FieldIndex);
    while (FieldCache) {
        BYTE Saved[0x90];
        Actor->PreNetReceive(Saved);

        // Property values.
        UProperty *Property;
        while (FieldCache && (Property = CastToProperty(FieldCache->Field)) != 0) {
            BYTE Element = 0;
            if (Property->ArrayDim != 1)
                Bunch << Element;

            // A value older than the last one received is read and dropped.
            BYTE *DestActor = (BYTE *)Actor;
            BYTE *DestRecent = Recent.Num() ? &Recent(0) : 0;
            FPropertyRetirement &Retire = Retirement(Property->RepIndex + Element);
            if (Bunch.PacketId >= Retire.InPacketId) {
                Retire.InPacketId = Bunch.PacketId;
            } else {
                DestActor = 0;
                DestRecent = 0;
            }

            INT Offset = Property->Offset + Element * Property->ElementSize;
            BYTE Value[256];
            BYTE *Data;
            if (DestActor) {
                Data = DestActor + Offset;
            } else {
                Data = Value;
                appMemzero(Data, Property->ElementSize);
            }
            Property->NetSerializeItem(Bunch, Connection->PackageMap, Data);
            if (DestRecent)
                Property->CopyCompleteValue(DestRecent + Offset, Data);

            FieldIndex = Bunch.ReadInt(ActorClassCache->GetMaxIndex());
            FieldCache = Bunch.IsError() ? 0 : ActorClassCache->GetFromIndex(FieldIndex);
        }

        Actor->PostNetReceive(Saved);
        if (bSpawnedNewActor) {
            bSpawnedNewActor = 0;
            Actor->eventPostNetBeginPlay();
        }

        // Function calls.
        while (FieldCache && CastToFunction(FieldCache->Field)) {
            UFunction *Function = Actor->FindFunction(FieldCache->Field->GetFName());

            // The server takes a call only if the script's condition lets the owner send it.
            UBOOL bIgnore = 0;
            if (!Connection->Driver->ServerConnection) {
                UFunction *First = Function;
                while (First->GetSuperFunction())
                    First = First->GetSuperFunction();
                // A block of its own: the shipped editor guards it as "EvalRPCCondition".
                {
                    Exchange(Actor->Role, Actor->RemoteRole);
                    UBOOL bCondition = 0;
                    FFrame Stack(Actor, First->GetOwnerClass(), First->RepOffset, 0);
                    Stack.Step(Actor, &bCondition);
                    Exchange(Actor->Role, Actor->RemoteRole);
                    if (!bCondition || !Actor->bNetOwner)
                        bIgnore = 1;
                }
            }

            BYTE Parms[256];
            TPropertyIterator It(Function);
            if (It)
                appMemzero(Parms, Function->ParmsSize);
            for (; It && ((*It)->PropertyFlags & (CPF_Param | CPF_ReturnParm)) == CPF_Param; ++It) {
                if (Connection->PackageMap->ObjectToIndex(*It) != -1
                    && (((*It)->GetClass()->ClassCastFlags & CASTCLASS_UBoolProperty)
                        || Bunch.ReadBit()))
                    (*It)->NetSerializeItem(Bunch, Connection->PackageMap, Parms + (*It)->Offset);
            }
            if (!bIgnore)
                Actor->ProcessEvent(Function, Parms);
            for (UProperty *Destruct = Function->ConstructorLink; Destruct;
                 Destruct = Destruct->ConstructorLinkNext)
                if (Destruct->Offset < Function->ParmsSize)
                    Destruct->DestroyValue(Parms + Destruct->Offset);

            FieldIndex = Bunch.ReadInt(ActorClassCache->GetMaxIndex());
            FieldCache = Bunch.IsError() ? 0 : ActorClassCache->GetFromIndex(FieldIndex);
        }
    }

    if (Actor) {
        if (Actor->bTearOff && Actor->Level->NetMode == NM_Client) {
            // The actor is this end's own from now on.
            Actor->Role = ROLE_Authority;
            Actor->RemoteRole = ROLE_None;
            bTornOff = 1;
            Actor->ClearPair(Connection);
            Actor->eventTornOff();
            Actor = 0;
        } else if (Connection->Driver && Connection == Connection->Driver->ServerConnection
                   && Connection->State == USOCK_Pending && Actor->bNetOwner
                   && Actor->bIsAPlayerController) {
            Connection->HandleClientPlayer((APlayerController *)Actor);
            ((APlayerController *)Actor)->eventReadyOnClient();
        }
    }
}

// Scaffolding for the link, not part of the unit. The function is reached through the vtable.
void Escape(void *);
void Driver_ReceivedBunch()
{
    void (UActorChannel::*Function)(FInBunch &) = &UActorChannel::ReceivedBunch;
    Escape(&Function);
}
