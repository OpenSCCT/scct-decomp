// versus_geometric_index_found.cpp -- collecting what a search of the index finds
//
// An element that crosses a split sits in several leaves, so each leaf's list is merged into the
// list found so far instead of being appended.

#include "versus_geometric_index.h"

extern "C" void *__cdecl _alloca(unsigned int Size);

// FGeometricIndex::AddFound
// Merges a leaf's elements into those found so far. Both runs are in address order.
void FGeometricIndex::AddFound(FGeometricElement **First, FGeometricElement **Last)
{
    INT Size = ((Found.Last - Found.First) + (Last - First)) * sizeof(FGeometricElement *);
    FGeometricElement **Merged = Size == 0 ? 0 : (FGeometricElement **)_alloca((Size + 7) & ~7);
    FGeometricElement **Old = Found.First;
    FGeometricElement **Out = Merged;
    while (First != Last && Old != Found.Last) {
        FGeometricElement *New = *First;
        FGeometricElement *Known = *Old;
        if (New < Known) {
            *Out = New;
            First++;
        } else if (New > Known) {
            *Out = Known;
            Old++;
        } else {
            *Out = Known;
            Old++;
            First++;
        }
        Out++;
    }
    if (First != Last) {
        appMemcpy(Out, First, (Last - First) * sizeof(FGeometricElement *));
        Out += Last - First;
    } else {
        appMemcpy(Out, Old, (Found.Last - Old) * sizeof(FGeometricElement *));
        Out += Found.Last - Old;
    }
    FGeometricElement **Items = Found.First;
    INT Count = Out - Merged;
    if (Count > Found.End - Items) {
        Found.First = (FGeometricElement **)GMalloc->Realloc(Items,
            Count * sizeof(FGeometricElement *), L"geo");
        Found.End = Found.First + Count;
    }
    appMemcpy(Found.First, Merged, Count * sizeof(FGeometricElement *));
    Found.Last = Found.First + Count;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_GeometricIndexFound(FGeometricIndex *Indices)
{
    Indices[0].AddFound(Indices[1].Found.First, Indices[1].Found.Last);
    Indices[1].AddFound(Indices[2].Found.First, Indices[2].Found.Last);
    Escape(&GMalloc);
}
