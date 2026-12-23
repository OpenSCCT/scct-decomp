// versus_state_link.cpp -- builds the table through which a state finds its fields by name

#include "versus_struct_linking.h"

extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);

DWORD RoundUpToPowerOfTwo(DWORD Value);

// UState::Link
void UState::Link(FArchive &Ar, UBOOL bLinkProperties)
{
    UStruct::Link(Ar, bLinkProperties);

    DWORD FieldCount = 0;
    INT ChainCount = 0;
    for (TFieldIterator<UStruct> It(this); It && It->GetOuter() == this; ++It)
        FieldCount++;
    if (!FieldCount)
        return;

    // The table proper is followed by the entries that collide.
    if (FieldCount > 8)
        FieldHash.HashCount = RoundUpToPowerOfTwo(FieldCount) / 8;
    else
        FieldHash.HashCount = 2;
    FieldHash.Entries = (FFieldHashEntry *)GMalloc->Malloc(
        (FieldHash.HashCount + FieldCount) * sizeof(FFieldHashEntry), L"FieldHash");
    memset(FieldHash.Entries, 0, (FieldHash.HashCount + FieldCount) * sizeof(FFieldHashEntry));
    for (TFieldIterator<UStruct> It(this); It && It->GetOuter() == this; ++It) {
        INT i = It->GetFName().Index & (FieldHash.HashCount - 1);
        for (FFieldHashEntry *Entry = &FieldHash.Entries[i]; Entry->Next;
             Entry = &FieldHash.Entries[i])
            i = Entry->Next;
        if (FieldHash.Entries[i].Field) {
            FieldHash.Entries[i].Next = FieldHash.HashCount + ChainCount;
            i = FieldHash.HashCount + ChainCount++;
        }
        FieldHash.Entries[i].Field = *It;
    }
    FieldHash.Entries = (FFieldHashEntry *)GMalloc->Realloc(
        FieldHash.Entries, (FieldHash.HashCount + ChainCount) * sizeof(FFieldHashEntry), L"FieldHash");
}

// Scaffolding for the link, not part of the unit.
void *operator new(unsigned int);
void Escape(void *);
void Driver_StateLink()
{
    Escape(new UState);
}
