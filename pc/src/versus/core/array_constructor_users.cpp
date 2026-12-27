// array_constructor_users.cpp -- scaffolding for the link, not part of any unit: arrays of strings and of integer arrays
//
// The program holds such arrays. The code that constructs and destroys one takes the address of the element's constructor and
// destructor, which therefore keep the ordinary calling convention at every other call too.
#include "../build.h"
#include "containers.h"

struct FStringPair {
    FString Items[2];
};

struct FIntegerArrayPair {
    TArray<INT> Items[2];
};

FStringPair *MakeStringPair()
{
    return new FStringPair;
}

void DestroyStringPair(FStringPair *Pair)
{
    Pair->~FStringPair();
}

FIntegerArrayPair *MakeIntegerArrayPair()
{
    return new FIntegerArrayPair;
}

void DestroyIntegerArrayPair(FIntegerArrayPair *Pair)
{
    Pair->~FIntegerArrayPair();
}
