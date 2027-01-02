// mem_pack_setup.cpp -- FMemPack: takes the memory that the streamers share, changes the size of a piece, its times
#include "mem_pack_setup.h"
#include "../core/machine_info.h"

// TPieceNode::Reset of the tree that is sorted by address
template void TPieceNode<0>::Reset(TPieceNode<0> *);
// TPieceNode::Reset of the tree that is sorted by size
template void TPieceNode<1>::Reset(TPieceNode<1> *);
// The constructor of the tree that is sorted by address
template TPieceTree<0>::TPieceTree();
// The constructor of the tree that is sorted by size
template TPieceTree<1>::TPieceTree();

// FFreeList::FFreeList: no free pieces. The name is invented.
FFreeList::FFreeList(INT InUnit, UBOOL bInOwnPieces) : bOwnPieces(bInOwnPieces), Unit(InUnit)
{
}

// FMemPack::Init: takes the memory and makes one free piece of it that starts where a block may. The name is invented.
UBOOL FMemPack::Init(INT InSize, INT InAlignment, UBOOL Option3, UBOOL bInSeparateHeaders)
{
    Alignment = InAlignment;
    bSeparateHeaders = bInSeparateHeaders;
    bOwnPieces = bInSeparateHeaders;
    Memory = GMalloc->Malloc(InSize, L"FMemPack");
    if (Memory) {
        MemorySize = InSize;
        DWORD Start = (DWORD)Memory + (bSeparateHeaders ? 0 : 8);
        DWORD Rest = Start % Alignment;
        DWORD Size;
        if (Start % Alignment) {
            Start = (DWORD)Memory + (Alignment - Rest);
            Size = InSize - (Alignment - Rest);
        } else {
            Start = (DWORD)Memory;
            Size = InSize;
        }
        AddFree((void *)Start, Size, 0xfe, 0);
    }
    return Memory != 0;
}

// FMemPack::Realloc: changes the size of a piece that stays where it is. The name is invented.
void *FMemPack::Realloc(void *Data, DWORD Size)
{
    if (!Data)
        return 0;
    void *Result = 0;
    DWORD NewSize = 0;
    DWORD OldSize;
    if (!bSeparateHeaders) {
        DWORD *Block = (DWORD *)Data - 2;
        OldSize = Block[1] + 9;
        AddFree(Block, OldSize, 0x11, 0);
        NewSize = (Size + 9 + Alignment - 1) & ~(Alignment - 1);
        Block = (DWORD *)TakeAt(Block, NewSize, 0xfe);
        Block[0] = 0xb123456b;
        Result = Block + 2;
        Block[1] = NewSize - 9;
    } else {
        OldSize = Sizes.FindRef((DWORD)Data);
        AddFree(Data, OldSize, 0x11, 0);
        Sizes.Remove((DWORD)Data);
        if (Size > 0) {
            NewSize = (Size + Alignment - 1) & ~(Alignment - 1);
            Result = TakeAt(Data, NewSize, 0xfe);
            Sizes.Set((DWORD)Result, NewSize);
        }
    }
    NumReallocs++;
    Used += NewSize - OldSize;
    return Result;
}

// FMemPack::GetTimes: how long the calls took, in milliseconds. It starts to count again when told. The name is
// invented.
FString FMemPack::GetTimes(UBOOL bKeep, FLOAT Scale)
{
    FString Text = FString::Printf(L"  %2.2f Malloc  %2.2f Free  %2.2f Realloc",
                                   GSecondsPerCycle * 1000.0 * MallocCycles * Scale,
                                   GSecondsPerCycle * 1000.0 * FreeCycles * Scale,
                                   GSecondsPerCycle * 1000.0 * ReallocCycles * Scale);
    if (!bKeep)
        ResetTimes();
    return Text;
}

// FMemPack::FMemPack: no memory yet. The name is invented.
FMemPack::FMemPack()
    : FFreeList(1, 0)
{
    Reset();
}

// FMemPack::FMemPack: takes the memory at once. The name is invented.
FMemPack::FMemPack(INT InSize, INT InAlignment, UBOOL Option3)
    : FFreeList(1, 0)
{
    Reset();
    Init(InSize, InAlignment, Option3, 0);
}

// FMemPack::CheckFree: takes an empty list and gives it back. What filled it is not in this build. The name is
// invented.
void FMemPack::CheckFree(INT Option)
{
    TArray<FFreeCheck> Pieces;
}

// FMemPack::CheckUsed: the same for a second list. The name is invented.
void FMemPack::CheckUsed(INT Option)
{
    TArray<FFreeCheck> Pieces;
}

// FMemPack::Check: takes two empty lists and gives them back. The name is invented.
void FMemPack::Check()
{
    TArray<FUsedCheck> Used;
    TArray<FFreeCheck> Free;
}

// The functions of FMemPack that the others have in line, as they stand in the binary as well. The name is invented.
void UseMemPackResets(FMemPack &Pack)
{
    void (FMemPack::*Reset)() = &FMemPack::Reset;
    void (FMemPack::*ResetTimes)() = &FMemPack::ResetTimes;
    (Pack.*Reset)();
    (Pack.*ResetTimes)();
}
