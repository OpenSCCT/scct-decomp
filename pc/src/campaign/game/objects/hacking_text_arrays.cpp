// hacking_text_arrays.cpp -- the columns of numbers that AEHackingGameplay keeps
// The names are those of the project's own array class and of the structure in the scripts.

#include "../../core/containers.h"

// VIEW: FstHackingTextBit of hacking_gameplay.h with a destructor that is not in line (0x2f52d0).
struct FstHackingTextBit {
    TArray<BYTE> EnumBit;  // eHackPart
    TArray<FString> TextBit;

    ~FstHackingTextBit();
};

// TArray<FstHackingTextBit>::Remove (0x2f5da0) -- takes out a range of entries, each of which holds two arrays.
template void TArray<FstHackingTextBit>::Remove(INT Index, INT Count);
