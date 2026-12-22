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
        FieldHashCount = RoundUpToPowerOfTwo(FieldCount) / 8;
    else
        FieldHashCount = 2;
    FieldHash = (FFieldHash *)GMalloc->Malloc(
        (FieldHashCount + FieldCount) * sizeof(FFieldHash), L"FieldHash");
    memset(FieldHash, 0, (FieldHashCount + FieldCount) * sizeof(FFieldHash));
    for (TFieldIterator<UStruct> It(this); It && It->GetOuter() == this; ++It) {
        INT i = It->GetFName().Index & (FieldHashCount - 1);
        for (FFieldHash *Entry = &FieldHash[i]; Entry->Next; Entry = &FieldHash[i])
            i = Entry->Next;
        if (FieldHash[i].Field) {
            FieldHash[i].Next = FieldHashCount + ChainCount;
            i = FieldHashCount + ChainCount++;
        }
        FieldHash[i].Field = *It;
    }
    FieldHash = (FFieldHash *)GMalloc->Realloc(
        FieldHash, (FieldHashCount + ChainCount) * sizeof(FFieldHash), L"FieldHash");
}

// Scaffolding for the link, not part of the unit.
void *operator new(unsigned int);
void Escape(void *);
void Driver_StateLink()
{
    Escape(new UState);
}
