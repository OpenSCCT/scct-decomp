// level_actors_clean_lists.cpp -- ULevel::CompactActors

#include "../core/containers.h"

typedef int INT;
typedef unsigned long DWORD;

class AActor
{
public:
    char unk_0[0x2e8];
    DWORD Flags2E8; // bit 0x8000 marks the entry for removal (likely bDeleteMe)
};

// Its integer arguments are one-word structs, so __fastcall passes them on the stack.
struct SizeArg { INT Value; SizeArg(INT V) : Value(V) {} };
void __fastcall remove_array(FArray *Array, SizeArg Index, SizeArg Count, SizeArg ElementSize);

// Compacts a pointer array from Start onward, dropping null and deleted entries.
// Returns 1 when something was removed.
INT __fastcall CompactActorList(FArray *List, INT Out)
{
    for (INT i = Out; i < List->ArrayNum; i++) {
        AActor *A = ((AActor **)List->Data)[i];
        if (A && !(A->Flags2E8 & 0x8000)) {
            if (Out != i)
                ((AActor **)List->Data)[Out] = A;
            Out++;
        }
    }
    if (Out != List->ArrayNum) {
        remove_array(List, Out, List->ArrayNum - Out, 4);
        return 1;
    }
    return 0;
}

struct FListPad { FArray A; INT unk_c; };

class ULevel
{
public:
    char unk_0[0x2c];
    FArray MainList;          // 0x2c
    char unk_38[0x5c - 0x38];
    FListPad Lists[9];        // 0x5c .. 0xec, stride 0x10
    char unk_ec[0x138 - 0xec];
    DWORD DirtyFlags;         // 0x138
    char unk_13c[0x3a5c - 0x13c];
    INT MainListStart;

    void CompactActors();
};

void ULevel::CompactActors()
{
    if (DirtyFlags) {
        CompactActorList(&MainList, MainListStart);
        if (DirtyFlags & 0x8)   CompactActorList(&Lists[0].A, 0);
        if (DirtyFlags & 0x10)  CompactActorList(&Lists[1].A, 0);
        if (DirtyFlags & 0x20)  CompactActorList(&Lists[2].A, 0);
        if (DirtyFlags & 0x40)  CompactActorList(&Lists[3].A, 0);
        if (DirtyFlags & 0x80)  CompactActorList(&Lists[4].A, 0);
        if (DirtyFlags & 0x100) CompactActorList(&Lists[5].A, 0);
        if (DirtyFlags & 0x200) CompactActorList(&Lists[6].A, 0);
        if (DirtyFlags & 0x400) CompactActorList(&Lists[7].A, 0);
        if (DirtyFlags & 0x800) CompactActorList(&Lists[8].A, 0);
        DirtyFlags = 0;
    }
}

// Scaffolding for the link, not part of the units.
void Driver_11aa80(ULevel *O) { O->CompactActors(); }
