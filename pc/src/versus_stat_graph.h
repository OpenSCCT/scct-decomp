// versus_stat_graph.h -- FStatGraph, the statistics graph, with the containers it uses
//
// The class and its members are named from the graph's console command and the layout of the
// units at 0x134550 to 0x134dc0. The out-of-line bodies are those of the recorded units they
// name: link-time code generation takes their register conventions from them.
#ifndef VERSUS_STAT_GRAPH_H
#define VERSUS_STAT_GRAPH_H

typedef unsigned short TCHAR;
typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

extern "C" {
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) TCHAR __cdecl towupper(TCHAR Ch);
__declspec(dllimport) double __cdecl floor(double Value);
double __cdecl sqrt(double Value);
}
#pragma intrinsic(sqrt)

inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline FLOAT appSqrt(FLOAT A) { return (FLOAT)sqrt(A); }
inline INT appFloor(FLOAT F) { return (INT)floor(F); }

template <class T> inline T Clamp(const T X, const T Low, const T High)
{
    return X < Low ? Low : X < High ? X : High;
}

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

extern DWORD GCRCTable[256];

// 0xf6b0
__declspec(noinline) inline DWORD appStrihash(const TCHAR *Data)
{
    DWORD Hash = 0;
    while (*Data) {
        TCHAR Ch = towupper(*Data++);
        BYTE B = (BYTE)Ch;
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
        B = (BYTE)(Ch >> 8);
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
    }
    return Hash;
}

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack)
    {
        ArrayNum = 0;
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            Realloc(ElementSize);
        }
    }
    void Realloc(INT ElementSize);
    INT Num() const { return ArrayNum; }

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray();
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((T *)Data)[i]; }
    // 0x135970
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};

template <class T> TArray<T>::~TArray()
{
    Remove(0, ArrayNum);
}

inline void *operator new(unsigned int, void *Place) { return Place; }
template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, Size);
    return &Array(Index);
}

class FString : public FArray {
public:
    FString(const FString &Other);
    FString(const TCHAR *In);
    ~FString();
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
    UBOOL operator==(const TCHAR *Other) const { return appStricmp(**this, Other) == 0; }
    UBOOL operator==(const FString &Other) const { return appStricmp(**this, *Other) == 0; }
    INT Len() const { return ArrayNum ? ArrayNum - 1 : 0; }
    FString Caps() const;
    INT InStr(const TCHAR *SubStr, UBOOL Right = 0) const;
};

inline DWORD GetTypeHash(const TCHAR *S) { return appStrihash(S); }
inline DWORD GetTypeHash(const FString &S) { return appStrihash(*S); }

template <class TK, class TI> class TMapBase {
public:
    class TPair {
    public:
        TPair(const TCHAR *InKey, const TI &InValue) : Key(InKey), Value(InValue) {}
        __declspec(noinline) ~TPair() {}

        INT HashNext;
        TK Key;
        TI Value;
    };

    // 0x1f9c0
    __declspec(noinline) void Rehash()
    {
        INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), L"HashMapHash");
        for (INT i = 0; i < HashCount; i++)
            NewHash[i] = -1;
        for (INT i = 0; i < Pairs.Num(); i++) {
            TPair &Pair = Pairs(i);
            INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
            Pair.HashNext = NewHash[iHash];
            NewHash[iHash] = i;
        }
        if (Hash)
            GMalloc->Free(Hash);
        Hash = NewHash;
    }

    // 0x1fa70
    __declspec(noinline) TI &Add(const TCHAR *InKey, const TI &InValue)
    {
        TPair &Pair = *new (Pairs) TPair(InKey, InValue);
        INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = Hash[iHash];
        Hash[iHash] = Pairs.Num() - 1;
        if (HashCount * 2 + 8 < Pairs.Num()) {
            HashCount *= 2;
            Rehash();
        }
        return Pair.Value;
    }

    // 0x1f620
    __declspec(noinline) TI &Set(const TCHAR *InKey, const TI &InValue)
    {
        for (INT i = Hash[GetTypeHash(InKey) & (HashCount - 1)]; i != -1;) {
            TPair &Pair = Pairs(i);
            if (Pair.Key == InKey) {
                Pair.Value = InValue;
                return Pair.Value;
            }
            i = Pair.HashNext;
        }
        return Add(InKey, InValue);
    }

    // 0x1f690
    __declspec(noinline) TI *Find(const TK &Key)
    {
        for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
            if (Pairs(i).Key == Key)
                return &Pairs(i).Value;
        return 0;
    }

    void Relax()
    {
        while (HashCount > Pairs.Num() * 2 + 8)
            HashCount /= 2;
        Rehash();
    }

    // 0x135820
    __declspec(noinline) INT Remove(const TCHAR *InKey)
    {
        INT Count = 0;
        for (INT i = Pairs.Num() - 1; i >= 0; i--) {
            if (Pairs(i).Key == InKey) {
                Pairs.Remove(i);
                Count++;
            }
        }
        if (Count)
            Relax();
        return Count;
    }

    TArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;
};

template <class TK, class TI> class TMap : public TMapBase<TK, TI> {
};

struct FVector {
    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }

    FLOAT X, Y, Z;
};

struct FPlane : public FVector {
    FPlane() {}
    FPlane(FVector V, FLOAT InW) : FVector(V), W(InW) {}

    FLOAT W;
};

template <class T, class U> inline T Lerp(const T &A, const T &B, const U &Alpha)
{
    return A + (B - A) * Alpha;
}

struct FColor {
    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
    FColor(const FPlane &P);
    FColor Brighten(FLOAT Scale) const;

    BYTE B, G, R, A;
};

class UViewport;
class FRenderInterface;

struct FStatGraphLine {
    UBOOL bHideLine;
    TArray<FLOAT> DataHistory;
    INT WritePos;
    FColor LineColor;
    FString LineName;
    FLOAT YRange[2];
    FLOAT AutoScale;
    UBOOL bAutoScale;
};

class FStatGraph {
public:
    void AddDataPoint(FString LineName, FLOAT Data, UBOOL bAutoAdd);
    void RemoveLine(FString LineName);
    void Render(UViewport *Viewport, FRenderInterface *RI);

    UBOOL bHideGraph;
    UBOOL bLockScale;
    TMap<FString, DWORD> LineNameMap;
    TArray<FStatGraphLine> Lines;
    TArray<INT> GetData;
    FLOAT XSize;
    FLOAT YSize;
    FLOAT XPos;
    FLOAT YPos;
    INT XRange;
    UBOOL bHideKey;
    FLOAT ZeroYRatio;
    BYTE BackgroundAlpha;
    FString FilterString;
};

#endif // VERSUS_STAT_GRAPH_H
