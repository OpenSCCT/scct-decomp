// versus_geometric_axis_profile_points.cpp -- FAxisProfile's constructor with a plain array of points
//
// A working node asks for a profile per axis before it splits. Every element that reaches into the
// node gives one or two edges. The sorted edges give the element count between them. The exception
// clean-up destroys the points through TArray's own destructor, so the member is a plain TArray.
// versus_geometric_build_node.h derives a class for it, so this file declares the classes itself.
// Every class and member name is invented.
typedef int INT;
typedef int UBOOL;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef float FLOAT;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

inline void *__cdecl operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
inline void __cdecl operator delete(void *Data) { GMalloc->Free(Data); }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
        return Index;
    }
    void Empty(INT ElementSize, INT Slack);
    void Remove(INT Index, INT Count, INT ElementSize);
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Add() { return FArray::Add(1, sizeof(T)); }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
    void Remove(INT Index, INT Count)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};

// Walks an array from its first item to its last. The compiled code shows the object: the index
// and the array's address lie together in the frame. An item's address is worked out from the
// index on every pass.
template<class T> class TArrayIterator {
public:
    TArray<T> &Array;
    INT Index;

    TArrayIterator(TArray<T> &InArray) : Array(InArray), Index(0) {}
    void operator++() { Index++; }
    operator UBOOL() const { return Index < Array.Num(); }
    T &operator*() const { return Array(Index); }
    T *operator->() const { return &Array(Index); }
    UBOOL IsLast() const { return Index == Array.Num() - 1; }
    // The item after this one, or the first item after the last.
    T &GetNext() const { return Array(Index < Array.Num() - 1 ? Index + 1 : 0); }
};

// One geometric element of the level, as the builder uses it.
class FGeometricElement {
public:
    // Gives the bounds of the part of the element inside a box, if there is any.
    virtual UBOOL Clip(FVector &OutMin, FVector &OutMax, const FVector &Min,
        const FVector &Max) = 0;
    virtual void GetBounds(FVector &Min, FVector &Max) = 0;
};

class FGeometricBuilder;

// A working node: a box, the elements in it, and its two halves once split.
class FGeometricBuildNode {
public:
    FGeometricBuilder *Builder;
    FVector Min;
    FVector Max;
    TArray<FGeometricElement *> *Elements;
    FGeometricBuildNode *Children[2];
    FLOAT Split;
    INT Axis;
};

// Where a split could go along one axis, and how many elements span it there.
struct FSplitPoint {
    FLOAT Position;
    INT Count;

    FSplitPoint(FLOAT InPosition, INT InCount) : Position(InPosition), Count(InCount) {}
};

// The places along one axis at which the number of elements changes.
class FAxisProfile {
public:
    FGeometricBuildNode *Node;
    INT Axis;
    TArray<FSplitPoint *> Points;

    FAxisProfile(FGeometricBuildNode *InNode, INT InAxis);
    ~FAxisProfile();
};

extern "C" __declspec(dllimport) void __cdecl qsort(void *Base, unsigned int Count,
    unsigned int Width, int (__cdecl *Compare)(const void *, const void *));

// Where an element begins or ends along the axis.
struct FElementEdge {
    FLOAT Position;
    INT Kind; // 1 begins, 2 ends, 3 both at once

    FElementEdge(FLOAT InPosition, INT InKind) : Position(InPosition), Kind(InKind) {}
};

// FAKEMATCH: the original is FArray::Add (0x44e0), for the calls retail left out of line.
struct FArrayCall : public FArray {
    INT AddCall(INT Count, INT ElementSize);
};

inline INT AddEdge(TArray<FElementEdge> &Edges)
{
    return ((FArrayCall &)Edges).AddCall(1, sizeof(FElementEdge));
}

// CompareElementEdges
// Orders edges by position.
int __cdecl CompareElementEdges(const void *A, const void *B)
{
    if (((const FElementEdge *)A)->Position > ((const FElementEdge *)B)->Position)
        return 1;
    if (((const FElementEdge *)A)->Position < ((const FElementEdge *)B)->Position)
        return -1;
    return 0;
}

// FAxisProfile::FAxisProfile
// Walks the edges of the node's elements in order and notes the count between them.
FAxisProfile::FAxisProfile(FGeometricBuildNode *InNode, INT InAxis)
{
    Node = InNode;
    Axis = InAxis;
    TArray<FElementEdge> Edges;
    for (TArrayIterator<FGeometricElement *> Each(*Node->Elements); Each; ++Each) {
        FVector First, Second;
        if ((*Each)->Clip(First, Second, Node->Min, Node->Max)) {
            if ((&First.X)[Axis] == (&Second.X)[Axis])
                Edges(AddEdge(Edges)) = FElementEdge((&First.X)[Axis], 3);
            else {
                Edges(AddEdge(Edges)) = FElementEdge((&First.X)[Axis], 1);
                Edges(AddEdge(Edges)) = FElementEdge((&Second.X)[Axis], 2);
            }
        }
    }
    qsort(Edges.Data, Edges.Num(), sizeof(FElementEdge), CompareElementEdges);
    INT Count = 0;
    for (TArrayIterator<FElementEdge> It(Edges); It; ++It) {
        Points.AddItem(new FSplitPoint(It->Position, Count));
        INT Ended = 0;
        INT Begun = 0;
        INT Both = 0;
        for (;;) {
            if (It->Kind == 1)
                Begun++;
            else if (It->Kind == 2)
                Ended++;
            else if (It->Kind == 3)
                Both++;
            if (It.IsLast() || It->Position != It.GetNext().Position)
                break;
            ++It;
        }
        if (Ended)
            Points.AddItem(new FSplitPoint(It->Position, Count - Ended));
        Count += Begun - Ended;
        if (Both)
            Points.AddItem(new FSplitPoint(It->Position, Count + Both));
        Points.AddItem(new FSplitPoint(It->Position, Count));
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_AxisProfileCreate(FGeometricBuildNode **Nodes)
{
    FAxisProfile First(Nodes[0], 0);
    Escape(&First);
    FAxisProfile Second(Nodes[1], 1);
    Escape(&Second);
    Escape(&GMalloc);
}
