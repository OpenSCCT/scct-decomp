// actor_channel.cpp -- sending what changed in a replicated actor

#include "actor_channel.h"
#include "../core/mem_mark.h"

// UActorChannel::ReplicateActor
void UActorChannel::ReplicateActor()
{
    UClass *ActorClass = Actor->GetClass();
    static FOutBunch Bunch;
    UBOOL bHaveBunch = 0;
    UBOOL bReliable = 0;
    UBOOL bClose = 0;

    if (OpenPacketId != -1) {
        Actor->bNetInitial = 0;
        if (!bSpawnAcked && OpenAcked) {
            // Now that the other end has the actor, everything it may have missed goes out again.
            bSpawnAcked = 1;
            for (INT i = Retirement.Num() - 1; i >= 0; i--)
                if (Retirement(i).OutPacketId != -1 && !Retirement(i).Reliable)
                    Dirty.AddUniqueItem(i);
        }
    } else {
        Actor->bNetInitial = 1;
        bClose = Actor->bNetTemporary;
        bReliable = !Actor->bNetTemporary;
    }

    Actor->bNetOwner = 0;
    APlayerController *Top = Actor->GetTopPlayerOwner();
    UPlayer *Player = Top ? Top->Player : 0;
    Actor->bNetOwner = Connection->Driver->ServerConnection
                           ? Player->IsA(UViewport::StaticClass()) : (Player == Connection);

    // The first bunch names a placed actor, or the class and position of a spawned one.
    if (Actor->bNetInitial && OpenedLocally) {
        Bunch.Init(this, bClose, bReliable);
        bHaveBunch = 1;
        if (Actor->bStatic || Actor->bNoDelete) {
            Bunch << *(UObject **)&Actor;
        } else {
            Bunch << *(UObject **)&ActorClass;
            SerializeInitialMovement(Bunch, this, Actor->Location, Actor->Rotation,
                                     Actor->bNetInitialRotation);
        }
    }

    // Only the owner's end predicts the actor by itself.
    BYTE ActualRemoteRole = Actor->RemoteRole;
    if (Actor->RemoteRole == ROLE_AutonomousProxy && Actor->Instigator
        && !Actor->Instigator->bNetOwner && !Actor->bNetOwner)
        Actor->RemoteRole = ROLE_SimulatedProxy;

    Actor->bNetDirty = bActorDirty || Actor->bNetInitial;
    Actor->bNetInitial = Actor->bNetInitial || bResendInitial;
    bActorMustStayDirty = 0;
    bResendInitial = 0;

    // The properties that differ from the last sent values, then the ones lost on the way.
    FMemMark Mark(GMem);
    INT *Reps = (INT *)GMem.PushBytes(Retirement.Num() * sizeof(INT), 8);
    UBOOL bFull = 0;
    INT *RepEnd = Actor->GetOptimizedRepList(
        Recent.Num() ? &Recent(0) : &ActorClass->Defaults(0), &Retirement(0), Reps,
        Connection->PackageMap, this);
    for (INT i = Dirty.Num() - 1; i >= 0; i--) {
        INT Index = Dirty(i);
        INT *Rep;
        for (Rep = Reps; Rep < RepEnd; Rep++)
            if (*Rep == Index)
                break;
        if (Rep == RepEnd)
            *RepEnd++ = Index;
    }

    TArray<INT> StillDirty;
    if (!bHaveBunch && Reps != RepEnd) {
        Bunch.Init(this, bClose, bReliable);
        bHaveBunch = 1;
    }
    for (INT *Rep = Reps; Rep < RepEnd; Rep++) {
        INT RepIndex = *Rep;
        UProperty *Property = ActorClass->ClassReps(RepIndex).Property;
        INT Index = ActorClass->ClassReps(RepIndex).Index;
        INT Offset = Property->Offset + Index * Property->ElementSize;

        // Each end's role is the other end's remote role.
        FFieldNetCache *FieldCache;
        if (Property->GetFName() == NAME_Role)
            FieldCache = ActorClassCache->GetFromField(Connection->Driver->RemoteRoleProperty);
        else if (Property->GetFName() == NAME_RemoteRole)
            FieldCache = ActorClassCache->GetFromField(Connection->Driver->RoleProperty);
        else
            FieldCache = ActorClassCache->GetFromField(Property);

        FBitWriterMark BunchMark(Bunch);
        Bunch.WriteInt(FieldCache->FieldNetIndex, ActorClassCache->GetMaxIndex());
        if (Property->ArrayDim != 1) {
            BYTE Element = Index;
            Bunch << Element;
        }
        UBOOL bMapped =
            Property->NetSerializeItem(Bunch, Connection->PackageMap, (BYTE *)Actor + Offset);
        if (Bunch.IsError()) {
            BunchMark.Pop(Bunch);
            RepEnd = Rep;
            bFull = 1;
            break;
        }
        if (Recent.Num()) {
            if (bMapped)
                Property->CopySingleValue(&Recent(Offset), (BYTE *)Actor + Offset);
            else
                StillDirty.AddUniqueItem(RepIndex);
        }
    }

    if (bHaveBunch && Bunch.GetNumBits()) {
        INT PacketId = SendBunch(&Bunch, 1);
        for (INT *Sent = Reps; Sent < RepEnd; Sent++) {
            for (INT i = 0; i < Dirty.Num(); i++)
                if (Dirty(i) == *Sent)
                    Dirty.Remove(i--);
            FPropertyRetirement &Retire = Retirement(*Sent);
            Retire.OutPacketId = PacketId;
            Retire.Reliable = Bunch.bReliable;
        }
        if (Actor->bNetTemporary)
            Connection->SentTemporaries.AddItem(Actor);
    }
    for (INT j = 0; j < StillDirty.Num(); j++)
        Dirty.AddUniqueItem(StillDirty(j));

    if (!bFull)
        LastUpdateTime = Connection->Driver->Time;
    bResendInitial = Actor->bNetInitial
                     && (bFull || (!Actor->bNetTemporary && bActorMustStayDirty));
    bActorDirty = bActorMustStayDirty || bFull;
    Actor->bNetOwner = 0;
    Actor->RemoteRole = ActualRemoteRole;
    Actor->bNetDirty = 0;
    Mark.Pop();
}

// Scaffolding for the link, not part of the unit.
void Driver_ReplicateActor(UActorChannel *Channel, UActorChannel *Other)
{
    Channel->ReplicateActor();
    Other->ReplicateActor();
}

// The link derives the registers a function takes its arguments in from its body.

// The link reads the functions below as context. Other sources record them.

// FClassNetCache::GetFromField, 0xe1b50 (name invented)
FFieldNetCache *FClassNetCache::GetFromField(UObject *Field)
{
    FFieldNetCache *Result = 0;
    for (FClassNetCache *Cache = this; Cache; Cache = Cache->Super) {
        Result = Cache->Map.FindRef(Field);
        if (Result)
            break;
    }
    return Result;
}

// TArray<INT>::AddUniqueItem, 0xc9bb0
template <class T> __declspec(noinline) INT TArray<T>::AddUniqueItem(const T &Item)
{
    INT Index;
    for (Index = 0; Index < Num(); Index++)
        if ((*this)(Index) == Item)
            return Index;
    Index = Add();
    (*this)(Index) = Item;
    return Index;
}
template INT TArray<INT>::AddUniqueItem(const INT &Item);

// FArray::Remove, 0x119c0
extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, size_t Count);
__declspec(noinline) void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (!ArrayNum) {
                GMalloc->Free(Data);
                Data = 0;
            } else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_ReplicateActorCallees(FClassNetCache *Cache, FClassNetCache *Other, UObject *Field,
                                  TArray<INT> *Array, TArray<INT> *Second)
{
    Escape(&GMalloc);
    Escape(Cache->GetFromField(Field));
    Escape(Other->GetFromField(Cache->Class));
    INT Item = Array->Num();
    Array->AddUniqueItem(Item);
    Second->AddUniqueItem(Second->Num());
    void (FArray::*Function)(INT, INT, INT) = &FArray::Remove;
    Escape(&Function);
}
