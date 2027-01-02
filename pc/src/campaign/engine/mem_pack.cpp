// mem_pack.cpp -- FMemPack: gives out and takes back pieces of the memory that the streamers share
#include "mem_pack.h"

// TMapBase::Add of the map from addresses to sizes
template DWORD &TMapBase<DWORD, DWORD>::Add(const DWORD &, const DWORD &);
// TMap::Set of the map from addresses to sizes
template DWORD &TMap<DWORD, DWORD>::Set(const DWORD &, const DWORD &);
// TMapBase::Remove of the map from addresses to sizes
template INT TMapBase<DWORD, DWORD>::Remove(const DWORD &);
// TMapBase::Relax of the map from addresses to sizes
template void TMapBase<DWORD, DWORD>::Relax();
// TMap::FindRef of the map from addresses to sizes
template DWORD TMap<DWORD, DWORD>::FindRef(const DWORD &);

// FFreeList::Take: the smallest free piece that is large enough, or none. The name is invented.
void *FFreeList::Take(DWORD &Size, INT Tag)
{
    if (Largest && Size <= Largest->Value)
        return TakeBest(Size, Tag);
    return 0;
}

// FMemPack::Malloc: a piece of the memory, the first that fits or the best. The name is invented.
void *FMemPack::Malloc(DWORD Size, UBOOL bFirst, INT Tag)
{
    if (GetLargest() < Size || !Size)
        return 0;
    void *Result = 0;
    DWORD *Block;
    if (bFirst)
        Block = (DWORD *)TakeFirst(Size, Tag);
    else
        Block = (DWORD *)Take(Size, Tag);
    if (Block) {
        Result = Block;
        if (!bSeparateHeaders) {
            Block[0] = 0xb123456b;
            Result = Block + 2;
            Block[1] = Size - 9;
        } else {
            Sizes.Set((DWORD)Block, Size);
        }
        NumBlocks++;
        NumMallocs++;
        Used += Size;
    }
    return Result;
}

// FMemPack::Free: gives a piece of the memory back. The name is invented.
void FMemPack::Free(void *Data, INT Tag)
{
    if (Data) {
        DWORD Size;
        if (!bSeparateHeaders) {
            DWORD *Block = (DWORD *)Data - 2;
            Size = Block[1] + 9;
            AddFree(Block, Size, Tag, 0);
        } else {
            Size = Sizes.FindRef((DWORD)Data);
            AddFree(Data, Size, Tag, 0);
            Sizes.Remove((DWORD)Data);
        }
        NumBlocks--;
        Used -= Size;
    }
}

// The functions of FMemPack that the streamers have in line, as they stand in the binary as well. The name is invented.
void UseMemPack(FMemPack &Pack)
{
    void *(FMemPack::*MallocAligned)(DWORD, UBOOL, INT) = &FMemPack::MallocAligned;
    void (FMemPack::*Free)(void *) = &FMemPack::Free;
    (Pack.*Free)((Pack.*MallocAligned)(0, 0, 0));
}
