// stat_graph_update_auto_scale.cpp -- FStatGraph::AddLineAutoRange, FStatGraph::AddDataPoint,
// FindStatGraphFilter and more
//
// UE2 FStatGraph-style stat graph methods (class/method names inferred from structure and
// algorithm; no symbol strings in these four functions).

#include "../build.h"
#include "../../unreal_types.h"
#include "../classes/object_globals.h"
#include "../math/core_math.h"
#include "engine_globals.h"
#include "../core/containers.h"
#include "../core/string_compare.h"

extern "C" __declspec(dllimport) INT __cdecl _wcsicmp(const TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) TCHAR __cdecl towupper(TCHAR);
extern "C" __declspec(dllimport) double __cdecl floor(double);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline INT appFloor(FLOAT F) { return (INT)floor(F); }

template<class T> inline T Min(const T A, const T B)
{
    return (A <= B) ? A : B;
}

template<class T> inline T Max(const T A, const T B)
{
    return (A >= B) ? A : B;
}

template<class T> inline T Clamp(const T X, const T MinVal, const T MaxVal)
{
    return X < MinVal ? MinVal : X < MaxVal ? X : MaxVal;
}

// Defined here so that the link gives it the convention of the executable.
__declspec(noinline) DWORD appStrihash(const TCHAR *Data)
{
    DWORD Hash = 0;
    while (*Data)
    {
        TCHAR Ch = towupper(*Data++);
        unsigned char B = (unsigned char)Ch;
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
        B = (unsigned char)(Ch >> 8);
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
    }
    return Hash;
}

inline DWORD GetTypeHash(const FString &S) { return appStrihash(*S); }

template <class TK, class TI> class TMapBase
{
public:
    class TPair
    {
    public:
        INT HashNext;
        TK Key;
        TI Value;
    };

    TArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;

    __declspec(noinline) TI *Find(const TK &Key)
    {
        for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
            if (Pairs(i).Key == Key)
                return &Pairs(i).Value;
        return 0;
    }
};

template <class TK, class TI> class TMap : public TMapBase<TK, TI>
{
};

template<class T, class U> inline T Lerp(const T &A, const T &B, const U &Alpha)
{
    return A + (B - A) * Alpha;
}

// Defined here so that the link gives it the convention of the executable.
__declspec(noinline) FPlane FGetHSV(BYTE H, BYTE S, BYTE V)
{
    FLOAT FH = H;
    FLOAT FS = S;
    FLOAT Brightness = V * (1.4f / 255.f);
    Brightness = Brightness / (0.01f + appSqrt(Brightness)) * 0.7f;
    Brightness = Clamp(Brightness, 0.f, 1.f);
    FVector Hue = (FH < 86.f) ? FVector((85.f - FH) * (1.f / 85.f), FH * (1.f / 85.f), 0.f)
                : (FH < 171.f) ? FVector(0.f, (170.f - FH) * (1.f / 85.f), (FH - 85.f) * (1.f / 85.f))
                : FVector((FH - 170.f) * (1.f / 85.f), 0.f, (255.f - FH) * (1.f / 84.f));
    return FPlane(Lerp(Hue, *GMath_One.Vector, FS * (1.f / 255.f)) * Brightness, 1.f);
}

// Defined here so that the link gives it the convention of the executable.
__declspec(noinline) FColor::FColor(const FPlane &P)
:   B((BYTE)Clamp(appFloor(P.Z * 256.f), 0, 255))
,   G((BYTE)Clamp(appFloor(P.Y * 256.f), 0, 255))
,   R((BYTE)Clamp(appFloor(P.X * 256.f), 0, 255))
,   A((BYTE)Clamp(appFloor(P.W * 256.f), 0, 255))
{
}

#include "stat_graph_line.h"

extern void ExternalAddLine(void *, const FString &, FColor, FLOAT, FLOAT);

class FStatGraph
{
public:
    BYTE unk_00[0x08];
    TMap<FString, DWORD> GetLineIndex;   // +0x08
    TArray<FStatGraphLine> Lines;        // +0x1c

    __declspec(noinline) void AddLine(FString LineName, FColor Color, FLOAT YRangeMin, FLOAT YRangeMax)
    {
        ExternalAddLine(this, LineName, Color, YRangeMin, YRangeMax);
    }

    __declspec(noinline) void AddLineAutoRange(FString LineName, FColor Color);
    __declspec(noinline) void AddDataPoint(FString LineName, FLOAT Data, UBOOL bAutoAdd);
    __declspec(noinline) void UpdateAutoScale();
};

// FStatGraph::AddLineAutoRange (inferred name).
void FStatGraph::AddLineAutoRange(FString LineName, FColor Color)
{
    AddLine(LineName, Color, 0.f, 0.f);
    DWORD *LineIndex = GetLineIndex.Find(LineName);
    FStatGraphLine *Line = &Lines(*LineIndex);
    Line->bAutoScale = 1;
}

// FStatGraph::AddDataPoint (inferred name).
void FStatGraph::AddDataPoint(FString LineName, FLOAT Data, UBOOL bAutoAdd)
{
    DWORD *LineIndex = GetLineIndex.Find(LineName);
    if (!LineIndex)
    {
        if (!bAutoAdd)
            return;
        BYTE Hue = (BYTE)((Lines.Num() * 40) % 255);
        FColor NewColor(FGetHSV(Hue, 128, 255));
        NewColor.A = 255;
        AddLineAutoRange(LineName, NewColor);
        LineIndex = GetLineIndex.Find(LineName);
        if (!LineIndex)
            return;
    }

    FStatGraphLine *Line = &Lines(*LineIndex);
    Line->DataHistory(Line->WritePos) = Data;
    Line->WritePos++;
    if (Line->WritePos > 255)
        Line->WritePos = 0;

    if (Line->bAutoScale)
    {
        Line->YRange[0] = Min(Line->YRange[0], Data);
        Line->YRange[1] = Max(Line->YRange[1], Data);
    }
}

// FindStatGraphFilter (inferred name).
INT FindStatGraphFilter(FString FilterName)
{
    INT Index = -1;
    for (INT i = 0; i < GStatGraphFilters.Num() && Index == -1; i++)
    {
        if (GStatGraphFilters(i) == FilterName)
            Index = i;
    }
    return Index;
}

// FStatGraph::UpdateAutoScale (inferred name).
void FStatGraph::UpdateAutoScale()
{
    for (INT i = 0; i < Lines.Num(); i++)
    {
        FStatGraphLine &Line = Lines(i);
        if (Line.bAutoScale)
        {
            Line.YRange[0] = 0.f;
            Line.YRange[1] = 0.f;
            for (INT j = 0; j < 256; j++)
            {
                Line.YRange[0] = Min(Line.YRange[0], Line.DataHistory(j));
                Line.YRange[1] = Max(Line.YRange[1], Line.DataHistory(j));
            }
        }
    }
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_134940(FStatGraph *G, FString S, FColor C)
{
    Escape(&GCRCTable);
    G->AddLineAutoRange(S, C);
}
void Driver_1349d0(FStatGraph *G, FString S, FLOAT D, UBOOL B)
{
    Escape(&GCRCTable);
    Escape((void *)&GMath_One);
    G->AddDataPoint(S, D, B);
}
void Driver_134b80(FStatGraph *G)
{
    G->UpdateAutoScale();
}
