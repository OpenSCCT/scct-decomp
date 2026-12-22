// versus_static_mesh_triangle_copy.cpp -- copying an array of static mesh triangles
//
// TArray<FStaticMeshTriangle>'s copy constructor (0xcc4c0) and the triangle's own (0xcc620).
typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef float FLOAT;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;
extern const TCHAR FArray_ProtectedCstorTag[];  // L"Farray::protectedcstor"

class FArray {
public:
    FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
    {
        if (!ArrayMax)
            Data = 0;
        else
            Data = GMalloc->Malloc(ArrayMax * ElementSize, FArray_ProtectedCstorTag);
    }
    ~FArray();
    INT Add(INT Count, INT ElementSize);

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    TArray(const TArray &Other);
    ~TArray();
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    const T &operator()(INT Index) const { return static_cast<const T *>(Data)[Index]; }
};

template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

// TArray<T>::TArray
template <class T> TArray<T>::TArray(const TArray &Other) : FArray(Other.ArrayNum, sizeof(T))
{
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new (*this) T(Other(i));
}

class FVector {
public:
    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}

    FLOAT X, Y, Z;
};

class FColor {
public:
    BYTE B, G, R, A;
};

struct FStaticMeshUV {
    FLOAT U, V;
};

struct FStaticMeshTriangle {
    FVector       Vertices[3];
    FStaticMeshUV UVs[3][8];
    FColor        Colors[3];
    INT           MaterialIndex;
    DWORD         SmoothingMask;
    INT           NumUVs;
    INT           unk_fc;
    INT           unk_100;
};

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_CopyTriangles(TArray<FStaticMeshTriangle> *Triangles)
{
    Escape(&GMalloc);
    TArray<FStaticMeshTriangle> First(*Triangles);
    Escape(&First);
}
