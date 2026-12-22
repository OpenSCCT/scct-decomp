// versus_mesh_anim_seq_archive.cpp -- archive operator of a mesh's animation sequence array
//
// The element is the FMeshAnimSeq of versus_animation_sequence.h; the group and notify arrays keep
// only their size here.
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

typedef INT NAME_INDEX;

struct FMeshAnimNotify {
    FMeshAnimNotify() : Time(0.f), Function(0), NotifyObject(0) {}
    ~FMeshAnimNotify() {}
    FLOAT Time;
    NAME_INDEX Function;
    void *NotifyObject;
};

// One named animation of a mesh.
struct FMeshAnimSeq {
    FMeshAnimSeq();
    ~FMeshAnimSeq();
    NAME_INDEX Name;
    TArray<NAME_INDEX> Groups;
    INT StartFrame;
    INT NumFrames;
    FLOAT Rate;
    TArray<FMeshAnimNotify> Notifys;
    INT unk_28;
};
FArchive &operator<<(FArchive &Ar, FMeshAnimSeq &S);
FArchive &operator<<(FArchive &Ar, TArray<FMeshAnimNotify> &A);     // RVA 0xdf6e0

// The array serializer instantiated here is TArray<FMeshAnimSeq>.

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
// FMeshAnimSeq::FMeshAnimSeq
FMeshAnimSeq::FMeshAnimSeq() : Name(0), StartFrame(0), NumFrames(0), Rate(30.f) {}
FMeshAnimSeq::~FMeshAnimSeq() {}
FArchive &operator<<(FArchive &Ar, FMeshAnimSeq &S)
{
    if (Ar.ArVer >= 115)
        Ar << S.unk_28;
    else
        S.unk_28 = 0;
    Ar << S.Name;
    Ar << S.Groups;
    Ar << S.StartFrame;
    Ar << S.NumFrames;
    Ar << S.Notifys;
    Ar << S.Rate;
    return Ar;
}
struct FMeshOwner {
    INT Version;
    TArray<FMeshAnimSeq> AnimSeqs;
    INT Count;
    TArray<FMeshAnimSeq> Others;
};
void Driver_AnimSeqs(FArchive &Ar, FMeshOwner *Mesh)
{
    Ar << Mesh->Version;
    Ar << Mesh->AnimSeqs;
    Ar << Mesh->Count;
    Ar << Mesh->Others;
    Mesh->AnimSeqs.Empty();
    Mesh->Others.Empty(Mesh->Count);
}
#pragma pack(pop)
