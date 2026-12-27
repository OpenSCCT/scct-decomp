// stat_graph_exec.cpp -- the console command of the statistics graph

#include "stat_graph.h"
#include "engine_globals.h"
#include "../core/output_device.h"

__declspec(noinline) FPlane FGetHSV(BYTE H, BYTE S, BYTE V)
{
    FLOAT FH = H;
    FLOAT FS = S;
    FLOAT Brightness = V * (1.4f / 255.f);
    Brightness = Brightness / (0.01f + appSqrt(Brightness)) * 0.7f;
    Brightness = Clamp(Brightness, 0.f, 1.f);
    FVector Hue = (FH < 86.f)
        ? FVector((85.f - FH) * (1.f / 85.f), FH * (1.f / 85.f), 0.f)
        : (FH < 171.f)
        ? FVector(0.f, (170.f - FH) * (1.f / 85.f), (FH - 85.f) * (1.f / 85.f))
        : FVector((FH - 170.f) * (1.f / 85.f), 0.f, (255.f - FH) * (1.f / 84.f));
    return FPlane(Lerp(Hue, *GMath_One.Vector, FS * (1.f / 255.f)) * Brightness, 1.f);
}

__declspec(noinline) FColor::FColor(const FPlane &P)
:   B((BYTE)Clamp(appFloor(P.Z * 256.f), 0, 255))
,   G((BYTE)Clamp(appFloor(P.Y * 256.f), 0, 255))
,   R((BYTE)Clamp(appFloor(P.X * 256.f), 0, 255))
,   A((BYTE)Clamp(appFloor(P.W * 256.f), 0, 255))
{
}

#include "../core/array_iterator.h"

// FStatGraph::RemoveLine, 0x134800
// Takes the named line out of the graph. The lines behind it move up by one, which gives every line
// left a new number in the name map and the colour that goes with that number.
void FStatGraph::RemoveLine(FString LineName)
{
    DWORD *LineIndex = LineNameMap.Find(LineName);
    if (LineIndex) {
        INT Index = *LineIndex;
        LineNameMap.Remove(*LineName);
        Lines.Remove(Index);

        TArrayIterator<FStatGraphLine> It(Lines);
        for (DWORD Number = 0; It; ++It, Number++) {
            LineNameMap.Set(*It->LineName, Number);
            BYTE Hue = (BYTE)(((INT)Number * 40) % 255);
            FColor Color(FGetHSV(Hue, 128, 255));
            Color.A = 255;
            It->LineColor = Color;
        }
    }
}

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FLOAT &Value);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, BYTE &Value);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FString &Value);

enum { INDEX_NONE = -1 };

INT FindStatIndex(FString StatName);

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

template <class T> INT TArray<T>::AddItem(const T &Item)
{
    INT Index = Add(1);
    (*this)(Index) = Item;
    return Index;
}

template <class T> INT TArray<T>::FindItemIndex(const T &Item) const
{
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            return Index;
    return INDEX_NONE;
}

template <class T> INT TArray<T>::RemoveItem(const T &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            Remove(Index--);
    return OriginalNum - ArrayNum;
}

// FStatGraph::AutoScale, 0x134b80: fits the range of every line that asks for it to its data
void FStatGraph::AutoScale()
{
    for (INT i = 0; i < Lines.Num(); i++) {
        FStatGraphLine &Line = Lines(i);
        if (Line.bAutoScale) {
            Line.YRange[0] = 0.0f;
            Line.YRange[1] = 0.0f;
            for (INT j = 0; j < 256; j++) {
                Line.YRange[0] = Min(Line.YRange[0], Line.DataHistory(j));
                Line.YRange[1] = Max(Line.YRange[1], Line.DataHistory(j));
            }
        }
    }
}

// FStatGraph::Exec
UBOOL FStatGraph::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if (ParseCommand(&Cmd, L"GRAPH"))
    {
        if (ParseCommand(&Cmd, L"SHOW"))
        {
            bHideGraph = !bHideGraph;
            return 1;
        }
        else if (ParseCommand(&Cmd, L"KEY"))
        {
            bHideKey = !bHideKey;
            return 1;
        }
        else if (ParseCommand(&Cmd, L"LOCKSCALE"))
        {
            bLockScale = !bLockScale;
            return 1;
        }
        else if (ParseCommand(&Cmd, L"RESCALE"))
        {
            AutoScale();
            return 1;
        }
        else if (ParseCommand(&Cmd, L"SHOWSTAT"))
        {
            return 1;
        }
        else
        {
            Parse(Cmd, L"XRANGE=", XRange);
            Parse(Cmd, L"XSIZE=", XSize);
            Parse(Cmd, L"YSIZE=", YSize);
            Parse(Cmd, L"XPOS=", XPos);
            Parse(Cmd, L"YPOS=", YPos);
            Parse(Cmd, L"ALPHA=", BackgroundAlpha);
            Parse(Cmd, L"FILTER=", FilterString);

            if (FilterString == FString(L"None"))
                FilterString = L"";

            FString StatName;
            if (Parse(Cmd, L"ADDSTAT=", StatName))
            {
                INT StatIndex = FindStatIndex(StatName);
                if (StatIndex != INDEX_NONE)
                {
                    if (GetData.FindItemIndex(StatIndex) == INDEX_NONE)
                        GetData.AddItem(StatIndex);
                }
            }

            if (Parse(Cmd, L"REMSTAT=", StatName))
            {
                INT StatIndex = FindStatIndex(StatName);
                if (StatIndex != INDEX_NONE)
                {
                    GetData.RemoveItem(StatIndex);
                    RemoveLine(StatName);
                }
            }
        }
        return 1;
    }
    else
        return 0;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_134800(FStatGraph *Graph, FString Name)
{
    Escape(&GMalloc);
    Escape(&GCRCTable);
    Escape((void *)&GMath_One);
    Graph->RemoveLine(Name);
}

UBOOL Driver_134dc0(const TCHAR *Cmd, FOutputDevice *Ar)
{
    Escape(&GMalloc);
    Escape(&GStatGraph);
    UBOOL (FString::*EqPtr)(const FString &) const = &FString::operator==;
    Escape(*(void **)&EqPtr);
    if (GStatGraph)
        return GStatGraph->Exec(Cmd, *Ar);
    return 0;
}
