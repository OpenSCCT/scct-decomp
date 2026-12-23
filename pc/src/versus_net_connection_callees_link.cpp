// versus_net_connection_callees_link.cpp -- what UNetConnection calls, linked in as context
//
// Never a unit of its own. Each body is retail's at the offset above it; most are recorded in
// other files under other class names. The link picks each caller's registers from them.
#include "versus_net_connection_types.h"

extern "C" void *__cdecl _alloca(unsigned int);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned int);
#pragma intrinsic(memcpy)
void appMemcpy(void *Dest, const void *Src, INT Count);
inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

enum { MAX_BUNCH_OVERHEAD_BITS = 0x51 };
enum { RELIABLE_BUFFER = 128 };

// 0x10dfb0
__declspec(noinline) void UNetConnection::PurgeAcks()
{
    for (INT i = 0; i < ResendAcks.Num(); i++)
        SendAck(ResendAcks(i), 0);
    ResendAcks.Empty(32);
}

// 0x10d970
__declspec(noinline) void UNetConnection::ReceivedNak(INT NakPacketId)
{
    for (INT i = OpenChannels.Num() - 1; i >= 0; i--) {
        UChannel *Channel = OpenChannels(i);
        Channel->ReceivedNak(NakPacketId);
        if (Channel->OpenPacketId == NakPacketId)
            Channel->ReceivedAcks();
    }
}

// 0xdfcb0
void UChannel::ReceivedAcks()
{
    INT DoClose = 0;
    while (OutRec && OutRec->ReceivedAck) {
        DoClose |= OutRec->bClose;
        FOutBunch *Release = OutRec;
        OutRec = OutRec->Next;
        delete Release;
        NumOutRec--;
        Connection->unk_b8--;
    }
    if (DoClose || (OpenTemporary && OpenAcked))
        delete this;
}

// 0xe04e0
UBOOL UChannel::IsKnownChannelType(INT Type)
{
    if (Type >= 0 && Type < CHTYPE_MAX && ChannelClasses[Type])
        return 1;
    return 0;
}

// 0x10ed60
__declspec(noinline) void AActor::eventUnknown83f93(INT A)
{
    struct { INT A; } Parms;
    Parms.A = A;
    ProcessEvent(FindFunctionChecked(FName(NAME_RecoveredServerConnection)), &Parms);
}

// 0xcab00
__declspec(noinline) void UTravelNotify::eventUnknown1411(BYTE A)
{
    struct { BYTE A; } Parms;
    Parms.A = A;
    ProcessEvent(FindFunctionChecked(FName(NAME_ErrorEventLAN)), &Parms);
}

// 0x14a580
FOutBunch::FOutBunch(UChannel *InChannel, UBOOL bInClose)
    : FBitWriter(InChannel->Connection->MaxPacket - MAX_BUNCH_OVERHEAD_BITS), Channel(InChannel),
      ChIndex(InChannel->ChIndex), ChType(InChannel->ChType), bOpen(0), bClose((BYTE)bInClose),
      bReliable(0)
{
    if (Channel->NumOutRec >= RELIABLE_BUFFER - 1 + bClose)
        ArIsError = 1;
}

// 0xe0090
INT UChannel::SendBunch(FOutBunch *Bunch, UBOOL Merge)
{
    unk_48 += Bunch->GetNumBytes();
    if (OpenPacketId == INDEX_NONE && OpenedLocally) {
        Bunch->bOpen = 1;
        OpenTemporary = !Bunch->bReliable;
    }
    FOutBunch *OutBunch = 0;
    if (Merge && Connection->LastOut.ChIndex == Bunch->ChIndex && Connection->AllowMerge
        && Connection->LastEnd.GetNumBits()
        && Connection->LastEnd.GetNumBits() == Connection->Out.GetNumBits()
        && Connection->Out.GetNumBits() + Bunch->GetNumBits() + 65 <= Connection->MaxPacket) {
        Connection->LastOut.SerializeBits(Bunch->GetData(), Bunch->GetNumBits());
        Connection->LastOut.bReliable |= Bunch->bReliable;
        Connection->LastOut.bOpen |= Bunch->bOpen;
        Connection->LastOut.bClose |= Bunch->bClose;
        OutBunch = Connection->LastOutBunch;
        Bunch = &Connection->LastOut;
        Connection->LastStart.Pop(Connection->Out);
        Connection->OutBunAcc--;
    }
    if (Bunch->bReliable) {
        if (!OutBunch) {
            Bunch->Next = 0;
            Bunch->ChSequence = ++Connection->OutReliable[ChIndex];
            NumOutRec++;
            Connection->unk_b8++;
            OutBunch = new (L"FOutBunch") FOutBunch(*Bunch);
            FOutBunch **OutLink;
            for (OutLink = &OutRec; *OutLink; OutLink = &(*OutLink)->Next)
                ;
            *OutLink = OutBunch;
        } else {
            Bunch->Next = OutBunch->Next;
            *OutBunch = *Bunch;
        }
        Connection->LastOutBunch = OutBunch;
    } else {
        OutBunch = Bunch;
        Connection->LastOutBunch = 0;
    }
    OutBunch->ReceivedAck = 0;
    INT PacketId = Connection->SendRawBunch(*OutBunch, 1);
    if (OpenPacketId == INDEX_NONE && OpenedLocally)
        OpenPacketId = PacketId;
    if (OutBunch->bClose)
        SetClosingFlag();
    Connection->LastOut = *OutBunch;
    Connection->LastEnd = FBitWriterMark(Connection->Out);
    return PacketId;
}

// 0xc550
template <> __declspec(noinline) TArray<FString>::TArray(const TArray &Other)
{
    ArrayMax = Other.ArrayNum;
    Data = ArrayMax ? GMalloc->Malloc(ArrayMax * sizeof(FString), L"Farray::protectedcstor") : 0;
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new (&(*this)(Add())) FString(Other(i));
}

// 0x17bf30, one body for every array of pointers
template <> __declspec(noinline) TArray<AActor *>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(AActor *));
}
template <> __declspec(noinline) TArray<UChannel *>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(UChannel *));
}

// 0xca9b0
FURL::FURL(const FURL &Other)
    : Protocol(Other.Protocol), Host(Other.Host), Port(Other.Port), Map(Other.Map), Op(Other.Op),
      Portal(Other.Portal), Valid(Other.Valid)
{
}

// 0xa7d70
FURL::~FURL()
{
}

// 0x3eb10
UPackageMap::UPackageMap() : NameIndices()
{
}

// 0x85800: at most 0x48 bytes of a record, unpacked from the stack
void LoadMovementRecord(FMovementRecord *Record, const void *Source, INT Size)
{
    if (Size > 0x48)
        Size = 0x48;
    void *Buffer = _alloca((Size + 3) & ~3);
    memcpy(Buffer, Source, Size);
    UnpackMovementRecord(Buffer, Size);
    Record->Data[0] = 0;
}

// 0x10c760
FMovementRecord *UNetConnection::GetMovementRecord(BYTE Key)
{
    if (Key == MovementKeys[0])
        return &MovementRecords[0];
    if (Key == MovementKeys[1])
        return &MovementRecords[1];
    INT Index = 1 - CurrentMovement;
    CurrentMovement = Index;
    MovementKeys[Index] = Key;
    FMovementRecord *Record = &MovementRecords[Index];
    LoadMovementRecord(Record, GMovementSources[Key], 0x48);
    return Record;
}

// 0x10c7d0
void UNetConnection::UpdateMovement()
{
    if (--MovementCountdown < 0) {
        MovementCountdown = rand() * 999 / 0x7fff;
        FLOAT Fraction = rand() * (1.f / 0x7fff);
        BYTE Key = (BYTE)(INT)(GMovementCount * Fraction);
        if (Key == MovementKeys[0])
            CurrentMovement = 0;
        else if (Key == MovementKeys[1])
            CurrentMovement = 1;
        else
            GetMovementRecord(Key);
    }
}

// Scaffolding for the link.
void Escape(void *);
void Driver_net_connection_callees(UNetConnection *C, UNetConnection *D, FMovementRecord *Record,
                                   const void *Source, INT N)
{
    LoadMovementRecord(Record, Source, N);
    Escape(C->GetMovementRecord(N));
    C->UpdateMovement();
    D->UpdateMovement();
}
