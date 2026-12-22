// versus_mesh_section_archive.cpp -- mesh sections: construction and serialization
//
// FSmoothSection, FStreamVertex and FMeshVert are invented names for a 0x5c-byte section record,
// a 32-byte vertex and a packed 4-byte vertex; the two stream classes are those of
// versus_vertex_mesh.h.
#pragma pack(push, 4)
typedef unsigned short TCHAR;
typedef unsigned short _WORD;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef unsigned int size_t;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);                  // slot 1
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void CountBytes(size_t InNum, size_t InMax);          // slot 5
    UBOOL IsLoading() { return ArIsLoading; }
    FArchive &ByteOrderSerialize(void *V, INT Length) { Serialize(V, Length); return *this; }
    INT ArVer;
    INT ArNetVer;
    INT ArLicenseeVer;
    UBOOL ArIsLoading;
    UBOOL ArIsSaving;
    UBOOL ArIsTrans;
    UBOOL ArIsPersistent;
};
inline FArchive &operator<<(FArchive &Ar, _WORD &W) { return Ar.ByteOrderSerialize(&W, sizeof(W)); }
inline FArchive &operator<<(FArchive &Ar, DWORD &D) { return Ar.ByteOrderSerialize(&D, sizeof(D)); }
inline FArchive &operator<<(FArchive &Ar, INT &I) { return Ar.ByteOrderSerialize(&I, sizeof(I)); }
inline FArchive &operator<<(FArchive &Ar, FLOAT &F) { return Ar.ByteOrderSerialize(&F, sizeof(F)); }

class FCompactIndex { public: INT Value; };
FArchive &operator<<(FArchive &Ar, FCompactIndex &I);
#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray() {
        if (Data)
        {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);
    void CountBytes(FArchive &Ar, INT ElementSize) {
        Ar.CountBytes(ArrayNum * ElementSize, ArrayMax * ElementSize);
    }
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum); }
    void Remove(INT Index, INT Count = 1) {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
    void Empty(INT Slack = 0);
    T &operator()(INT i) { return ((T *)Data)[i]; }
};
template <class T> void TArray<T>::Empty(INT Slack) {
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}
template <class T> inline void *operator new(size_t Size, TArray<T> &Array) {
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}
template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &A) {
    A.CountBytes(Ar, sizeof(T));
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(A) T;
    }
    else {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

struct FVector {
    FLOAT X, Y, Z;
};
inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

// A vertex packed into four bytes.
struct FMeshVert {
    FMeshVert() {}
    DWORD Packed;
};
inline FArchive &operator<<(FArchive &Ar, FMeshVert &V)
{
    return Ar << V.Packed;
}

// One vertex of a vertex stream.
struct FStreamVertex {
    FStreamVertex() {}
    FVector Position;
    FVector Normal;
    FLOAT U;
    FLOAT V;
};
FArchive &operator<<(FArchive &Ar, FStreamVertex &V);
FArchive &operator<<(FArchive &Ar, TArray<_WORD> &A);

// FAKEMATCH: the original is the plain TArray<T>::Empty above. These two specializations drop its
// loop over the empty destructor, which retail does not have at 0x86aa0 and 0x1fd420.
template <> inline void TArray<FMeshVert>::Empty(INT Slack)
{
    FArray::Empty(sizeof(FMeshVert), Slack);
}
template <> inline void TArray<FStreamVertex>::Empty(INT Slack)
{
    FArray::Empty(sizeof(FStreamVertex), Slack);
}

// A list of vertices with a cache identifier.
class FMeshVertexStream {
public:
    FMeshVertexStream();
    virtual void VirtualSlot0();

    INT unk_4;
    TArray<FStreamVertex> Vertices;
    unsigned __int64 CacheId;
    INT Revision;
    INT unk_20;
    INT unk_24;
    INT unk_28;
};

// A list of 16-bit indices with a cache identifier.
class FRawIndexBuffer {
public:
    FRawIndexBuffer();
    virtual void VirtualSlot0();

    TArray<_WORD> Indices;
    unsigned __int64 CacheId;
    INT Revision;
};

// A run of triangles drawn with one material.
struct FSmoothSection {
    FSmoothSection();
    _WORD Fields[9];
    FMeshVertexStream VertexStream;
    FRawIndexBuffer IndexBuffer;
};

// FSmoothSection::FSmoothSection
FSmoothSection::FSmoothSection() {}

// operator<<(FArchive, FSmoothSection)
FArchive &operator<<(FArchive &Ar, FSmoothSection &S)
{
    Ar << S.Fields[0];
    Ar << S.Fields[1];
    Ar << S.Fields[2];
    Ar << S.Fields[3];
    Ar << S.Fields[4];
    Ar << S.Fields[5];
    Ar << S.Fields[6];
    Ar << S.Fields[7];
    Ar << S.Fields[8];
    if (!Ar.ArIsPersistent)
        Ar << S.VertexStream.Vertices << S.VertexStream.Revision << S.IndexBuffer.Indices
           << S.IndexBuffer.Revision;
    return Ar;
}

// The array serializers instantiated here are TArray<FMeshVert> and TArray<FStreamVertex>.

// Scaffolding for the link, not part of the unit. These bodies are units of other files; they are
// repeated so that the link gives them the conventions they have in retail.
typedef unsigned char BYTE;
extern const TCHAR ArrayTag[];
inline FArchive &operator<<(FArchive &Ar, BYTE &B) { return Ar.ByteOrderSerialize(&B, 1); }
FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.IsLoading() && !Ar.ArIsSaving)
    {
        Ar << I.Value;
    }
    else
    {
        DWORD V = I.Value >= 0 ? I.Value : -I.Value;
        BYTE B0 = (BYTE)(((I.Value >= 0) ? 0 : 0x80) + ((V < 0x40) ? V : ((V & 0x3f) + 0x40)));
        I.Value = 0;
        Ar << B0;
        if (B0 & 0x40)
        {
            V >>= 6;
            BYTE B1 = (BYTE)((V < 0x80) ? V : ((V & 0x7f) + 0x80));
            Ar << B1;
            if (B1 & 0x80)
            {
                V >>= 7;
                BYTE B2 = (BYTE)((V < 0x80) ? V : ((V & 0x7f) + 0x80));
                Ar << B2;
                if (B2 & 0x80)
                {
                    V >>= 7;
                    BYTE B3 = (BYTE)((V < 0x80) ? V : ((V & 0x7f) + 0x80));
                    Ar << B3;
                    if (B3 & 0x80)
                    {
                        V >>= 7;
                        BYTE B4 = (BYTE)V;
                        Ar << B4;
                        I.Value = B4;
                    }
                    I.Value = (I.Value << 7) + (B3 & 0x7f);
                }
                I.Value = (I.Value << 7) + (B2 & 0x7f);
            }
            I.Value = (I.Value << 7) + (B1 & 0x7f);
        }
        I.Value = (I.Value << 6) + (B0 & 0x3f);
        if (B0 & 0x80)
            I.Value = -I.Value;
    }
    return Ar;
}
FArchive &operator<<(FArchive &Ar, TArray<_WORD> &S)
{
    S.CountBytes(Ar, sizeof(TCHAR));
    Ar << AR_INDEX(S.ArrayNum);
    if (Ar.IsLoading())
    {
        S.ArrayMax = S.ArrayNum;
        if (S.Data == 0 && S.ArrayNum)
            S.Data = GMalloc->Malloc(S.ArrayNum * sizeof(TCHAR), ArrayTag);
    }
    Ar.Serialize(S.Data, S.ArrayNum * sizeof(TCHAR));
    return Ar;
}
FArchive &operator<<(FArchive &Ar, FStreamVertex &V)
{
    return Ar << V.Position << V.Normal << V.U << V.V;
}
extern unsigned __int64 GCacheIdCounter;
FMeshVertexStream::FMeshVertexStream() : unk_4(0)
{
    CacheId = GCacheIdCounter++ * 0x100 + 0xe1;
    Revision = 0;
    unk_20 = 0;
    unk_24 = 0;
}
FRawIndexBuffer::FRawIndexBuffer()
{
    CacheId = GCacheIdCounter++ * 0x100 + 0xe2;
    Revision = 0;
}
struct FMeshOwner {
    DWORD A;
    INT unk_4;
    TArray<_WORD> Indices;
    INT unk_14[2];
    DWORD B;
    TArray<FSmoothSection> Sections;
    TArray<FMeshVert> First;
    TArray<FMeshVert> Second;
    TArray<FStreamVertex> Vertices;
};
FArchive &Driver_Sections(FArchive &Ar, FMeshOwner *Mesh)
{
    for (INT i = 0; i < 4; i++)
        Ar << Mesh[i].A << Mesh[i].Indices << Mesh[i].B << Mesh[i].Sections;
    return Ar;
}
FArchive &Driver_Vertices(FArchive &Ar, FMeshOwner *Mesh)
{
    Ar << Mesh->A;
    Ar << Mesh->First;
    Ar << Mesh->B;
    Ar << Mesh->Second;
    Ar << Mesh->B;
    Ar << Mesh->Vertices;
    Ar << Mesh->A;
    return Ar;
}
#pragma pack(pop)
