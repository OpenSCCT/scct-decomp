// versus_geometric_tree.h -- the search tree over a level's geometric elements
//
// The tree splits the elements at one coordinate per node. A leaf names a run of the element list.
// The class names are invented. Offsets come from the retail code at 0x17d6e0-0x17e730, the kinds
// and the slots from the vtables at 0x2ff6b8-0x2ff72c.
#ifndef VERSUS_GEOMETRIC_TREE_H
#define VERSUS_GEOMETRIC_TREE_H

#define GEOMETRIC_ELEMENT_FROM_POINTS
#include "versus_geometric_element.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

inline void *__cdecl operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
inline void __cdecl operator delete(void *Data) { GMalloc->Free(Data); }

// A level's elements with their tree, and what a search of it has found.
class FGeometricIndex;

class FGeometricNode {
public:
    virtual ~FGeometricNode() {}
    virtual void Find(FGeometricIndex *Index, const FVector &Min, const FVector &Max) = 0;
    // Takes the node's box.
    virtual void Draw(const FVector &Min, const FVector &Max, FGeometricCanvas *Canvas) = 0;
    virtual INT GetKind() = 0;
    virtual void Sort() {}
    virtual void Serialize(FArchive &Ar) {}
};

FArchive &operator<<(FArchive &Ar, FGeometricNode *&Node);

// A node with two children.
class FGeometricSplit : public FGeometricNode {
public:
    FGeometricNode *Below;
    FGeometricNode *Above;
    FLOAT Split;

    FGeometricSplit() : Below(0), Above(0) {}
    virtual ~FGeometricSplit();
    virtual INT GetKind();
    virtual void Sort();
    virtual void Serialize(FArchive &Ar);
};

class FGeometricSplitX : public FGeometricSplit {
public:
    virtual ~FGeometricSplitX() {}
    virtual void Find(FGeometricIndex *Index, const FVector &Min, const FVector &Max);
    virtual void Draw(const FVector &Min, const FVector &Max, FGeometricCanvas *Canvas);
    virtual INT GetKind();
};

class FGeometricSplitY : public FGeometricSplit {
public:
    virtual ~FGeometricSplitY() {}
    virtual void Find(FGeometricIndex *Index, const FVector &Min, const FVector &Max);
    virtual void Draw(const FVector &Min, const FVector &Max, FGeometricCanvas *Canvas);
    virtual INT GetKind();
};

class FGeometricSplitZ : public FGeometricSplit {
public:
    virtual ~FGeometricSplitZ() {}
    virtual void Find(FGeometricIndex *Index, const FVector &Min, const FVector &Max);
    virtual void Draw(const FVector &Min, const FVector &Max, FGeometricCanvas *Canvas);
    virtual INT GetKind();
};

// A run of the tree's element list.
class FGeometricLeaf : public FGeometricNode {
public:
    FGeometricElement **First;
    FGeometricElement **Last;

    virtual ~FGeometricLeaf() {}
    virtual void Find(FGeometricIndex *Index, const FVector &Min, const FVector &Max);
    virtual void Draw(const FVector &Min, const FVector &Max, FGeometricCanvas *Canvas);
    virtual INT GetKind();
    virtual void Sort();
    virtual void Serialize(FArchive &Ar);
};

#endif // VERSUS_GEOMETRIC_TREE_H
