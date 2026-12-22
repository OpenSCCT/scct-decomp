// versus_vertex_stream_slots.cpp -- how the drawing helpers hand out their vertices and indices
//
// The classes are known by their vtables. Member names follow their roles.

typedef unsigned short TCHAR;
typedef unsigned short _WORD;
typedef unsigned char BYTE;
typedef unsigned long DWORD;
typedef int INT;
typedef float FLOAT;
typedef unsigned __int64 QWORD;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

void appMemcpy(void *Dest, const void *Src, INT Count);

inline void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }
inline void *operator new[](unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
inline void operator delete[](void *Ptr) { GMalloc->Free(Ptr); }

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Add(INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count) { return FArray::Add(Count, sizeof(T)); }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

struct FVector {
    FLOAT X, Y, Z;
};

struct FColor {
    BYTE B, G, R, A;
};

// One component of a vertex: its type and its use.
struct FVertexComponent {
    INT Type;
    INT Function;
};

class FRenderResource {
public:
    virtual ~FRenderResource();
    virtual QWORD GetCacheId() = 0;
    virtual INT GetRevision() = 0;
};

class FVertexStream : public FRenderResource {
public:
    virtual INT GetStride() = 0;
    virtual INT GetSize() = 0;
    virtual void VirtualSlot5() = 0;
    virtual INT GetComponents(FVertexComponent *Components) = 0;
    virtual void GetStreamData(void *Dest) = 0;
    virtual void GetRawStreamData(void **Dest, INT FirstVertex) = 0;
};

struct FLineVertex {
    FVector Point;
    FColor Color;
};

// Lines collected for one draw call.
class FLineBatcher : public FVertexStream {
public:
    TArray<FLineVertex> Vertices;

    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
};

struct FCanvasVertex {
    FVector Point;
    FColor Color;
    FLOAT U, V;
};

// Tiles and text collected for one draw call.
class FCanvasUtil : public FVertexStream {
public:
    BYTE unk_4[0x90];
    TArray<FCanvasVertex> Vertices;

    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
};

// A stream of vertex colors.
class FRawColorStream : public FVertexStream {
public:
    TArray<FColor> Colors;

    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
};

enum MeshPrimitiveType { MESH_TriangleList, MESH_TriangleStrip };

// One draw call: its primitive type and its vertex indices.
struct MeshPrimitiveGroup {
    MeshPrimitiveGroup() : Type(MESH_TriangleStrip), IndexCount(0), Indices(0) {}
    ~MeshPrimitiveGroup();

    MeshPrimitiveType Type;
    unsigned int IndexCount;
    unsigned short *Indices;
};

void SetMeshListsOnly(bool bListsOnly);
void GenerateMeshStrips(const unsigned short *InIndices, unsigned int IndexCount,
                        MeshPrimitiveGroup **OutGroups, unsigned short *OutGroupCount);

#pragma pack(push, 4)
class FRawIndexBuffer : public FRenderResource {
public:
    TArray<_WORD> Indices;
    QWORD CacheId;
    INT Revision;

    virtual void GetContents(void *Dest);
    virtual INT Stripify();
    virtual void CacheOptimize();
};
#pragma pack(pop)

// 0x110de0: ~MeshPrimitiveGroup
MeshPrimitiveGroup::~MeshPrimitiveGroup()
{
    if (Indices)
        delete[] Indices;
    Indices = 0;
}

// 0x111a60: slot 6 of FLineBatcher
INT FLineBatcher::GetComponents(FVertexComponent *Components)
{
    Components[0].Type = 1;
    Components[0].Function = 0;
    Components[1].Type = 4;
    Components[1].Function = 2;
    return 2;
}

// 0x111a90: slot 7 of FLineBatcher
void FLineBatcher::GetStreamData(void *Dest)
{
    appMemcpy(Dest, &Vertices(0), Vertices.Num() * sizeof(FLineVertex));
}

// 0x111ab0: slot 8 of FLineBatcher
void FLineBatcher::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Vertices(FirstVertex);
}

// 0x112690: slot 7 of FCanvasUtil
void FCanvasUtil::GetStreamData(void *Dest)
{
    appMemcpy(Dest, &Vertices(0), Vertices.Num() * sizeof(FCanvasVertex));
}

// 0x1126c0: slot 8 of FCanvasUtil
void FCanvasUtil::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Vertices(FirstVertex);
}

// 0x112740: slot 4 of FRawIndexBuffer: turns the triangle list into one strip
INT FRawIndexBuffer::Stripify()
{
    MeshPrimitiveGroup *Groups = 0;
    unsigned short GroupCount = 0;
    SetMeshListsOnly(false);
    GenerateMeshStrips(&Indices(0), Indices.Num(), &Groups, &GroupCount);
    Indices.Empty();
    Indices.Add(Groups->IndexCount);
    appMemcpy(&Indices(0), Groups->Indices, Indices.Num() * sizeof(_WORD));
    delete[] Groups;
    Revision++;
    return Indices.Num() - 2;
}

// 0x112800: slot 5 of FRawIndexBuffer: orders the triangle list for the vertex cache
void FRawIndexBuffer::CacheOptimize()
{
    MeshPrimitiveGroup *Groups = 0;
    unsigned short GroupCount = 0;
    SetMeshListsOnly(true);
    GenerateMeshStrips(&Indices(0), Indices.Num(), &Groups, &GroupCount);
    Indices.Empty();
    Indices.Add(Groups->IndexCount);
    appMemcpy(&Indices(0), Groups->Indices, Indices.Num() * sizeof(_WORD));
    delete[] Groups;
    Revision++;
}

// 0x1128b0: slot 3 of FRawIndexBuffer
void FRawIndexBuffer::GetContents(void *Dest)
{
    appMemcpy(Dest, &Indices(0), Indices.Num() * sizeof(_WORD));
}

// 0x112950: slot 6 of the color stream
INT FRawColorStream::GetComponents(FVertexComponent *Components)
{
    Components[0].Type = 4;
    Components[0].Function = 2;
    return 1;
}

// 0x112970: slot 7 of the color stream
void FRawColorStream::GetStreamData(void *Dest)
{
    appMemcpy(Dest, &Colors(0), Colors.Num() * sizeof(FColor));
}

// 0x112990: slot 8 of the color stream
void FRawColorStream::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Colors(FirstVertex);
}
