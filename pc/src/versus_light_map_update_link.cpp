// versus_light_map_update_link.cpp -- what the update of a light map calls, for its link
#include "versus_light_map_update.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline INT appFloor(FLOAT F) { return (INT)floor(F); }
inline FLOAT appSqrt(FLOAT F) { return (FLOAT)sqrt(F); }
template <class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}
template <class T, class U> inline T Lerp(const T &A, const T &B, const U &Alpha)
{
    return A + (B - A) * Alpha;
}

// 0xff220 (versus_vd5_item_0286.cpp)
BYTE *FMemCache::Get(QWORD Id, FCacheItem *&Item, INT Alignment)
{
    if (Id == MruId) {
        Item = MruItem;
        MruItem->Cost += COST_INFINITE;
        return Align(MruItem->Data, Alignment);
    }
    for (FCacheItem *HashItem = HashItems[GHash((DWORD)Id)]; HashItem;
         HashItem = HashItem->HashNext) {
        if (HashItem->Id == Id) {
            MruId = Id;
            MruItem = HashItem;
            Item = HashItem;
            HashItem->Time = Time;
            HashItem->Cost += COST_INFINITE;
            return Align(HashItem->Data, Alignment);
        }
    }
    return 0;
}

extern FVector *GHSVWhite;                  // 0x10ccabf8; name invented

// 0xf22d0 (versus_vd5_item_0243.cpp)
FPlane FGetHSV(BYTE H, BYTE S, BYTE V)
{
    FLOAT FH = H;
    FLOAT FS = S;
    FLOAT Brightness = V * (1.4f / 255.f);
    Brightness = Brightness / (0.01f + appSqrt(Brightness)) * 0.7f;
    Brightness = Clamp(Brightness, 0.f, 1.f);
    FVector Hue = (FH < 86.f) ? FVector((85.f - FH) * (1.f / 85.f), FH * (1.f / 85.f), 0.f)
                : (FH < 171.f) ? FVector(0.f, (170.f - FH) * (1.f / 85.f), (FH - 85.f) * (1.f / 85.f))
                : FVector((FH - 170.f) * (1.f / 85.f), 0.f, (255.f - FH) * (1.f / 84.f));
    return FPlane(Lerp(Hue, *GHSVWhite, FS * (1.f / 255.f)) * Brightness, 1.f);
}

// 0xf8870 (versus_vd5_item_0266.cpp)
__declspec(noinline) FColor::FColor(const FPlane &P)
    : B((BYTE)Clamp(appFloor(P.Z * 256.f), 0, 255)),
      G((BYTE)Clamp(appFloor(P.Y * 256.f), 0, 255)),
      R((BYTE)Clamp(appFloor(P.X * 256.f), 0, 255)),
      A((BYTE)Clamp(appFloor(P.W * 256.f), 0, 255))
{
}

extern INT GLightSpread[128][4];            // 0x10cbb868; name invented

BYTE *NewZeroed(FMemStack &Mem, INT Count, INT Alignment);  // 0x1217d0
BYTE *NewOned(FMemStack &Mem, INT Count, INT Alignment);    // 0x121770

// FAKEMATCH: the original is the spreading of a light's bits over its samples, 0x11f030. This one
// follows it closely enough to take its arguments in the same registers.
__declspec(noinline) BYTE *SpreadLightBits(FLightBitmap *Bitmap, INT MinX, INT MinY, INT MaxX,
                                           INT MaxY)
{
    if (!Bitmap || MaxY == MinY)
        return NewOned(GSceneMem, (MaxX - MinX + 1) * (MaxY - MinY + 1), 8);

    INT RowSize = Bitmap->Stride * 8;
    BYTE *Result = NewZeroed(GSceneMem, Bitmap->SizeY * RowSize, 8);
    DWORD *Above = (DWORD *)Result;
    DWORD *Row = (DWORD *)Result;
    DWORD *Below = (DWORD *)(Result + RowSize);
    BYTE *Bits = &Bitmap->Bits(0);
    for (INT Y = 0; Y < Bitmap->SizeY; Y++) {
        BYTE *Next = Bits;
        DWORD Window = *Next++ << 10;
        if (Window & 0x400)
            Window |= 0x300;
        for (INT X = 0; X < Bitmap->Stride; X++) {
            Window >>= 8;
            Window += X < Bitmap->Stride - 1 ? *Next++ << 10 : (Window & 0x200 ? 0xc00 : 0);
            *Above += GLightSpread[Window & 0x7f][0];
            *Row += GLightSpread[Window & 0x7f][1];
            *Below += GLightSpread[Window & 0x7f][2];
            Above++;
            Row++;
            Below++;
            *Above += GLightSpread[(Window >> 4) & 0x7f][0];
            *Row += GLightSpread[(Window >> 4) & 0x7f][1];
            *Below += GLightSpread[(Window >> 4) & 0x7f][2];
            Above++;
            Row++;
            Below++;
        }
        Bits += Bitmap->Stride;
        if (Y == 0)
            Above -= RowSize / 4;
        if (Y == Bitmap->SizeY - 2)
            Below -= RowSize / 4;
    }
    return Result;
}

BYTE CeilLog2(DWORD N);                     // 0x12050
void AddSaturated(FColor *Dest, FColor C);  // 0x121880

// FAKEMATCH: the original is the adding of a light's shaped samples to the colours, 0x11ede0.
// This one follows it closely enough to take its arguments in the same places.
__declspec(noinline) void AddLightSamples(FDynamicLight *Light, BYTE *Samples, INT MinX, INT MinY,
                                          INT MaxX, INT MaxY, FColor *Colors, INT Stride)
{
    FColor Palette[256];
    FLOAT R = Light->Color.X * 2.f, G = Light->Color.Y * 2.f, B = Light->Color.Z * 2.f;
    BYTE ShiftR = 32 - CeilLog2((DWORD)(R * 256.f));
    BYTE ShiftG = 32 - CeilLog2((DWORD)(G * 256.f));
    BYTE ShiftB = 32 - CeilLog2((DWORD)(B * 256.f));
    DWORD SumR = 0, StepR = appFloor((1 << ShiftR) * R);
    DWORD SumG = 0, StepG = appFloor((1 << ShiftG) * G);
    DWORD SumB = 0, StepB = appFloor((1 << ShiftB) * B);
    for (INT i = 0; i < 256; i++) {
        DWORD Value = SumR >> ShiftR;
        Palette[i].R = Value > 255 ? 255 : Value;
        SumR += StepR;
        Value = SumG >> ShiftG;
        Palette[i].G = Value > 255 ? 255 : Value;
        SumG += StepG;
        Value = SumB >> ShiftB;
        Palette[i].B = Value > 255 ? 255 : Value;
        SumB += StepB;
        Palette[i].A = 255;
    }
    for (INT Y = MinY; Y <= MaxY; Y++) {
        FColor *Dest = &Colors[Y * Stride + MinX];
        for (INT X = MinX; X <= MaxX; X++)
            AddSaturated(Dest++, Palette[*Samples++]);
    }
}
