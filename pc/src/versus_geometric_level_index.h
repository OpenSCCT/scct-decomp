// versus_geometric_level_index.h -- a level's geometric elements and the index that finds them (Versus)
#ifndef VERSUS_GEOMETRIC_LEVEL_INDEX_H
#define VERSUS_GEOMETRIC_LEVEL_INDEX_H

// The includer brings FVector and TArray. The class and member names are invented. Offsets and slots
// come from the retail code at 0x17a7f0-0x17de90 and the tables at 0x2ff748-0x2ff8cc.

#include "versus_geometric_base.h"

class FGeometricNode;

// An entry of the list the leaves share. It is saved as the element's place in the index.
struct FGeometricListEntry {
    FGeometricElement *Element;
};

// The elements a search has found, in address order.
struct FGeometricResults {
    FGeometricElement **First;
    FGeometricElement **Last;
    FGeometricElement **End;
};

class FGeometricIndex {
public:
    BYTE *KindMask;
    TArray<FGeometricElement *> Elements;
    INT Version;
    FGeometricNode *Root;
    TArray<FGeometricListEntry> List;
    FVector Min;
    FVector Max;
    FGeometricResults Found;
    TArray<FGeometricElement *> AllElements;

    // An element is saved as its place in the index, or -1 for none.
    FGeometricElement *LoadElement(FArchive &Ar);
    void SaveElement(FArchive &Ar, FGeometricElement *Element);

    // A pointer into the shared list is saved as its place there.
    FGeometricElement **LoadPlace(FArchive &Ar);
    void SavePlace(FArchive &Ar, FGeometricElement **Place);

    FGeometricIndex();
    ~FGeometricIndex();
    void DeleteTree();
    // Every element knows its place, counted from one.
    void NumberElements();
    void RemoveDuplicates();
    void Empty();
    void Build();
    void SelectForPlatform(INT Platform);
    void RestoreAll();
    void LoadOldVersion(FArchive &Ar);
    void Collect(const FVector &BoxMin, const FVector &BoxMax, TArray<FGeometricElement *> &Out);
    void AddFound(FGeometricElement **First, FGeometricElement **Last);
    void Draw(FGeometricCanvas *Canvas, UBOOL bTree, UBOOL bElements);
    friend FArchive &operator<<(FArchive &Ar, FGeometricIndex &Index);
};

#endif
