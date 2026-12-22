// versus_channel_received_raw_bunch.cpp -- UChannel::ReceivedRawBunch (0xdfd70)
//
// Puts the bunches of a channel in sequence: a reliable bunch that comes early waits in a list
// until those before it have arrived. The method names follow their roles, not evidence.
#include "versus_in_bunch.h"

// The signed distance from Reference to Value, for numbers that wrap at Max.
inline INT SequenceDistance(INT Value, INT Reference, INT Max)
{
    return ((Value - Reference + Max / 2) & (Max - 1)) - Max / 2;
}

enum { SEQUENCE_RANGE = 1024 };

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

// UChannel::ReceivedRawBunch
void UChannel::ReceivedRawBunch(FInBunch &Bunch)
{
    if (Bunch.bReliable
        && SequenceDistance(Bunch.ChSequence, Connection->InReliable[ChIndex] + 1,
                            SEQUENCE_RANGE) != 0) {
        FInBunch **InPtr;
        for (InPtr = &InRec; *InPtr; InPtr = &(*InPtr)->Next) {
            INT Difference =
                SequenceDistance(Bunch.ChSequence, (*InPtr)->ChSequence, SEQUENCE_RANGE);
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

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ReceivedRawBunch(UChannel *Channel, FInBunch *Bunch, FInBunch *Other)
{
    Escape(&GMalloc);
    Channel->ReceivedRawBunch(*Bunch);
    Channel->ReceivedRawBunch(*Other);
}
