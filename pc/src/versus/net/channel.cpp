// channel.cpp -- UChannel, a numbered stream of bunches over a network connection
//
// A reliable bunch stays in a list of its channel until the other side has acknowledged it. One
// that arrives too early waits in a list too.
#include "channels.h"
#include "net_driver.h"
#include "../core/memory_operators.h"
#include "../core/array_construct.h"
#include "../core/array_remove.h"
#include "../core/array_remove_item.h"
#include "../object/object_destroy.h"

void appMemcpy(void *Dest, const void *Src, INT Count);
#include "../core/array_assign_plain.h"

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }

enum { INDEX_NONE = -1 };
enum {
    RELIABLE_BUFFER = 128       // bunches of one channel that may wait for an answer
};

// TArray<T>::TArray
template<class T> __declspec(noinline) TArray<T>::TArray(const TArray &Other)
    : FArray(Other.ArrayNum, sizeof(T))
{
    appMemcpy(Data, Other.Data, ArrayNum * sizeof(T));
}

// UChannel::RouteDestroy: a connection that goes takes its channels along.
__declspec(noinline) UBOOL UChannel::RouteDestroy()
{
    if (Connection && (Connection->GetFlags() & RF_Unreachable)) {
        ClearFlags(RF_Destroyed);
        if (Connection->ConditionalDestroy())
            return 1;
        SetFlags(RF_Destroyed);
    }
    return 0;
}

// UChannel::SetClosingFlag
void UChannel::SetClosingFlag()
{
    Closing = 1;
}

// UChannel::Close
void UChannel::Close()
{
    if (!Closing && (Connection->State == USOCK_Open || Connection->State == USOCK_Pending)) {
        FOutBunch CloseBunch(this, 1);
        CloseBunch.bReliable = 1;
        SendBunch(&CloseBunch, 0);
    }
}

// UChannel::Destroy
void UChannel::Destroy()
{
    for (FOutBunch *Out = OutRec, *NextOut; Out; Out = NextOut) {
        NextOut = Out->Next;
        delete Out;
    }
    for (FInBunch *In = InRec, *NextIn; In; In = NextIn) {
        NextIn = In->Next;
        delete In;
    }
    Connection->OpenChannels.RemoveItem(this);
    Connection->Channels[ChIndex] = 0;
    Connection = 0;
    UObject::Destroy();
}

// UChannel::ReceivedAcks: frees the acknowledged bunches at the head of the list.
void UChannel::ReceivedAcks()
{
    UBOOL bClosed = 0;
    while (OutRec && OutRec->ReceivedAck) {
        bClosed |= OutRec->bClose;
        FOutBunch *Release = OutRec;
        OutRec = OutRec->Next;
        delete Release;
        NumOutRec--;
        Connection->UnAckBunches--;
    }
    if (bClosed || (OpenTemporary && OpenAcked))
        delete this;
}

// UChannel::Tick sends the opening bunches again that have waited more than a second for an answer
void UChannel::Tick()
{
    if (ChIndex == 0 && !OpenAcked) {
        for (FOutBunch *Out = OutRec; Out; Out = Out->Next) {
            if (!Out->ReceivedAck) {
                FLOAT Wait = Connection->Driver->Time - Out->Time;
                if (Wait > 1.f)
                    Connection->SendRawBunch(*Out, 0);
            }
        }
    }
}

// UChannel::ReceivedSequencedBunch
inline UBOOL UChannel::ReceivedSequencedBunch(FInBunch &Bunch)
{
    if (Bunch.bReliable)
        Connection->InReliable[ChIndex] = Bunch.ChSequence;
    if (!Closing)
        ReceivedBunch(Bunch);
    if (Bunch.bClose) {
        delete this;
        return 1;
    }
    return 0;
}

// UChannel::ReceivedRawBunch puts the bunches in sequence.
void UChannel::ReceivedRawBunch(FInBunch &Bunch)
{
    if (Bunch.bReliable
        && BestSignedDifference(Bunch.ChSequence, Connection->InReliable[ChIndex] + 1,
                                MAX_CHSEQUENCE) != 0) {
        FInBunch **InPtr;
        for (InPtr = &InRec; *InPtr; InPtr = &(*InPtr)->Next) {
            INT Difference =
                BestSignedDifference(Bunch.ChSequence, (*InPtr)->ChSequence, MAX_CHSEQUENCE);
            if (Difference == 0)
                return;
            if (Difference < 0)
                break;
        }
        FInBunch *New = new (L"FInBunch") FInBunch(Bunch);
        New->Next = *InPtr;
        *InPtr = New;
        NumInRec++;
    } else {
        if (ReceivedSequencedBunch(Bunch))
            return;
        while (InRec) {
            if (InRec->ChSequence != Connection->InReliable[ChIndex] + 1)
                break;
            FInBunch *Release = InRec;
            InRec = InRec->Next;
            NumInRec--;
            UBOOL bDeleted = ReceivedSequencedBunch(*Release);
            delete Release;
            if (bDeleted)
                return;
        }
    }
}

// FBitReader::FBitReader
__declspec(noinline) FBitReader::FBitReader(const FBitReader &Other)
    : FArchive(Other), Buffer(Other.Buffer), Num(Other.Num), Pos(Other.Pos)
{
}

// FInBunch::FInBunch
__declspec(noinline) FInBunch::FInBunch(const FInBunch &Other)
    : FBitReader(Other), Next(Other.Next), Connection(Other.Connection), ChIndex(Other.ChIndex),
      ChType(Other.ChType), ChSequence(Other.ChSequence), PacketId(Other.PacketId),
      bOpen(Other.bOpen), bClose(Other.bClose), bReliable(Other.bReliable)
{
}

// FArchive::FArchive
__declspec(noinline) FArchive::FArchive(const FArchive &Other)
    : ArVer(Other.ArVer), ArNetVer(Other.ArNetVer), ArLicenseeVer(Other.ArLicenseeVer),
      ArIsLoading(Other.ArIsLoading), ArIsSaving(Other.ArIsSaving), ArIsTrans(Other.ArIsTrans),
      ArIsPersistent(Other.ArIsPersistent), ArForEdit(Other.ArForEdit),
      ArForClient(Other.ArForClient), ArForServer(Other.ArForServer), ArIsError(Other.ArIsError),
      ArIsCriticalError(Other.ArIsCriticalError), unk_34(Other.unk_34),
      MaxTextLength(Other.MaxTextLength), Limit(Other.Limit)
{
}

// FBitWriter::operator=
__declspec(noinline) FBitWriter &FBitWriter::operator=(const FBitWriter &Other)
{
    Buffer = Other.Buffer;
    Num = Other.Num;
    Max = Other.Max;
    return *this;
}

// UChannel::SendBunch joins the bunch with the last one when both are of this channel and fit
// into the packet. A reliable bunch is kept until its packet is acknowledged.
__declspec(noinline) INT UChannel::SendBunch(FOutBunch *Bunch, UBOOL Merge)
{
    OutBytes += Bunch->GetNumBytes();
    if (OpenPacketId == INDEX_NONE && OpenedLocally) {
        Bunch->bOpen = 1;
        OpenTemporary = !Bunch->bReliable;
    }

    FOutBunch *OutBunch = 0;
    if (Merge && Connection->LastOut.ChIndex == Bunch->ChIndex && Connection->AllowMerge
        && Connection->LastEnd.Num && Connection->LastEnd.Num == Connection->Out.GetNumBits()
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
            Connection->UnAckBunches++;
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

    // The members one by one: the assignment above is a call, this one stands in line.
    FOutBunch &Last = Connection->LastOut;
    Last.Buffer = OutBunch->Buffer;
    Last.Num = OutBunch->Num;
    Last.Max = OutBunch->Max;
    Last.Next = OutBunch->Next;
    Last.Channel = OutBunch->Channel;
    Last.Time = OutBunch->Time;
    Last.ChIndex = OutBunch->ChIndex;
    Last.ChType = OutBunch->ChType;
    Last.ChSequence = OutBunch->ChSequence;
    Last.PacketId = OutBunch->PacketId;
    Last.bOpen = OutBunch->bOpen;
    Last.bClose = OutBunch->bClose;
    Last.bReliable = OutBunch->bReliable;
    Last.ReceivedAck = OutBunch->ReceivedAck;
    Connection->LastEnd = FBitWriterMark(Connection->Out);
    return PacketId;
}

// UChannel::IsNetReady
UBOOL UChannel::IsNetReady(UBOOL Saturate)
{
    if (NumOutRec >= RELIABLE_BUFFER - 1)
        return 0;
    return Connection->IsNetReady(Saturate);
}

// UChannel::IsKnownChannelType
UBOOL UChannel::IsKnownChannelType(INT Type)
{
    return Type >= 0 && Type < CHTYPE_MAX && ChannelClasses[Type];
}

// UChannel::ReceivedNak sends the bunches of a lost packet again.
void UChannel::ReceivedNak(INT NakPacketId)
{
    for (FOutBunch *Out = OutRec; Out; Out = Out->Next)
        if (Out->PacketId == NakPacketId && !Out->ReceivedAck)
            Connection->SendRawBunch(*Out, 0);
}

// UChannel::Init
void UChannel::Init(UNetConnection *InConnection, INT InChIndex, UBOOL InOpenedLocally)
{
    Connection = InConnection;
    ChIndex = InChIndex;
    OpenedLocally = InOpenedLocally;
    OpenPacketId = INDEX_NONE;
    unk_3c = Connection->NegotiatedVer;
}

// Scaffolding for the link, not part of the units; the program takes the allocator's address.
#pragma inline_depth(0)
void Escape(void *);
INT Driver_Channel(UChannel *Channel, UChannel *Other, FInBunch *In, FOutBunch *Out, INT Number)
{
    Escape(&GMalloc);
    Channel->UChannel::Init(Other->Connection, Number, 1);
    Channel->UChannel::Tick();
    Channel->UChannel::ReceivedNak(Number);
    Channel->UChannel::Close();
    Channel->ReceivedRawBunch(In[0]);
    Other->ReceivedRawBunch(In[1]);
    Channel->ReceivedAcks();
    Other->ReceivedAcks();
    Channel->SendBunch(Out, Number);
    Other->SendBunch(Out + 1, 0);
    return Channel->IsNetReady(Number) + Other->IsNetReady(0) + Channel->IsNetReady(1)
           + UChannel::IsKnownChannelType(Number) + UChannel::IsKnownChannelType(Number ^ 3)
           + Channel->RouteDestroy() + Other->RouteDestroy();
}
#pragma inline_depth()
