// light_map_samples.cpp -- from a light's bits to samples, and from samples to colours

#include "light_map_samples.h"
#include "render_globals.h"
#include "../math/fast_math_tables.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);

inline INT appFloor(FLOAT F) { return (INT)floor(F); }
template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }

// What seven neighbouring bits of a row add to four samples of the row above, of their own row and
// of the row below, a byte for each sample.

// SpreadLightBits (name invented): a sample for each bit of a light's bitmap, smoothed over its
// neighbours. A light without a bitmap reaches every sample fully.
BYTE *SpreadLightBits(FLightBitmap *Bitmap, INT MinX, INT MinY, INT MaxX, INT MaxY)
{
    if (!Bitmap || MaxY == MinY)
        return NewOned(GSceneMem, (MaxX - MinX + 1) * (MaxY - MinY + 1), 8);

    INT RowSize = Bitmap->Stride * 8;
    BYTE *Result = NewZeroed(GSceneMem, Bitmap->NumRows * RowSize, 8);
    RowSize /= sizeof(DWORD);
    BYTE *Bits = &Bitmap->Bits(0);
    DWORD *Above = (DWORD *)Result;
    DWORD *Row = (DWORD *)Result;
    DWORD *Below = (DWORD *)Result + RowSize;
    for (INT Y = 0; Y < Bitmap->NumRows; Y++) {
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
            Above -= RowSize;
        if (Y == Bitmap->NumRows - 2)
            Below -= RowSize;
    }
    return Result;
}

// AddLightSamples (name invented): the light's colour times each sample, added to the light map.
void AddLightSamples(FDynamicLight *Light, BYTE *Samples, INT MinX, INT MinY, INT MaxX, INT MaxY,
                     FColor *Colors, INT Stride)
{
    FPlane Color = Light->Color * 2.f;
    FColor Palette[256];
    BYTE ShiftR = 32 - CeilLog2((DWORD)(Color.X * 256.f));
    BYTE ShiftG = 32 - CeilLog2((DWORD)(Color.Y * 256.f));
    BYTE ShiftB = 32 - CeilLog2((DWORD)(Color.Z * 256.f));
    DWORD SumR = 0, StepR = appFloor(Color.X * (1 << ShiftR));
    DWORD SumG = 0, StepG = appFloor(Color.Y * (1 << ShiftG));
    DWORD SumB = 0, StepB = appFloor(Color.Z * (1 << ShiftB));
    for (INT i = 0; i < 256; i++) {
        Palette[i].R = Min<DWORD>(SumR >> ShiftR, 255);
        SumR += StepR;
        Palette[i].G = Min<DWORD>(SumG >> ShiftG, 255);
        SumG += StepG;
        Palette[i].B = Min<DWORD>(SumB >> ShiftB, 255);
        SumB += StepB;
        Palette[i].A = 255;
    }
    for (INT Y = MinY; Y <= MaxY; Y++) {
        BYTE *Sample = Samples + (Y - MinY) * (MaxX - MinX + 1);
        FColor *Dest = &Colors[Y * Stride + MinX];
        for (INT X = MinX; X <= MaxX; X++)
            *Dest++ += Palette[*Sample++];
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_SpreadLightBits(FLightBitmap *Bitmap, FDynamicLight *Light, FColor *Colors, INT Stride)
{
    Escape(&GSceneMem);
    Escape(&FMemStack::UnusedChunks);
    for (INT i = 0; i < Stride; i++, Bitmap++) {
        BYTE *Samples = SpreadLightBits(Bitmap, Bitmap->MinX, Bitmap->MinY, Bitmap->MaxX,
                                        Bitmap->MaxY);
        AddLightSamples(Light, Samples, Bitmap->MinX, Bitmap->MinY, Bitmap->MaxX, Bitmap->MaxY,
                        Colors, Stride);
    }
    Escape(SpreadLightBits(Bitmap, Stride, 1, i, 2));
    AddLightSamples(Light, 0, 1, 2, i, 3, Colors, Stride);
}

// The link reads the functions below as context. Other sources record them.

extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)

// as in actor/actor_new_oned.cpp
__declspec(noinline) BYTE *NewOned(FMemStack &Mem, INT Count, INT Alignment)
{
    BYTE *Result = Mem.PushBytes(Count, Alignment);
    memset(Result, 0xff, Count);
    return Result;
}

// as in core/platform_windows_more.cpp
__declspec(noinline) BYTE CeilLog2(DWORD N)
{
    if (--N == (DWORD)-1)
        return 0;
    BYTE Shift = N <= 0x10000 ? (N > 0x100 ? 8 : 0) : (N > 0x1000000 ? 24 : 16);
    return GCeilLogTable[N >> Shift] + Shift;
}
