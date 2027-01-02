// hacking_arrays.cpp -- the lists of numbers that AEHackingGameplay keeps
// The names are those of the project's own array class and of the structures in the scripts.

#include "hacking_gameplay.h"

// TArray<FstHackingPassBit>::InsertZeroed (0x2f4600) -- makes room for entries that are all zero.
template void TArray<FstHackingPassBit>::InsertZeroed(INT Index, INT Count);

// Invented: makes the compiler put out the copy constructor of FstHackingPassBit (0x2f5330) and its assignment
// (0x2f5370), which nobody wrote.
void CopyPassBit(void *Place, FstHackingPassBit &Target, const FstHackingPassBit &Source)
{
    new(Place) FstHackingPassBit(Source);
    Target = Source;
}
