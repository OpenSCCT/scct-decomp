// versus_stat_graph_remove_line.cpp -- taking a line out of the statistics graph
#include "versus_stat_graph.h"

extern FVector *GHSVWhite;

// FGetHSV, 0xf22d0: the colour of a hue, a saturation and a brightness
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
    return FPlane(Lerp(Hue, *GHSVWhite, FS * (1.f / 255.f)) * Brightness, 1.f);
}

// FColor::FColor, 0xf8870: a colour from its floating point channels
__declspec(noinline) FColor::FColor(const FPlane &P)
:   B((BYTE)Clamp(appFloor(P.Z * 256.f), 0, 255))
,   G((BYTE)Clamp(appFloor(P.Y * 256.f), 0, 255))
,   R((BYTE)Clamp(appFloor(P.X * 256.f), 0, 255))
,   A((BYTE)Clamp(appFloor(P.W * 256.f), 0, 255))
{
}

// An iterator over an array. The function keeps the array and the position side by side in one
// object on its stack; the names of the class and its members are invented.
template <class T> class TArrayIterator {
public:
    TArrayIterator(TArray<T> &InArray) : Array(InArray), Index(0) {}
    void operator++() { ++Index; }
    operator UBOOL() const { return Index < Array.Num(); }
    T *operator->() const { return &Array(Index); }

private:
    TArray<T> &Array;
    INT Index;
};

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

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_134800(FStatGraph *Graph, FString Name)
{
    Escape(&GMalloc);
    Escape(&GCRCTable);
    Escape(&GHSVWhite);
    Graph->RemoveLine(Name);
}
