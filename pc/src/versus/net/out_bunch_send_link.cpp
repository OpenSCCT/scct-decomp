// out_bunch_send_link.cpp -- UChannel::SendBunch (0xe0090) and the bunch copies it makes, as
// link context
//
// The bodies are those of net/channel.cpp. Here the copies retail keeps out of line are
// marked noinline, so that SendBunch takes its arguments in retail's registers when a unit is
// compiled with full inlining.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_assign.h"
#include "../core/array_new.h"
#include "channels.h"

void *appMemcpy(void *Dest, const void *Src, INT Count);

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }

// TArray copy constructor (RVA 0xe1a90), out of line in retail.
template<class T> __declspec(noinline) TArray<T>::TArray(const TArray &Other)
:   FArray(Other.ArrayNum, sizeof(T))
{
    appMemcpy(Data, Other.Data, ArrayNum * sizeof(T));
}

inline __declspec(noinline) FArchive::FArchive(const FArchive &Other)
:   ArVer(Other.ArVer), ArNetVer(Other.ArNetVer), ArLicenseeVer(Other.ArLicenseeVer),
    ArIsLoading(Other.ArIsLoading), ArIsSaving(Other.ArIsSaving), ArIsTrans(Other.ArIsTrans),
    ArIsPersistent(Other.ArIsPersistent), ArForEdit(Other.ArForEdit), ArForClient(Other.ArForClient),
    ArForServer(Other.ArForServer), ArIsError(Other.ArIsError), ArIsCriticalError(Other.ArIsCriticalError),
    unk_34(Other.unk_34), MaxTextLength(Other.MaxTextLength), Limit(Other.Limit)
{
}

__declspec(noinline) FBitWriter &FBitWriter::operator=(const FBitWriter &Other)
{
    Buffer = Other.Buffer;
    Num = Other.Num;
    Max = Other.Max;
    return *this;
}

struct FNetQueue            // unnamed sub-object at UNetConnection+0x68
{
    BYTE unk_0[0x8c];
    INT QueuedBytes;        // 0x8c
};

INT UChannel::SendBunch(FOutBunch *Bunch, UBOOL Merge)
{
    OutBytes += Bunch->GetNumBytes();

    // Set bunch flags.
    if (OpenPacketId == -1 && OpenedLocally)
    {
        Bunch->bOpen = 1;
        OpenTemporary = !Bunch->bReliable;
    }

    // Contemplate merging.
    FOutBunch *OutBunch = 0;
    if (Merge
        && Connection->LastOut.ChIndex == Bunch->ChIndex
        && Connection->AllowMerge
        && Connection->LastEnd.Num
        && Connection->LastEnd.Num == Connection->Out.GetNumBits()
        && Connection->Out.GetNumBits() + Bunch->GetNumBits() + 65 <= Connection->MaxPacket)
    {
        Connection->LastOut.SerializeBits(Bunch->GetData(), Bunch->GetNumBits());
        Connection->LastOut.bReliable |= Bunch->bReliable;
        Connection->LastOut.bOpen |= Bunch->bOpen;
        Connection->LastOut.bClose |= Bunch->bClose;
        OutBunch = Connection->LastOutBunch;
        Bunch = &Connection->LastOut;
        Connection->LastStart.Pop(Connection->Out);
        Connection->OutBunAcc--;
    }

    // Find outgoing bunch index.
    if (Bunch->bReliable)
    {
        if (!OutBunch)
        {
            Bunch->Next = 0;
            Bunch->ChSequence = ++Connection->OutReliable[ChIndex];
            NumOutRec++;
            Connection->UnAckBunches++;
            OutBunch = new(L"FOutBunch") FOutBunch(*Bunch);
            FOutBunch **OutLink;
            for (OutLink = &OutRec; *OutLink; OutLink = &(*OutLink)->Next);
            *OutLink = OutBunch;
        }
        else
        {
            Bunch->Next = OutBunch->Next;
            *OutBunch = *Bunch;
        }
        Connection->LastOutBunch = OutBunch;
    }
    else
    {
        OutBunch = Bunch;
        Connection->LastOutBunch = 0;
    }

    // Send the raw bunch.
    OutBunch->ReceivedAck = 0;
    INT PacketId = Connection->SendRawBunch(*OutBunch, 1);
    if (OpenPacketId == -1 && OpenedLocally)
        OpenPacketId = PacketId;
    if (OutBunch->bClose)
        SetClosingFlag();

    // Update channel sequence count.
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

// Scaffolding for the link, not part of the unit.
void Escape(void *);
INT Driver_SendBunchCopies(UChannel *C, FOutBunch *B, FOutBunch *B2, UBOOL M)
{
    Escape(&GMalloc);
    C->SendBunch(B, M);
    return C->SendBunch(B2, 0);
}
