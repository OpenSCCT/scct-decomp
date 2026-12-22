// versus_analog_track_types.h -- one bone's animation keys and the arrays that hold them
#ifndef VERSUS_ANALOG_TRACK_TYPES_H
#define VERSUS_ANALOG_TRACK_TYPES_H

#include "versus_build.h"
#include "versus_archive.h"
#include "unreal_math.h"
#include "versus_app_memzero.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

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
    INT Add(INT Count, INT ElementSize);                    // 0x44e0
    INT AddZeroed(INT ElementSize, INT Count);              // 0x15400
    void Empty(INT ElementSize, INT Slack);                 // 0x4550
    void Realloc(INT ElementSize);                          // 0x4600
    void Remove(INT Index, INT Count, INT ElementSize);     // 0x119c0
};

template <class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Num() const { return ArrayNum; }
    // FAKEMATCH: the original is FArray::Add(Count, sizeof(T)) (0x44e0), which the link expanded
    // here. The body is written out so that the other users of FArray::Add keep calling it.
    INT Add(INT Count)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * sizeof(T), L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray");
        }
        return Index;
    }
    INT AddZeroed(INT Count) { return FArray::AddZeroed(sizeof(T), Count); }
    void Empty(INT Slack);
    void Remove(INT Index, INT Count)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};

// A rotation key holds four components in 1/32767 units.
struct FCompressedQuatKey {
    short X, Y, Z, W;

    void Set(const FQuat &Orientation)
    {
        X = (short)(Orientation.X * 32767.f);
        Y = (short)(Orientation.Y * 32767.f);
        Z = (short)(Orientation.Z * 32767.f);
        W = (short)(Orientation.W * 32767.f);
    }
};

// A position key holds three components in 1/32 units.
struct FCompressedVectorKey {
    short X, Y, Z;

    void Set(const FVector &Position);                      // 0xc3910
};

struct AnalogTrack {
    DWORD Flags;
    TArray<FCompressedQuatKey> KeyQuat;
    TArray<FCompressedVectorKey> KeyPos;
    TArray<short> KeyTime;
};

// The array serializers: 0xc2830 for FQuat, 0x86bb0 for FVector, 0x85dd0 for FLOAT, 0xcd780 for
// FCompressedQuatKey, 0xc1140 for FCompressedVectorKey and 0x99710 for short.
template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array);

#endif
