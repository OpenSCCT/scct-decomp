// versus_geometric_build_node_destroy.cpp -- frees a node of the tree builder's working tree
//
// The class names and the member names are invented. The offsets come from the retail code at
// 0x17e750-0x17ed80. versus_geometric_build_node.h declares the same classes for the functions in
// which every delete is inlined.
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned short TCHAR;
typedef float FLOAT;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

void __cdecl operator delete(void *Data);

struct FVector {
    FLOAT X, Y, Z;
};

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);
};

template<class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum, sizeof(T)); }

    // FAKEMATCH: the original is the one global operator delete, inlined for the array and called
    // for the two children in ~FGeometricBuildNode (0x17e750). Why the compiler chose so is not
    // known.
    void operator delete(void *Original) { GMalloc->Free(Original); }
};

class FGeometricBuilder;
class FGeometricElement;

// A node of the working tree: a box, the elements in it and the two halves it was split into.
class FGeometricBuildNode {
public:
    FGeometricBuilder *Builder;
    FVector Min;
    FVector Max;
    TArray<FGeometricElement *> *Elements;
    FGeometricBuildNode *Children[2];
    FLOAT Split;
    INT Axis;

    ~FGeometricBuildNode();
};

// FGeometricBuildNode::~FGeometricBuildNode
// Frees both halves and the element list.
FGeometricBuildNode::~FGeometricBuildNode()
{
    delete Children[0];
    delete Children[1];
    delete Elements;
}
